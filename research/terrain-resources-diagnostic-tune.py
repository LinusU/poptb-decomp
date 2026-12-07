import re,subprocess,os
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/bd820')
def fill(name,n):
 return 'int %s(void){\n int x=0;\n'%(name)+''.join(' noop1();\n' for _ in range(max(n,1)))+' return x;\n}\n'
CF={'A2':69,'B1':179,'B2':100}
def build(trims,pads):
 allnames=[]
 for pfx,c in CF.items(): allnames+=[f'{pfx}_{i}' for i in range(c)]
 allnames+=list(trims.keys())
 decls='\n'.join(f'int {n}(void);' for n in allnames)+'\n'
 def chain(pfx):
  return ''.join(fill(f'{pfx}_{i}',300) for i in range(CF[pfx]))
 o1='typedef unsigned char BYTE;\ntypedef long LONG;\nint globinc = 1;\nint noop1(void){ return 0; }\n'+decls
 o1+='void Close_4a3200(void){ }\n'+fill('trimA1',trims['trimA1'])
 o1+='void Free_4a3d20(void){ }\n'+chain('A2')+fill('trimA2',trims['trimA2'])
 open('o1.c','w').write(o1)
 open('o2.c','w').write(open('resprobe.c').read())
 open('o2b.c','w').write(open('setupprobe.c').read())
 o3='typedef unsigned char BYTE;\ntypedef long LONG;\ntypedef short SHORT;\nint noop1(void);\n'+decls
 o3+=chain('B1')+fill('trimB1',trims['trimB1'])
 o3+='long Open_5001b0(const void *a, void *b){ return 0; }\n'+chain('B2')+fill('trimB2',trims['trimB2'])
 o3+='long Read_525f80(const void *a, void *b, long c, void *d){ return 0; }\n'+fill('trimB3',trims['trimB3'])
 o3+='void *MemAlloc_526630(long a){ return 0; }\n'+fill('trimB4',trims['trimB4'])
 o3+='void MemFree_526650(void *a){ }\n'
 o3+='void *frefs[] = {'+','.join('(void*)%s'%n for n in allnames)+',(void*)noop1};\n'
 o3+='BYTE pad0[%d] = { 1 };\nLONG terrain_flags_5d45ac = 0;\n'%pads['pad0']
 o3+='BYTE gapA0[%d] = { 1 };\nBYTE *mem_5d45b4 = 0;\nBYTE gapA1[%d] = { 1 };\nBYTE *mem_5d45c0 = 0;\nBYTE *mem_5d45c4 = 0;\n'%(pads['gapA0'],pads['gapA1'])
 o3+='BYTE padM1[%d] = { 1 };\nBYTE display_mode_895da4[4] = { 1 };\nBYTE padM2[%d] = { 1 };\nBYTE *mem_9bcda4 = 0;\n'%(pads['padM1'],pads['padM2'])
 o3+='BYTE padX[%d] = { 1 };\nLONG object_tail_9bcfbc = 0;\nLONG object_free_9bcfc0 = 0;\nBYTE padN[%d] = { 1 };\nSHORT *object_index_9bcfc8 = 0;\n'%(pads['padX'],pads['padN'])
 o3+='BYTE gapB[%d] = { 1 };\nBYTE *object_base_9bcfd8 = 0;\n'%pads['gapB']
 open('o3.c','w').write(o3)
 for f in ['o1.c','o2.c','o2b.c','o3.c']:
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:TerrainResources','/map:linkobj.map','/out:linkobj.exe','o1.obj','o2.obj','o2b.obj','o3.obj'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('linkobj.map').read()
 except: print('linkfail',flush=True);return None
 if '_TerrainResources' not in m: print('linkfail2',flush=True);return None
 def addr(sym):
  mm=re.search(re.escape('_'+sym)+r'\s+([0-9a-fA-F]+)',m)
  return int(mm.group(1),16) if mm else None
 return {k:addr(k) for k in ['TerrainResources','mem_5d45b4','display_mode_895da4','object_tail_9bcfbc','object_free_9bcfc0','Close_4a3200','Free_4a3d20','TerrainSetup_4bd950','Open_5001b0','Read_525f80','MemAlloc_526630','MemFree_526650','terrain_flags_5d45ac','mem_5d45c0','mem_5d45c4','object_base_9bcfd8','mem_9bcda4','object_index_9bcfc8']}
RT={'Close_4a3200':-0x1a620,'Free_4a3d20':-0x19b00,'TerrainSetup_4bd950':0x130,'Open_5001b0':0x42990,'Read_525f80':0x68760,'MemAlloc_526630':0x68e10,'MemFree_526650':0x68e30}
DT={'mem_5d45b4':0x5d45b4,'display_mode_895da4':0x895da4,'object_tail_9bcfbc':0x9bcfbc,'object_free_9bcfc0':0x9bcfc0,'terrain_flags_5d45ac':0x5d45ac,'mem_5d45c0':0x5d45c0,'mem_5d45c4':0x5d45c4,'object_base_9bcfd8':0x9bcfd8,'mem_9bcda4':0x9bcda4,'object_index_9bcfc8':0x9bcfc8}
trims={'trimA1':564,'trimA2':284,'trimB1':292,'trimB2':100,'trimB3':100,'trimB4':1}
pads={'pad0':1372164,'gapA0':4,'gapA1':8,'padM1':3413980,'padM2':1208316,'padX':532,'padN':4,'gapB':12}
for it in range(20):
 r=build(trims,pads)
 if not r: break
 G=r['TerrainResources']
 errs={k:(r[k]-(G+v)) for k,v in RT.items() if r[k] is not None}
 dd={k:(r[k]-t) for k,t in DT.items() if r[k]}
 print('iter',it,{k:hex(v) for k,v in errs.items()},'data',{k:hex(v) for k,v in dd.items()},flush=True)
 if all(v==0 for v in errs.values()) and all(v==0 for v in dd.values()):
  print('ALL EXACT',flush=True);break
 spans=[('Close_4a3200','Free_4a3d20','trimA1','A1x',0xb20),
        ('Free_4a3d20','TerrainResources','trimA2','A2',0x19b00),
        ('TerrainSetup_4bd950','Open_5001b0','trimB1','B1',0x42860),
        ('Open_5001b0','Read_525f80','trimB2','B2',0x25dd0),
        ('Read_525f80','MemAlloc_526630','trimB3','B3x',0x6b0),
        ('MemAlloc_526630','MemFree_526650','trimB4','B4x',0x20)]
 for a,b,trim,chainn,tgt in spans:
  if r[a] is None or r[b] is None: continue
  act=r[b]-r[a]; diff=tgt-act
  if diff==0: continue
  calls=round(diff/5)
  if chainn in CF:
   # adjust chain count for bulk, trim for remainder
   dchain=round(diff/1504)
   if abs(dchain)>=1:
    CF[chainn]=max(0,CF[chainn]+dchain)
    trims[trim]=max(1,trims[trim]+(round((diff-dchain*1504)/5)))
   else:
    trims[trim]=max(1,trims[trim]+calls)
  else:
   trims[trim]=max(1,trims[trim]+calls)
 def rel(k,base): return dd.get(k,0)-dd.get(base,0)
 fb=[('pad0',dd.get('terrain_flags_5d45ac',0)),
     ('gapA0',rel('mem_5d45b4','terrain_flags_5d45ac')),
     ('gapA1',rel('mem_5d45c0','mem_5d45b4')),
     ('padM1',rel('display_mode_895da4','mem_5d45c4')),
     ('padM2',rel('mem_9bcda4','display_mode_895da4')),
     ('padX',rel('object_tail_9bcfbc','mem_9bcda4')),
     ('padN',rel('object_index_9bcfc8','object_free_9bcfc0')),
     ('gapB',rel('object_base_9bcfd8','object_index_9bcfc8'))]
 for pn,e in fb:
  if e: pads[pn]=max(1,pads[pn]+e*-1 if pn=='pad0' and False else pads[pn]+e*0)  # placeholder
 # correct feedback: increase pad by error when symbol below target (negative err means below? err=actual-target; negative=too low->grow pad)
 for pn,e in fb:
  if e:
   pads[pn]=max(1,pads[pn]-e)
print('final',{k:(hex(v) if isinstance(v,int) else v) for k,v in r.items()} if r else None,flush=True)
print('trims',trims,'pads',pads,flush=True)
