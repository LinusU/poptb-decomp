import re,subprocess,os
os.chdir('/Users/linus/coding/poptb-decomp/build/revtest/memwrap')
def fill(name,n):
 return 'int %s(void){\n int x=0;\n'%(name)+''.join(' noop1();\n' for _ in range(max(n,0)))+' return x;\n}\n'
CF={'A':1,'B':100}
trims={'trimA':100,'trimB':100}
def build():
 allnames=[]
 for pfx,c in CF.items(): allnames+=[f'{pfx}_{i}' for i in range(c)]
 allnames+=[k for k,v in trims.items() if v>0]
 decls='\n'.join('int %s(void);'%n for n in allnames)+'\n'
 def chain(pfx):
  return ''.join(fill('%s_%d'%(pfx,i),300) for i in range(CF[pfx]))
 files={}
 files['of1.c']='int noop1(void);\n'+decls+chain('B')+fill('trimB',trims['trimB'])
 files['os1.c']='void free_55bdd0(void *a){ }\n'
 files['of2.c']='int noop1(void);\n'+decls+chain('A')+fill('trimA',trims['trimA'])
 files['os2.c']='void *malloc_55c210(long a){ return 0; }\n'+decls+'void *MemAlloc(long);\nvoid MemFree(void*);\nvoid *frefs[] = {'+','.join('(void*)%s'%n for n in allnames)+',(void*)MemAlloc,(void*)MemFree};\n'
 files['o0.c']='int globinc = 1;\nint noop1(void){ return 0; }\n'
 files['o2.c']=open('memprobe.c').read()
 order=['o0.c','o2.c','of1.c','os1.c','of2.c','os2.c']
 for f,content in files.items():
  open(f,'w').write(content)
 for f in order:
  try: os.unlink(f[:-2]+'.obj')
  except FileNotFoundError: pass
  subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/CL.EXE','/nologo','/c','/O2','/MT',f],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if not os.path.exists(f[:-2]+'.obj'): print(f,'compile fail',flush=True);return None
 objs=[f[:-2]+'.obj' for f in order]
 subprocess.run(['../../../local/wibo','../../../local/MSVC420/bin/LINK.EXE','/nologo','/subsystem:console','/incremental:no','/nodefaultlib','/entry:MemAlloc','/map:linkobj.map','/out:linkobj.exe']+objs,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 try: m=open('linkobj.map').read()
 except: print('linkfail',flush=True);return None
 if '_MemAlloc' not in m: print('linkfail2',flush=True);return None
 def addr(sym):
  mm=re.search(re.escape('_'+sym)+r'\s+([0-9a-fA-F]+)',m)
  return int(mm.group(1),16) if mm else None
 keys=['MemAlloc','MemFree','malloc_55c210','free_55bdd0']
 return {k:addr(k) for k in keys}
RT={'MemFree':0x20,'malloc_55c210':0x55c210-0x526630,'free_55bdd0':0x55bdd0-0x526630}
for it in range(20):
 r=build()
 if not r: break
 G=r['MemAlloc']
 errs={k:(r[k]-(G+v)) for k,v in RT.items() if r[k] is not None}
 print('iter',it,{k:hex(v) for k,v in errs.items() if v},flush=True)
 if all(v==0 for v in errs.values()):
  print('ALL EXACT',flush=True);break
 spans=[('MemFree','free_55bdd0','trimB','B',0x55bdd0-0x526650),
        ('free_55bdd0','malloc_55c210','trimA','A',0x440)]
 for a,b,trim,chainn,tgt in spans:
  if r[a] is None or r[b] is None: continue
  act=r[b]-r[a]; diff=tgt-act
  if diff==0: continue
  calls=round(diff/5)
  dchain=round(diff/1504)
  if abs(dchain)>=1:
   CF[chainn]=max(0,CF[chainn]+dchain)
   trims[trim]=max(0,trims[trim]+round((diff-dchain*1504)/5))
  else:
   trims[trim]=max(0,trims[trim]+calls)
print('final',{k:(hex(v) if isinstance(v,int) else v) for k,v in r.items()} if r else None,flush=True)
print('trims',trims,'CF',CF,flush=True)
