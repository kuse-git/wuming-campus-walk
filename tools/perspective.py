"""Fit an orthogonal camera to roof, road and wall vanishing lines. Output metres relative to south arch."""
import numpy as np,cv2
from pathlib import Path
vp=np.array([[-2516,-1105],[2706,-1105],[1025,2640]])
center=np.array([1025,468.48])
f=np.sqrt(-np.dot(vp[0]-center,vp[1]-center))
def n(x):return x/np.linalg.norm(x)
e=-n(np.r_[vp[0]-center,f])
h=n(np.r_[vp[1]-center,f])
z=n(np.cross(e,h))
if z[1]>0:z=-z
origin=np.array([586,474])
D=1804.
def inv(uv,alt=0):
 a=np.asarray(uv,dtype=float)
 v=np.concatenate([(a-center)/f,np.ones(a.shape[:-1]+(1,))],axis=-1)
 b=np.r_[(origin-center)/f,1.]
 p=v*((D*(b@z)+np.asarray(alt))/(v@z))[...,None]-b*D
 return np.stack([p@e,p@h],axis=-1)
if __name__=='__main__':
 controls={'西南角':(15,230),'西北角':(250,100),'西区场':(164,202),'西区公寓':(355,266),'西区东南':(291,370),'西区东北':(533,226),'西区北':(734,101),'南门':(586,474),'南师广场':(650,430),'图书馆':(847,284),'图书馆前':(836,300),'南主路西':(302,371),'主场南':(400,375),'主场北':(518,305),'主场':(456,344),'体育馆':(566,291),'一教':(650,368),'二教':(772,415),'教学区东北':(1079,236),'教学区东南':(709,567),'东北门':(1434,389),'三教':(1357,478),'琴房':(880,537),'美院':(973,487),'兰园田径':(1874,626),'东南角':(1217,865),'东门':(1540,776),'东北角':(2013,580),'东部尽头':(1935,755)}
 for tag,p in controls.items():print(tag,*(inv(p).round(1).tolist()))


def project(x,y,alt=0):
 p=D*np.r_[(origin-center)/f,1.]+np.array(x)[...,None]*e+np.array(y)[...,None]*h+np.asarray(alt)[...,None]*z
 return p[...,:2]*f/p[...,2:]+center
def samples(bounds,scale=2,alt=0,grid=50):
 im=cv2.imdecode(np.fromfile(Path.home()/'Downloads/Image_1695803600983.jpg','u1'),cv2.IMREAD_COLOR|cv2.IMREAD_IGNORE_ORIENTATION)
 x0,y0,x1,y1=bounds; y,x=np.mgrid[y1:y0:-1./scale,x0:x1:1./scale]; coords=np.float32(project(x,y,alt)*(im.shape[1]/2050.))
 top=cv2.remap(im,coords,None,cv2.INTER_LINEAR)
 for X in range(x0,x1,grid):
  for Y in range(y0,y1,grid):
   px=int((X-x0)*scale);py=int((y1-Y)*scale);col=(25,187,249)
   cv2.drawMarker(top,(px,py),(14,31,80),cv2.MARKER_CROSS,11,2,16)
   cv2.drawMarker(top,(px,py),col,cv2.MARKER_CROSS,9,1,16)
   if (X//grid)%2==0 and (Y//grid)%2==0:
    for c,t in [((14,19,28),3),(col,1)]:cv2.putText(top,f'{X},{Y}',(px+4,py+10),0,.34,c,t,16)
 return top
if __name__=='__main__':
 pts=samples((-400,-100,200,400),3)
 cv2.imwrite('tests/field-survey.jpg',pts)

