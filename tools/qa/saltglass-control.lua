-- Pokemon Saltglass QA control server for mGBA (port 18825). Derived from the emerald-stream kit; no cheats.
-- TCP line protocol on 127.0.0.1:PLAY_PORT. Needs PLAY_DIR and PLAY_PORT set before dofile.
local root = assert(PLAY_DIR, 'PLAY_DIR required')
local port = PLAY_PORT or 18825
local clients, buffers = {}, {}
local pending, hold_mask, hold_ttl = nil, 0, 0
local cheats = {heal = false, power = false, money = false, balls = false, candy = false}
local frame_every = 2          -- live frame dump cadence for the broadcaster
local live_path = root .. '/frames/live.png'
local live_tmp = root .. '/frames/live_tmp.png'

local HEX = {}
for i = 0, 255 do HEX[i] = string.format('%02x', i) end
local function to_hex(s)
  local t = {}
  for i = 1, #s do t[i] = HEX[string.byte(s, i)] end
  return table.concat(t)
end

local function reply(client, text)
  if client then client:send(text .. '\n') end
end

-- Emerald USA symbols (pokeemerald)
local SB1PTR, SB2PTR = 0x03005054, 0x03005050
local PARTY, PARTY_COUNT = 0x02031BF0, 0x02031BE0
local INBATTLE = 0x03006550 + 0x439   -- gMain.inBattle, bit 0

local function sb1() return emu:read32(SB1PTR) end
local function sb2() return emu:read32(SB2PTR) end
local function valid(p) return p >= 0x02000000 and p < 0x02040000 end

local function state_json()
  local b1, b2 = sb1(), sb2()
  local x, y, grp, num, money = 'null', 'null', 'null', 'null', 'null'
  if valid(b1) and valid(b2) then
    local sx, sy = emu:read16(b1), emu:read16(b1 + 2)
    x, y = tostring(sx), tostring(sy)
    grp, num = tostring(emu:read8(b1 + 4)), tostring(emu:read8(b1 + 5))
    money = tostring(emu:read32(b1 + 0x490) ~ emu:read32(b2 + 0xAC))
  end
  local count = emu:read8(PARTY_COUNT)
  if count > 6 then count = 0 end
  local mons = {}
  for i = 0, count - 1 do
    local a = PARTY + i * 100
    mons[#mons + 1] = string.format('{"lv":%d,"hp":%d,"max":%d}',
      emu:read8(a + 0x54), emu:read16(a + 0x56), emu:read16(a + 0x58))
  end
  local ib = emu:read8(INBATTLE)
  ib = ib << 1
  return string.format(
    '{"frame":%d,"x":%s,"y":%s,"map":[%s,%s],"money":%s,"party":[%s],"inbattle":%d,"cheats":{"heal":%s,"power":%s,"money":%s,"balls":%s,"candy":%s}}',
    emu:currentFrame(), x, y, grp, num, money, table.concat(mons, ','), (ib >> 1) & 1,
    'false', 'false', 'false', 'false', 'false')
end

local function snapshot()
  emu:screenshot(root .. '/frames/current.png')
end

-- cheats, applied from the frame callback
local function apply_cheats_unused()
  local count = emu:read8(PARTY_COUNT)
  if count == 0 or count > 6 then return end
  if cheats.heal or cheats.power then
    for i = 0, count - 1 do
      local a = PARTY + i * 100
      if cheats.power then
        emu:write8(a + 0x54, 100)
        emu:write16(a + 0x58, 999)
        for _, off in ipairs({0x5A, 0x5C, 0x5E, 0x60, 0x62}) do emu:write16(a + off, 400) end
      end
      emu:write16(a + 0x56, emu:read16(a + 0x58))
    end
  end
  local b1, b2 = sb1(), sb2()
  if not (valid(b1) and valid(b2)) then return end
  local key = emu:read32(b2 + 0xAC)
  if cheats.money then emu:write32(b1 + 0x490, 999999 ~ key) end
  if cheats.balls then      -- slot 0 of the Poke Balls pocket: 99 Master Balls
    emu:write16(b1 + 0x650, 1)
    emu:write16(b1 + 0x652, 99 ~ (key & 0xFFFF))
  end
  if cheats.candy then      -- last Items slot: 99 Rare Candy (item 68)
    emu:write16(b1 + 0x560 + 29 * 4, 68)
    emu:write16(b1 + 0x560 + 29 * 4 + 2, 99 ~ (key & 0xFFFF))
  end
end

local function disconnect(client)
  clients[client], buffers[client] = nil, nil
  if pending and pending.client == client then emu:setKeys(0); pending = nil end
  client:close()
end

local function parse_seq(spec)
  local queue, total = {}, 0
  for item in spec:gmatch('([^,]+)') do
    local ms, hs, ss = item:match('^(%d+):(%d+):(%d+)$')
    if not ms then return nil, 'ERR malformed SEQ step' end
    local mask, held, settle = tonumber(ms), tonumber(hs), tonumber(ss)
    if mask > 1023 or held < 1 or held > 300 or settle > 600 then return nil, 'ERR SEQ bounds' end
    total = total + held + settle
    if #queue >= 64 or total > 3600 then return nil, 'ERR SEQ limit' end
    queue[#queue + 1] = {mask = mask, held = held, settle = settle}
  end
  if #queue == 0 then return nil, 'ERR empty SEQ' end
  return queue
end

local function command(client, line)
  local action, rest = line:match('^(%u+)%s*(.*)$')
  if action == 'PING' then reply(client, 'OK pong ' .. emu:currentFrame()); return
  elseif action == 'STATE' then reply(client, 'OK state ' .. state_json()); return
  elseif action == 'STOP' then
    hold_mask, hold_ttl, pending = 0, 0, nil
    emu:setKeys(0); reply(client, 'OK stopped'); return
  elseif action == 'RD' then
    local a, n = rest:match('^(%x+)%s+(%d+)$')
    a, n = tonumber(a, 16), tonumber(n)
    if not a or not n or n < 1 or n > 2048 then reply(client, 'ERR RD hexaddr len'); return end
    reply(client, 'OK ' .. to_hex(emu:readRange(a, n))); return
  elseif action == 'WR' then
    local w, a, v = rest:match('^(%d+)%s+(%x+)%s+(%x+)$')
    w, a, v = tonumber(w), tonumber(a, 16), tonumber(v, 16)
    if w == 8 then emu:write8(a, v) elseif w == 16 then emu:write16(a, v)
    elseif w == 32 then emu:write32(a, v) else reply(client, 'ERR WR 8|16|32 hexaddr hexval'); return end
    reply(client, 'OK wrote'); return
  elseif action == 'CHEAT' then
    local name, flag = rest:match('^(%a+)%s+(%a+)$')
    if name == 'all' then
      for k in pairs(cheats) do cheats[k] = (flag == 'on') end
      reply(client, 'OK all ' .. flag); return
    end
    if cheats[name] == nil or (flag ~= 'on' and flag ~= 'off') then
      reply(client, 'ERR CHEAT heal|power|money|balls|candy|all on|off'); return
    end
    cheats[name] = (flag == 'on'); reply(client, 'OK ' .. name .. ' ' .. flag); return
  elseif action == 'HOLD' then
    local a, b = rest:match('^(%d+)%s+(%d+)$')
    a, b = tonumber(a), tonumber(b)
    if not a or a > 1023 or not b or b < 1 or b > 120 then reply(client, 'ERR HOLD mask ttl'); return end
    pending, hold_mask, hold_ttl = nil, a, b
    emu:setKeys(a); reply(client, 'OK hold'); return
  end
  if pending then reply(client, 'ERR busy'); return end
  if action == 'SNAP' then snapshot(); reply(client, 'OK frame ' .. emu:currentFrame()); return
  elseif action == 'SAVE' and rest:match('^[%w_-]+$') then
    local ok = emu:saveStateFile(root .. '/saves/' .. rest .. '.ss')
    reply(client, ok and 'OK saved' or 'ERR save failed'); return
  elseif action == 'LOAD' and rest:match('^[%w_-]+$') then
    hold_mask, hold_ttl = 0, 0; emu:setKeys(0)
    local ok = emu:loadStateFile(root .. '/saves/' .. rest .. '.ss')
    reply(client, ok and 'OK loaded' or 'ERR load failed'); return
  elseif action == 'SEQ' then
    local queue, err = parse_seq(rest)
    if not queue then reply(client, err); return end
    hold_mask, hold_ttl = 0, 0
    pending = {client = client, queue = queue, index = 1}
    emu:setKeys(queue[1].mask); return
  end
  reply(client, 'ERR unsupported command')
end

local function receive(client)
  while clients[client] do
    local data, err = client:receive(4096)
    if not data then
      if err ~= socket.ERRORS.AGAIN then disconnect(client) end
      return
    end
    buffers[client] = (buffers[client] or '') .. data
    if #buffers[client] > 4096 then disconnect(client); return end
    while buffers[client] and buffers[client]:find('\n', 1, true) do
      local line, remainder = buffers[client]:match('^(.-)\n(.*)$')
      buffers[client] = remainder
      command(client, (line:gsub('\r$', '')))
    end
  end
end

local server, err = socket.bind('127.0.0.1', port)
assert(server, err)
assert(server:listen())
server:add('received', function()
  local client = server:accept()
  if not client then return end
  clients[client], buffers[client] = true, ''
  client:add('received', function() receive(client) end)
  client:add('error', function() disconnect(client) end)
end)

callbacks:add('keysRead', function()
  if pending then
    local step = pending.queue[pending.index]
    emu:setKeys((step and step.held > 0) and step.mask or 0)
  elseif hold_ttl > 0 then
    emu:setKeys(hold_mask)
  end
end)

local function finish_pending()
  local client = pending.client
  pending = nil
  emu:setKeys(0)
  snapshot()
  reply(client, 'OK frame ' .. emu:currentFrame() .. ' ' .. state_json())
end

callbacks:add('frame', function()
  if pending then
    local step = pending.queue[pending.index]
    if not step then finish_pending(); return end
    if step.held > 0 then
      step.held = step.held - 1
      if step.held == 0 then emu:setKeys(0) end
      if step.held > 0 or step.settle > 0 then return end
    elseif step.settle > 0 then
      step.settle = step.settle - 1
      if step.settle > 0 then return end
    end
    pending.index = pending.index + 1
    local nxt = pending.queue[pending.index]
    if nxt then emu:setKeys(nxt.mask) else finish_pending() end
  elseif hold_ttl > 0 then
    hold_ttl = hold_ttl - 1
    if hold_ttl == 0 then hold_mask = 0; emu:setKeys(0) end
  end
end)

callbacks:add('shutdown', function() emu:setKeys(0) end)
console:log('saltglass-control listening on ' .. port)
