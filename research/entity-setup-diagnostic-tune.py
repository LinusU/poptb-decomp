import re,subprocess,os
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/bd820')
def fill(name,n):
 return 'int %s(void){\n int x=0;\n'%(name)+''.join(' noop1();\n' for _ in range(max(n,0)))+' return x;\n}\n'
CF={'A2':69,'B1':179,'B2':100,'C1':40,'F':329}
trims={'trimA1':564,'trimA2':284,'trimB1':292,'trimB2':30,'trimB3':337,'trimB4':1,'trimE':0,'trimL':30,'trimC1':200,'trimC2':20,'trimC3':2000,'trimI':90,'trimF':200,'trimD':110}
pads={'pad0':1372156,'gapA0':4,'gapA1':8,'padF0':40,'padF1':64,'padM1':0x2c1744,'padP':0x6f78,'padM2':0x12006c,'padE':4,'padX':0x208-12,'padN':0,'padN2':0}
# padX note: mem_a4 end -> res_b0 is 0x208 total; res arrays consume exact slots; see emission
def build():
 allnames=[]
 for pfx,c in CF.items(): allnames+=[f'{pfx}_{i}' for i in range(c)]
 allnames+=[k for k,v in trims.items() if v>0]
 decls='\n'.join('int %s(void);'%n for n in allnames)+'\n'
 def chain(pfx):
  return ''.join(fill('%s_%d'%(pfx,i),300) for i in range(CF[pfx]))
 o1='typedef unsigned char BYTE;\ntypedef long LONG;\nint globinc = 1;\nint noop1(void){ return 0; }\n'+decls
 o1+='void fn_42af10(void){ }\n'+chain('F')+fill('trimF',trims['trimF'])+'void Close_4a3200(void){ }\n'+fill('trimA1',trims['trimA1'])
 o1+='void Free_4a3d20(void){ }\n'+chain('A2')+fill('trimA2',trims['trimA2'])
 open('o1.c','w').write(o1)
 open('o2es.c','w').write(open('entsetprobe.c').read()+'\nint noop1(void);\n'+fill('trimD',trims['trimD']))
 open('o2rel.c','w').write(open('reloadprobe.c').read()+'\nint noop1(void);\n'+fill('trimI',trims['trimI']))
 open('o2s.c','w').write(open('shutdownprobe.c').read())
 open('o2r.c','w').write(open('resinitprobe.c').read())
 open('o2a.c','w').write(open('entityprobe.c').read()+'\nint noop1(void);\n'+(fill('trimE',trims['trimE']) if trims['trimE']>0 else '')+'void LightingResources_4bd700(int mode){ }\n'+fill('trimL',trims['trimL']))
 open('o2.c','w').write(open('resprobe.c').read())
 open('o2b.c','w').write(open('setupprobe.c').read())
 o3='typedef unsigned char BYTE;\ntypedef long LONG;\ntypedef short SHORT;\ntypedef unsigned long ULONG;\nint noop1(void);\n'+decls
 o3+=chain('B1')+fill('trimB1',trims['trimB1'])
 o3+='long Open_5001b0(const void *a, void *b){ return 0; }\n'+chain('B2')+fill('trimB2',trims['trimB2'])
 o3+='long Read_525f80(const void *a, void *b, long c, void *d){ return 0; }\n'+fill('trimB3',trims['trimB3'])
 o3+='void *MemAlloc_526630(long a){ return 0; }\n'+fill('trimB4',trims['trimB4'])
 o3+='void MemFree_526650(void *a){ }\n'+fill('trimC1',trims['trimC1'])
 o3+='void ResourceInit(int);\n'
 o3+='long Read_527380(const void *a, void *b, void *c){ return 0; }\n'+fill('trimC2',trims['trimC2'])
 o3+='void CloseRes_5274f0(void *a){ }\n'+chain('C1')+fill('trimC3',trims['trimC3'])
 o3+='void Fmt_55b450(void *a, const void *b, long c){ }\n'
 o3+='void EntityResources(int);\nvoid ShutdownTerrainResources(void);\nvoid ReloadTerrain(void);\nvoid EntitySetup(void);\n'
 o3+='void *frefs[] = {'+','.join('(void*)%s'%n for n in allnames)+',(void*)noop1,(void*)EntitySetup,(void*)ReloadTerrain,(void*)EntityResources,(void*)ResourceInit,(void*)ShutdownTerrainResources};\n'
 # data — emit in ascending target order
 o3+='BYTE pad0[%d] = { 1 };\nBYTE shutdown_flag_5d45a8 = 0;\nLONG terrain_flags_5d45ac = 0;\n'%pads['pad0']
 o3+='BYTE gapA0[%d] = { 1 };\nBYTE *mem_5d45b4 = 0;\nBYTE gapA1[%d] = { 1 };\nBYTE *mem_5d45bc = 0;\nBYTE *mem_5d45c0 = 0;\nBYTE *mem_5d45c4 = 0;\n'%(pads['gapA0'],pads['gapA1'])
 o3+='BYTE padF0[%d] = { 1 };\nBYTE strings_5d45f0[0x70] = { 1 };\n'%(pads['padF0'])
 o3+='BYTE padM1[%d] = { 1 };\nBYTE display_mode_895da4[4] = { 1 };\nBYTE padP[%d] = { 1 };\nBYTE path_table_89cd20[4] = { 1 };\nBYTE padM2[%d] = { 1 };\nBYTE *entity_table_9bcd90 = 0;\n'%(pads['padM1'],pads['padP'],pads['padM2'])
 o3+='BYTE padE[%d] = { 1 };\nULONG res_9bcd98[3] = { 1 };\nBYTE *mem_9bcda4 = 0;\n'%pads['padE']
 o3+='BYTE padX[%d] = { 1 };\nULONG res_9bcfb0[3] = { 1 };\nLONG object_tail_9bcfbc = 0;\nLONG object_free_9bcfc0 = 0;\nLONG rescopy_9bcfc4 = 0;\nSHORT *object_index_9bcfc8 = 0;\nLONG rescopy_9bcfcc = 0;\nLONG entity_count_9bcfd0 = 0;\nBYTE *entity_recs_9bcfd4 = 0;\nBYTE *object_base_9bcfd8 = 0;\nlong *predptr = 0;\n'%pads['padX']
 open('o3.c','w').write(o3)
 for f in ['o1.c','o2es.c','o2rel.c','o2s.c','o2r.c','o2a.c','o2.c','o2b.c','o3.c']:
  try: os.unlink(f[:-2]+'.obj')
  except FileNotFoundError: pass
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:TerrainResources','/map:linkobj.map','/out:linkobj.exe','o1.obj','o2es.obj','o2rel.obj','o2s.obj','o2r.obj','o2a.obj','o2.obj','o2b.obj','o3.obj'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('linkobj.map').read()
 except: print('linkfail',flush=True);return None
 if '_TerrainResources' not in m: print('linkfail2',flush=True);return None
 def addr(sym):
  mm=re.search(re.escape('_'+sym)+r'\s+([0-9a-fA-F]+)',m)
  return int(mm.group(1),16) if mm else None
 keys=['fn_42af10','EntitySetup','ReloadTerrain','TerrainResources','ShutdownTerrainResources','LightingResources_4bd700','ResourceInit','EntityResources','Close_4a3200','Free_4a3d20','TerrainSetup_4bd950','Open_5001b0','Read_525f80','MemAlloc_526630','MemFree_526650','Read_527380','CloseRes_5274f0','Fmt_55b450','shutdown_flag_5d45a8','terrain_flags_5d45ac','mem_5d45b4','mem_5d45bc','mem_5d45c0','mem_5d45c4','strings_5d45f0','display_mode_895da4','path_table_89cd20','entity_table_9bcd90','res_9bcd98','mem_9bcda4','res_9bcfb0','object_tail_9bcfbc','object_free_9bcfc0','rescopy_9bcfc4','object_index_9bcfc8','rescopy_9bcfcc','entity_count_9bcfd0','entity_recs_9bcfd4','object_base_9bcfd8']
 return {k:addr(k) for k in keys}
RT={'fn_42af10':-600336,'ShutdownTerrainResources':-0x3e0,'LightingResources_4bd700':-0x120,'ResourceInit':-0x360,'EntityResources':-0x1d0,'Close_4a3200':-0x1a620,'Free_4a3d20':-0x19b00,'TerrainSetup_4bd950':0x130,'Open_5001b0':0x42990,'Read_525f80':0x68760,'MemAlloc_526630':0x68e10,'MemFree_526650':0x68e30,'Read_527380':0x69b60,'CloseRes_5274f0':0x69cd0,'Fmt_55b450':0x9dc30}
DT={'terrain_flags_5d45ac':0x5d45ac,'mem_5d45b4':0x5d45b4,'shutdown_flag_5d45a8':0x5d45a8,'mem_5d45bc':0x5d45bc,'mem_5d45c0':0x5d45c0,'mem_5d45c4':0x5d45c4,'strings_5d45f0':0x5d45f0,'display_mode_895da4':0x895da4,'path_table_89cd20':0x89cd20,'entity_table_9bcd90':0x9bcd90,'res_9bcd98':0x9bcd98,'mem_9bcda4':0x9bcda4,'res_9bcfb0':0x9bcfb0,'object_tail_9bcfbc':0x9bcfbc,'object_free_9bcfc0':0x9bcfc0,'rescopy_9bcfc4':0x9bcfc4,'object_index_9bcfc8':0x9bcfc8,'rescopy_9bcfcc':0x9bcfcc,'entity_count_9bcfd0':0x9bcfd0,'entity_recs_9bcfd4':0x9bcfd4,'object_base_9bcfd8':0x9bcfd8}
for it in range(20):
 r=build()
 if not r: break
 G=r['TerrainResources']
 errs={k:(r[k]-(G+v)) for k,v in RT.items() if r[k] is not None}
 dd={k:(r[k]-t) for k,t in DT.items() if r[k]}
 print('iter',it,{k:hex(v) for k,v in errs.items() if v},'data',{k:hex(v) for k,v in dd.items() if v},flush=True)
 if all(v==0 for v in errs.values()) and all(v==0 for v in dd.values()):
  print('ALL EXACT',flush=True);break
 spans=[('ResourceInit','EntityResources','trimR','Rx',0x190),
        ('EntityResources','LightingResources_4bd700','trimE','Ex',0xb0),
        ('LightingResources_4bd700','TerrainResources','trimL','Lx',0x120),
        ('fn_42af10','Close_4a3200','trimF','F',0x782f0),('Close_4a3200','Free_4a3d20','trimA1','A1x',0xb20),
        ('Free_4a3d20','ReloadTerrain','trimA2','A2',0x4bd170-0x4a3d20),('EntitySetup','ReloadTerrain','trimD','Dx',0x340),('ReloadTerrain','ShutdownTerrainResources','trimI','Ix',0x2d0),
        ('TerrainSetup_4bd950','Open_5001b0','trimB1','B1',0x42860),
        ('Open_5001b0','Read_525f80','trimB2','B2',0x25dd0),
        ('Read_525f80','MemAlloc_526630','trimB3','B3x',0x6b0),
        ('MemAlloc_526630','MemFree_526650','trimB4','B4x',0x20),
        ('MemFree_526650','Read_527380','trimC1','C1x',0xd30),
        ('Read_527380','CloseRes_5274f0','trimC2','C2x',0x170),
        ('CloseRes_5274f0','Fmt_55b450','trimC3','C1',0x33f60)]
 for a,b,trim,chainn,tgt in spans:
  if r[a] is None or r[b] is None: continue
  act=r[b]-r[a]; diff=tgt-act
  if diff==0: continue
  calls=round(diff/5)
  if chainn in CF:
   dchain=round(diff/1504)
   if abs(dchain)>=1:
    CF[chainn]=max(0,CF[chainn]+dchain)
    trims[trim]=max(0,trims[trim]+round((diff-dchain*1504)/5))
   else:
    trims[trim]=max(0,trims[trim]+calls)
  else:
   trims[trim]=max(0,trims[trim]+calls)
 def rel(k,base): return dd.get(k,0)-dd.get(base,0)
 fb=[('pad0',dd.get('terrain_flags_5d45ac',0)),
     ('gapA0',rel('mem_5d45b4','terrain_flags_5d45ac')),
     ('gapA1',rel('mem_5d45bc','mem_5d45b4')),
     ('gapA1x',rel('mem_5d45c0','mem_5d45bc')+0),
     
     ('padM1',rel('display_mode_895da4','strings_5d45f0')),
     ('padP',rel('path_table_89cd20','display_mode_895da4')),
     ('padM2',rel('entity_table_9bcd90','path_table_89cd20')),
     ('padE',rel('res_9bcd98','entity_table_9bcd90')),
     ('padX',rel('res_9bcfb0','mem_9bcda4'))]
 for pn,e in fb:
  if e: pads[pn]=max(1,pads[pn]-e)
print('final',{k:(hex(v) if isinstance(v,int) else v) for k,v in r.items()} if r else None,flush=True)
print('trims',trims,'pads',pads,flush=True)
