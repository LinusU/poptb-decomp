import re,subprocess,os,json
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/setters')
# single spanning array covering 0x58f150..0x96aaa2; base must be 8-aligned — 0x58f150 mod8=0
SPAN=0x98db40-0x58f150
# round size up to mod8
SPAN=(SPAN+7)//8*8
padstate={}
try: padstate=json.load(open('pads.json'))
except: pass
def build(pad):
 h='typedef unsigned char BYTE;\ntypedef unsigned short WORD;\ntypedef long LONG;\nint noop1(void){ return 0; }\n'
 fns=['SetA000428110','CopyB000429090','SetB0004290a0','ZeroQuad000410e00','ClearFlags0004194f0','Get00041cdf0','InitFlag00041ffd0','ConstGetter000429150','InitWords00042c1a0','Get00042f4d0','Get00044b060','ZeroPair00044cf60','ZeroOne00044cf80','ConstGetter0004527c0','Invert000459e60','InitTimer00045db50','ZeroPair000454f40','TableBase00046c2e0','FixedMul00044a1f0','FixedDivX00044a240','FixedDivY00044a260','ClearFlag25000499920','TestZero000499960','TestBit210004999a0','SetBit210004999b0','ClearBit210004999c0','ClearBit200004999f0','SetBit20000499a00','TestBit19000499a10','SetBit19000499a20','ClearBit19000499a30','TestBit18000499a40','SetBit18000499a50','ClearBit18000499a60','TestBit17000499a70','SetBit17000499a80','ClearBit17000499a90','OrMember000499aa0','ZeroTriple00047ac10','ZeroOne00047e280','ZeroOne00047e290','IndexedBase00042f4e0','TestMember000499ab0','OrByte00049cf90','OrMember9c00040bae0','StoreMember3000040fdd0','AddMember95500041a4f0','SaveArgs0004a5d20','AndFlags0004a5ee0','InitBytes00049d040','ZeroQuad00049dad0','MaskBytes0004a25e0','OrByte300004a2600','OrByte290004a2610','TestBit200004999d0','IndexedBase00042f430','StoreArg000428760','Counter0004286e0','CopySlot00040d620','CopySlot00040d680','StoreMemberAddr00040d7c0','XorPtr00040fa00','ZeroWords0004a3940']
 for f in fns: h+=(f'long {f}();\n' if f.startswith(('Get','Const')) else f'void {f}();\n')
 h+='void *frefs[] = { '+', '.join(f'(void*){f}' for f in fns)+' };\n'
 if pad>0: h+='LONG leadpad[%d] = { 1 };\n'%pad
 h+='BYTE dta_58f150[%d] = { 1 };\n'%SPAN
 open('harness.c','w').write(h)
 for f in ['sprobe.c','harness.c']:
  try: os.unlink(f[:-2]+'.obj')
  except FileNotFoundError: pass
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:SetA000428110','/map:lk.map','/out:lk.exe','sprobe.obj','harness.obj'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('lk.map').read()
 except: print('linkfail',flush=True);return None
 mm=re.search(r'\s_dta_58f150\s+([0-9a-fA-F]+)',m)
 return int(mm.group(1),16) if mm else None
pad=padstate.get('lead',0)
for it in range(8):
 a=build(pad)
 if a is None: break
 e=a-0x58f150
 print('iter',it,'err',hex(e),flush=True)
 if e==0:
  print('ALL EXACT',flush=True);break
 pad=max(0,pad-e//4)
json.dump({'lead':pad},open('pads.json','w'))
