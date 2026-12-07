import re,subprocess,os
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/setters')
pads={'p0':1,'p1':1,'p2':1,'g0':1}
def build():
 h='typedef unsigned char BYTE;\ntypedef long LONG;\nint noop1(void){ return 0; }\n'
 h+='void SetA000428110(long);\nvoid CopyB000429090(void);\nvoid SetB0004290a0(long);\n'
 h+='void *frefs[] = { (void*)SetA000428110, (void*)CopyB000429090, (void*)SetB0004290a0, (void*)noop1 };\n'
 # data in ascending target order: 0x58f150 < 0x65adc0 < 0x96aa9e (target of setting array +2)
 h+='BYTE p0[%d] = { 1 };\nLONG value_58f150 = 0;\n'%pads['p0']
 h+='BYTE p1[%d] = { 1 };\nLONG setting_65adc0 = 0;\n'%pads['p1']
 h+='BYTE p2[%d] = { 1 };\nBYTE settingb_96aa9c[4] = { 1 };\n'%pads['p2']
 open('harness.c','w').write(h)
 for f in ['sprobe.c','harness.c']:
  try: os.unlink(f[:-2]+'.obj')
  except FileNotFoundError: pass
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:SetA000428110','/map:lk.map','/out:lk.exe','sprobe.obj','harness.obj'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('lk.map').read()
 except: print('linkfail',flush=True);return None
 def addr(sym):
  mm=re.search(re.escape('_'+sym)+r'\s+([0-9a-fA-F]+)',m)
  return int(mm.group(1),16) if mm else None
 return {k:addr(k) for k in ['SetA000428110','CopyB000429090','SetB0004290a0','value_58f150','setting_65adc0','settingb_96aa9c']}
# code spans: A ends +pad, B at +0x20 hmm — original: A at 0x428110(10b), pad to 16-align? next known: 0x428120ish unknown
# B/C adjacency: B at 0x429090, C at 0x4290a0 — delta 0x10
DT={'value_58f150':0x58f150,'setting_65adc0':0x65adc0,'settingb_96aa9c':0x96aa9c}
for it in range(14):
 r=build()
 if not r: break
 dd={k:(r[k]-t) for k,t in DT.items() if r[k]}
 bc=r['SetB0004290a0']-r['CopyB000429090'] if r['CopyB000429090'] and r['SetB0004290a0'] else None
 print('iter',it,'data',{k:hex(v) for k,v in dd.items() if v},'BC delta',hex(bc) if bc is not None else '?',flush=True)
 ok=all(v==0 for v in dd.values())
 # note: setting array element [0] targets 0x96aa9e: array base must be 0x96aa9c hmm wait — setter stores dword at 0x96aa9e exactly!
 # element [0] hits array base; for target 0x96aa9e the base must BE 0x96aa9e? no — 96aa9e mod 4 = 2 — dword store to mod4=2?! unusual but original does it.
 # so the target for the variable is exactly 0x96aa9e — treat array base target accordingly
 if ok and bc==0x10:
  print('ALL EXACT',flush=True);break
 fb=[('p0',dd.get('value_58f150',0)),('p1',dd.get('setting_65adc0',0)),('p2',dd.get('settingb_96aa9c',0))]
 for pn,e in fb:
  if e: pads[pn]=max(1,pads[pn]-e)
print('final',{k:(hex(v) if isinstance(v,int) else v) for k,v in r.items()} if r else None,flush=True)
print('pads',pads,flush=True)
