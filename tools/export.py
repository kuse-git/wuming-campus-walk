"""Repack the earlier Blender-derived quad cache for the interactive edition.
Run from campus/. This program reads only campus models and shader materials.
"""
from pathlib import Path
import json,numpy as np,struct,sys,zlib,cv2,shutil,io,math
HERE=Path(__file__).resolve().parents[1]
P=HERE/'scene-source'
if not P.is_dir():P=HERE.parent/'work'
D=HERE/'game'/'data';D.mkdir(parents=True,exist_ok=True)
REF=P/'assets'
EX=HERE/'build'/'survey';IN=P/'stage'/'inside';AC=P/'motion'
def js(p):return json.loads(p.read_text(encoding='utf8'))
ext=js(EX/'layout.json');ind=js(IN/'layout.json');cast=js(AC/'cast.json')
def u32(n):return struct.pack('<I',n)
def put(f,s):
 data=s.encode('utf8');f.write(u32(len(data))+data)
def arr(f,a):
 a=np.asarray(a,dtype='<f4',order='C');f.write(u32(len(a))+a.tobytes())
def packed(name,f):
 b=f.getvalue();blob=zlib.compress(b,4);(D/name).write_bytes(u32(len(b))+blob)
 print(name,len(b),len(blob),flush=True)
def quad(part,folder):
 with np.load(folder/part['file'])as file:
  p=file['q'].astype('f4');m=file['m'].astype('f4')
 if folder==AC:m[m>=80]+=28
 inside_slots=(m>=71) if folder==IN else None
 n=np.cross(p[:,2]-p[:,0],p[:,3]-p[:,1])
 n/=np.maximum(np.linalg.norm(n,axis=1,keepdims=True),1e-10)
 a=np.empty((len(p),4,8),'f4')
 a[:,:,:3]=p;a[:,:,3:6]=n[:,None,:];a[:,:,6]=m[:,None];a[:,:,7]=part['build']
 if folder==EX:
  sign=m>=1000
  a[sign,:,6]+=np.float32([0,.25,.25,0])
  a[sign,:,7]=np.float32([512.25,512.25,512.,512.])
 if '分类书架'in part['name']:
  idx=(m>=82)&(abs(n[:,1])>.99)
  if idx.any():
   q=p[idx][:,:,[0,2]];st=(q-q.min(1,keepdims=True))/np.maximum(np.ptp(q,axis=1,keepdims=True),1e-4)
   st[n[idx,1]>0,:,0]=1.-st[n[idx,1]>0,:,0]
   a[idx,:,6]+=st[:,:,0]*.21875
   a[idx,:,7]=200+(np.arange(len(q))%32)[:,None]+.5*st[:,:,1]
 if folder==IN:a[inside_slots,:,6]+=137
 return a
def mesh():
 for folder,layout,name in [(EX,ext,'campus.wm'),(IN,ind,'library.wm')]:
  f=io.BytesIO();f.write(u32(len(layout['groups'])))
  for i,g in enumerate(layout['groups']):
   put(f,g['name'])
   a=quad(g,folder)
   arr(f,a)
  packed(name,f)
 f=io.BytesIO()
 arr(f,ext['trees']);arr(f,ext['lights'])
 for k in range(4):
  for lod in range(4):arr(f,np.load(REF/f'tree{k}_{lod}.npy').reshape(-1,4,10))
 f.write(u32(len(cast['models'])))
 for c in cast['models']:
  put(f,c['name']);put(f,c['kind'])
  arr(f,np.concatenate([quad(p,AC)for p in c['parts']]))
 sys.path.insert(0,str(P));sys.path.insert(0,str(HERE/'survey'))
 import routes
 f.write(u32(len(routes.emplace)))
 for k,pos,dir,length,speed,offs,heading,scale,phase,omega in routes.emplace:
  put(f,k)
  f.write(np.float32([*pos,*dir,length,speed,offs,heading,scale,phase,omega]).tobytes())
 f.write(u32(len(routes.fixed)))
 for k,m in routes.fixed:
  put(f,k);f.write(np.float32(m).tobytes())
 print('routes',len(routes.emplace),'parked',len(routes.fixed))
 packed('life.wm',f)
def rgb(col):
 c=np.array([int(col[j:j+2],16)for j in range(0,6,2)],'f4')/255.
 return ((c+.055)/1.055)**2.4
def textures():
 f=io.BytesIO();meta=np.zeros((2,256,4),'f4');meta[1,:,0]=-1.
 keys=['clean_asphalt']
 for source,start,delta in [(ind['mats'],0,0),(ext['mats'],0,0),(cast['mats'],80,28)]:
  for i,(s,(col,k,tex,ts)) in enumerate(source.items()):
   if i<start:continue
   if tex and tex not in keys:keys.append(tex)
   slot=i+137 if source is ind['mats'] and i>=71 else i+delta
   meta[0,slot,:3]=rgb(col);meta[0,slot,3]=k;meta[1,slot,:2]=[keys.index(tex) if tex else -1,ts]
 f.write(meta.tobytes());f.write(u32(len(keys)))
 for key in keys:
  a=cv2.imread(str(REF/(key+'.jpg')),0);a=cv2.resize(a,(768,768),interpolation=cv2.INTER_AREA).astype('f4')
  a=np.clip((a-np.mean(a))*(27./max(8.,float(a.std())))+132.,0.,255.)
  f.write(np.uint8(a).tobytes())
 for i in range(3):
  a=cv2.imread(str(REF/f'bough{i}.png'),-1)[:,:,[2,1,0,3]]
  assert a.shape==(512,512,4)
  f.write(np.ascontiguousarray(a).tobytes())
 for i,(key,strength) in enumerate([('kloofendal_48d_partly_cloudy_puresky',.545),('industrial_sunset_02_puresky',.6),('qwantani_dusk_1_puresky',.293),('qwantani_night_puresky',.032)]):
  a=cv2.imread(str(REF/(key+'_4k.hdr')),-1)
  a=a[:a.shape[0]//2,:,::-1].copy()
  a=a/np.percentile(a[::4,::4],55)*strength
  if i<2:
   y=a@np.array([.22,.7,.08],'f4')
   a=np.maximum(.023,a+(a-y[:,:,None])*.47)
  if i==3:a*=np.array([.36,.62,1.2])
  a=cv2.resize(a,(2048,512),interpolation=cv2.INTER_AREA)
  f.write(np.float16(np.clip(a,0.,10.8)).tobytes())
 packed('lighting.wm',f)
 for src,name in [(EX/'bake.png','bake'),(REF/'etch.png','etch'),(REF/'type.png','type'),(REF/'pennant.png','pennant'),(REF/'school.png','school')]:
  shutil.copyfile(src,D/(name+'.png'))
 print('textures',keys,flush=True)
if __name__=='__main__':
 if 'mesh'in sys.argv or len(sys.argv)==1:mesh()
 if 'textures'in sys.argv or len(sys.argv)==1:
  if (REF/'clean_asphalt.jpg').is_file():textures()
  elif (D/'lighting.wm').is_file():
   if (EX/'bake.png').is_file():shutil.copyfile(EX/'bake.png',D/'bake.png')
   print('Retained the packed lighting and materials supplied with the scene kit.')
  else:raise FileNotFoundError('Restore game/data/lighting.wm from the original source package')

