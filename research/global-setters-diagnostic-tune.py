import re,subprocess,os,json
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/setters')
# single spanning array covering 0x58f150..0x96aaa2; base must be 8-aligned — 0x58f150 mod8=0
SPAN=0xa69098-0x58f150
# round size up to mod8
SPAN=(SPAN+7)//8*8
SPAN2=0xd05a00-0xd05000
SPAN2=(SPAN2+7)//8*8
padstate={}
try: padstate=json.load(open('pads.json'))
except: pass
def build(pad,pad2):
 h='typedef unsigned char BYTE;\ntypedef unsigned short WORD;\ntypedef long LONG;\nint noop1(void){ return 0; }\n'
 fns=['SetA000428110','CopyB000429090','SetB0004290a0','ZeroQuad000410e00','ClearFlags0004194f0','Get00041cdf0','InitFlag00041ffd0','ConstGetter000429150','InitWords00042c1a0','Get00042f4d0','Get00044b060','ZeroPair00044cf60','ZeroOne00044cf80','ConstGetter0004527c0','Invert000459e60','InitTimer00045db50','ZeroPair000454f40','TableBase00046c2e0','FixedMul00044a1f0','FixedDivX00044a240','FixedDivY00044a260','ClearFlag25000499920','TestZero000499960','TestBit210004999a0','SetBit210004999b0','ClearBit210004999c0','ClearBit200004999f0','SetBit20000499a00','TestBit19000499a10','SetBit19000499a20','ClearBit19000499a30','TestBit18000499a40','SetBit18000499a50','ClearBit18000499a60','TestBit17000499a70','SetBit17000499a80','ClearBit17000499a90','OrMember000499aa0','ZeroTriple00047ac10','ZeroOne00047e280','ZeroOne00047e290','IndexedBase00042f4e0','TestMember000499ab0','OrByte00049cf90','OrMember9c00040bae0','StoreMember3000040fdd0','AddMember95500041a4f0','SaveArgs0004a5d20','AndFlags0004a5ee0','InitBytes00049d040','ZeroQuad00049dad0','MaskBytes0004a25e0','OrByte300004a2600','OrByte290004a2610','TestBit200004999d0','IndexedBase00042f430','StoreArg000428760','Counter0004286e0','CopySlot00040d620','CopySlot00040d680','StoreMemberAddr00040d7c0','XorPtr00040fa00','ZeroWords0004a3940','OrStride45000431b90','SetStride45000430e40','OrStride12000451330','AndStride12000451350','TestStride12000451370','ZeroWordsOr0004a3920','ZeroByte0004a9c40','StoreByte0004af630','ZeroByte0004b00c0','Get0004b1d50','Get0004b2140','GetPlusC0004b2650','GetPlus5c0004b2660','SetOne0004c2fb0','SetOneArg0004c2fc0','StoreByte0004c30d0','ShiftMember0004c4d20','CopyMember0004c5a00','ExtractBits0004de740','ShiftCopy0004de7f0','StoreArgs0004e3590','CopyGlobal0004e4580','InitState0004f0de0','IndexedShift0004f20b0','StoreMemberByte0004f24c0','GetMember0004f25a0','OrFlag0004f2a50','OrMember0004f2a60','AndMember0004f2e20','GetByteMember0004f3af0','TestByteMember0004f3b00','OrMemberStore0004f52d0','StoreMemberByte0004f52f0','StoreMemberWord0004f5d10','TestMemberBit0004f6720','ConstGetter0004f9460','ZeroQuad0004fc980','ZeroPair0004fd7b0','ZeroOne0004fdbb0','CopyGlobal0004fe260','TestWord280004ff3e0','TestWord400004ff3f0','TestWord20004ff420','TestHighBit0004ff450','CopyPair0004ffa90','OrByte000500a20','StoreMemberImm0005016f0','StoreArgRet000509460','OrMember7600050c820','OrMember7600050c830','StoreMemberImm000518620','TestByteD0004ff080','ConstGetter0005276f0','ZeroQuad000527ba0','ZeroQuad000527bd0','StoreAddr000527c60','StoreAddr000527c80','StoreAddr000527ca0','StoreAddr000527cc0','Get00052a6e0','Set00052a6f0','Get00052a700','Get00052a780','Set00052a790','StoreWordRet00052a7a0','MemberDiff00052c230','MemberDiff00052c240','GetMember0005470f0','OrMember680005485d0','OrMember680005485e0','OrMember680005485f0','OrMember6800054be90','GetByteIndexed000526a10','Get000526d10','ConstAddr00052e0e0','ConstAddr00054e190','StorePair00054e170','ConstAddr000555cd0','ConstAddr000556310','ConstAddr0005597a0','ConstAddr000559d40','ConstAddr000559eb0','ConstAddr00055a170','BumpRead00055fce0','BumpRead000561780','ConstNeg100056f200','ConstNeg100056f210','BigEndianRead0005516a0','CopySlot00040d6e0','CopySlot00040d740','CopySlot00040d7a0','TestMember4000004f2e00','TestHighBit0004fee70','TestHighBit0004ff400','TestBits0004ff4f0','GetWordMember0004f21e0','GetByteMember0004f2430','GetByteMember0004f2480','ConstNeg100056f290','ConstNeg1000571280','StoreArg0005739e0','TestByte110004ff0e0','TestByte70004ff3c0','ZeroSix000410bd0','OrSix000418de0','StoreWords000419a60','InitDiv00041d410','InitMembers00042a070','AddWordTriple000401ac0','OrAndMember00040cb90','OrIndexedBit000408e30','ZeroMulti00044b100','MemsetPair00044ddc0','MemsetInit000454ea0','StoreWords0004492f0','TestIndexedBit000425110','MemsetTriple00042c1c0','StoreMembers00040cc30','ReadStrided00041cdc0','TestStrided00041b4c0','ReadNested000432210','StridedOr20000000049a130','StridedAnd20000000049a160','StridedTest20000000049a190','StridedOr4000000049a1c0','StridedOr2000000049a1f0','StridedMaskByte0004a16f0','InitPtrs00049b640','MemsetTriple00048c620','Stride30Add000450e30','InitRect00040cde0','CopyBlock0004a2920','FixedMulAdd00044a210','StridedByteOp0004386d0','IndexedStore00048c650','AddMembers000401ac0','StridedCmp00041b4c0','ScaleInit00041d410','Cross2d00046dbb0','ScaledDivide00049bb20','zztrail00000000','MemberAndSeq000462770','MemberZeroOr0004a3920','PairStore0004c2fc0','WordStoreArg0004f5d10','ByteEq0xd0004ff080','ByteEq0x110004ff0e0','ByteEq70004ff3c0','StructCopy00054de40','BytePairRead0005516a0','zztrail200000000']
 for f in fns: h+=(f'long {f}();\n' if f.startswith(('Get','Const')) else f'void {f}();\n')
 h+='void *frefs[] = { '+', '.join(f'(void*){f}' for f in fns)+' };\n'
 if pad>0: h+='LONG leadpad[%d] = { 1 };\n'%pad
 h+='int _fltused = 1;\nBYTE dta_58f150[%d] = { 1 };\n'%SPAN
 if pad2>0: h+='LONG leadpad2[%d] = { 1 };\n'%pad2
 h+='BYTE dtb_d05000[%d] = { 1 };\n'%SPAN2
 open('harness.c','w').write(h)
 for f in ['sprobe.c','harness.c']:
  try: os.unlink(f[:-2]+'.obj')
  except FileNotFoundError: pass
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT','/I','../../../local/MSVC420/include',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:SetA000428110','/map:lk.map','/out:lk.exe','sprobe.obj','harness.obj'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('lk.map').read()
 except: print('linkfail',flush=True);return None
 mm=re.search(r'\s_dta_58f150\s+([0-9a-fA-F]+)',m)
 mm2=re.search(r'\s_dtb_d05000\s+([0-9a-fA-F]+)',m)
 return (int(mm.group(1),16) if mm else None,int(mm2.group(1),16) if mm2 else None)
pad=padstate.get('lead',0)
pad2=padstate.get('lead2',0)
for it in range(10):
 a,b=build(pad,pad2)
 if a is None: break
 e=a-0x58f150
 e2=(b-0xd05000) if b else 0
 print('iter',it,'err',hex(e),hex(e2),flush=True)
 if e==0 and e2==0:
  print('ALL EXACT',flush=True);break
 pad=max(0,pad-e//4)
 pad2=max(0,pad2-e2//4)
json.dump({'lead':pad,'lead2':pad2},open('pads.json','w'))
