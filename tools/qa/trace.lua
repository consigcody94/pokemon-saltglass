local f = io.open('/Volumes/USB/developer/pokemon-saltglass/qa/trace.log', 'w')
local n = 0
callbacks:add('frame', function()
  n = n + 1
  local lay = emu:read32(0x02001b2c)
  local sec, cb = 0, 0
  if lay >= 0x08000000 and lay < 0x0a000000 then
    sec = emu:read32(lay + 20)
    if sec >= 0x08000000 and sec < 0x0a000000 then cb = emu:read32(sec + 20) end
  end
  f:write(string.format('%d st=%d cb2=%08x hdr_lay=%08x evt=%08x lid=%d sec=%08x seccb=%08x\n', n,
    emu:read8(0x03006988), emu:read32(0x03006554), lay, emu:read32(0x02001b30), emu:read16(0x02001b2c + 18), sec, cb))
  f:flush()
end)
