local P = '/Volumes/USB/developer/pokemon-saltglass/qa/crash.log'
callbacks:add('crashed', function()
  local f = io.open(P, 'w')
  for _, r in ipairs({'r0','r1','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12','sp','lr','pc','cpsr'}) do
    local ok, v = pcall(function() return emu:readRegister(r) end)
    f:write(r .. '=' .. (ok and string.format('%08x', v or 0) or 'ERR') .. '\n')
  end
  local ok, sp = pcall(function() return emu:readRegister('sp') end)
  if ok and sp then for i = 0, 63 do f:write(string.format('%08x ', emu:read32(sp + i * 4))) end end
  f:close()
end)
console:log('crash hook ready')
