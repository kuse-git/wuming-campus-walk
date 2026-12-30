"""Vector top-view map rasterized from the same world-space mesh used for collisions."""
from pathlib import Path
import numpy as np,cv2,json
base=Path(__file__).resolve().parents[1]
root=base/'build'/'survey'
layout=json.loads((root/'layout.json').read_text(encoding='utf8'))
S=2
W,H=2400*S,900*S
def clr(h):return tuple(int(h[i:i+2],16) for i in (4,2,0))
def mp(p):
 a=np.array(p,dtype='f4')
 a[...,0]+=1040;a[...,1]=750-a[...,1]
 return np.int32(np.rint(a*S))
b=np.zeros((H,W,3),'uint8');b[:]=clr('c5d9b2')
ground,buildings=[],[]
colors='f0ebda f7f3e3 d5b499 ca7056 c45b40 a6523e 577e81 b0aaa4 5e8685 629397 526366 ecb65b ac3b2e 526970 f6da7b e1c38e e9dfc9 dbd1bb fff6e0 f8efd5 faf8e6 f8efd5 aacd95 aac294 63a579 81b77a 90a579 e0bb77 67b7c8 ffefd5 d27054 7cb688 74ad83 4c98a6 459c8d f49e52 57a6a3 55aaa1 c46a40 d19767 cfa97f fde8db dbaa43 d9b392 515b62 f9edcd b09588 e0b88c b05f44 e1d5ba faecde e26b55 72a2a6 91b888 f4e2c2 a1b3cf b3bb77 b0c895 b1c591 b9bb7b c6d5ae b6c295 a7c190 76b08d 637275 c29b82 81999e 716f5c 99765d f7e1bc 395151'.split()
for idx,part in enumerate(layout['groups']):
 if idx in (49,50) or idx>=55:continue
 f=np.load(root/part['file'])
 p=f['q'];m=f['m']
 n=np.cross(p[:,2]-p[:,0],p[:,3]-p[:,1])*.5
 area=np.abs(n[:,2]);z=p[:,:,2].mean(1)
 uv=mp(p[:,:,:2]);hi=uv.max(1);lo=uv.min(1)
 which=(hi[:,0]>=0)&(hi[:,1]>=0)&(lo[:,0]<=W)&(lo[:,1]<=H)&(area>.38)&(z>-2.2)&(m!=20)&(m!=21)&(m<71)
 if idx==48:which&=(z<.1)
 for i in np.nonzero(which)[0]:
  mat=int(m[i]);el=z[i]
  onTop=(el>3.27 and mat not in (24,25,26,27) and idx not in (1,2,4,5,7,14,16,18,20,21,22,27,28,29,30,31,32))
  a=(float(el),mat,uv[i],idx,float(area[i]))
  if onTop:buildings.append(a)
  elif mat not in (26,) and (el<3.3 or area[i]>6):ground.append(a)
print(len(ground),len(buildings))
for el,mat,u,idx,area in sorted(ground,key=lambda x:x[0]):
 col=colors[mat]
 if el>1.5 and mat not in (24,25,26,27,28,29,30,31,32,33,34):col='efe6cb'
 cv2.fillConvexPoly(b,u,clr(col))
rng=np.random.default_rng(13)
palette=[clr(x)for x in ('88b889','78ad84','7eaf87','6aa281','85b485','679a79','92bb89')]
for x,y,z,s,k,a,c,d in layout['trees']:
 if not(-1050<x<1370 and -160<y<760):continue
 x,y=map(int,mp([x,y]));r=max(2,int((1.14+.25*s)*S)) if -850*S<x-1040*S<1284*S and 173*S<y<762*S else max(3,int((2.15+.87*s)*S))
 col=palette[int(rng.integers(0,len(palette)))]
 cv2.circle(b,(x+2,y+2),r,clr('779d76'),-1)
 cv2.circle(b,(x,y),r,col,-1)
for el,mat,u,idx,area in sorted(ground,key=lambda x:x[0]):
 if mat in (16,17,18,19,28) and idx in (5,14,27,28,29,30,31,32,51,52,53,54):cv2.fillConvexPoly(b,u,clr(colors[mat]))
mask=np.zeros((H,W),np.uint8)
for z,m,u,idx,area in buildings:
 if area>=1.64:cv2.fillConvexPoly(mask,u,255)
shadow=cv2.warpAffine(mask,np.float32([[1,0,3*S],[0,1,4*S]]),(W,H))
b[shadow!=0]=np.uint8(.49*b[shadow!=0]+.51*np.array(clr('395d56')))
border=cv2.dilate(mask,np.ones((3,3),np.uint8))
b[border!=0]=clr('a56150');b[mask!=0]=clr('d79872')
for z,m,u,idx,area in sorted(buildings,key=lambda x:x[0]):
 if area<9.31:continue
 col='f6cf99' if idx in (6,23) else 'e8b289' if idx in (35,34,33) else 'db9573'
 if idx in (17,19,45):col='7f9d9c'
 if m in (6,10,8,9,52):col='b5745d'
 cv2.fillConvexPoly(b,u,clr(col))
 if area>95:cv2.polylines(b,[u],True,clr('af6d55' if idx not in (17,19,45) else '5a7e7f'),1,cv2.LINE_AA)
# Draw sports field markings last so the design remains legible at gameplay scale.
for el,mat,u,idx,area in ground:
 if idx in (1,2,15)and el>1.5 and area>4:cv2.fillConvexPoly(b,u,clr('b26950'))
# Overlay bridges, not the water below, and align marked parking bays with the live mesh.
for idx in [28,29,30,31,32,51,52,53,54]:
 f=np.load(root/layout['groups'][idx]['file'])
 for q0,m in zip(f['q'],f['m']):
  if int(m) not in (39,19,17):continue
  if np.ptp(q0[:,2])>.36:continue
  cv2.fillConvexPoly(b,mp(q0[:,:2]),clr('b57d51' if idx<51 else 'f9f2da'))
for x,y,_,a,j in json.loads((root/'survey.json').read_text(encoding='utf8'))['parked']:
 d=np.array([-np.sin(a),np.cos(a)])*1.28
 cv2.line(b,mp([x,y]-d),mp([x,y]+d),clr('97a5a1'),max(1,S),cv2.LINE_AA)
d=base/'game'/'data'
ok,png=cv2.imencode('.png',b,[cv2.IMWRITE_PNG_COMPRESSION,9])
if not ok:raise RuntimeError('Failed to encode the directory map')
(d/'map.png').write_bytes(png.tobytes())

