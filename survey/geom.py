"""Common geometry for the Wuming Campus digital set. Metres, Z up, Y faces the library."""
from pathlib import Path
from math import sin,cos,sqrt,pi,radians,hypot,atan2,ceil
from contextlib import contextmanager
import numpy as np, json, random,sys,os
from functools import lru_cache
import mapbox_earcut as earcut
ROOT=Path(__file__).resolve().parent
AS=ROOT/'assets'
SOURCES=ROOT.parent/'scene-source'
if not SOURCES.is_dir():SOURCES=ROOT.parent.parent/'work'
MD=ROOT.parent/'build'/'survey'
MD.mkdir(parents=True,exist_ok=True)
random.seed(1953)
rng=np.random.default_rng(1953)
# Base pigment in sRGB, shading family, texture, texture repeat/metre
specs={}
def mat(n,c,k=0,t='',s=1):
 specs[n]=(c,k,t,s); return len(specs)-1
cream=mat('象牙石','eadac4',0,'plastered_wall_04',.24)
white=mat('白玉','f6f2e9',0,'painted_plaster_wall',.28)
sand=mat('浅砂岩','c5a989',0,'plastered_wall_04',.46)
red=mat('朱红面砖','a04435',0,'brick_wall_08',.53)
brick=mat('红陶','883a31',0,'brick_wall_08',.51)
darkred=mat('赤褐砖','672f2b',0,'brick_wall_08',.52)
slate=mat('青灰瓦','34485a',0,'clean_asphalt',.34)
metal=mat('金属','506778',1)
gl=mat('玻璃','21516a',2)
glass=mat('落地玻璃','335a70',3)
black=mat('墨钢','1c2e37',1)
copper=mat('鎏金','cb9049',4)
label=mat('校名红','a91e21',5)
off=mat('檐下','282b30')
lit=mat('暖光','ffe1a4',6)
led=mat('灯带','fff0bd',7)
stone=mat('米黄铺石','d8c9b4',0,'rectangular_paving',.19)
plaz=mat('花岗岩','a69e92',0,'rectangular_paving',.24)
walk=mat('步道','bb7d61',0,'square_brick_paving',.31)
road=mat('柏油','555960',8,'clean_asphalt',.20)
stripe=mat('白线','fbf5e7')
yellow=mat('黄线','eab558')
grass=mat('草坪','647c36',9,'leafy_grass',.115)
darkgreen=mat('山野','365641',9,'grass_ground',.05)
juniper=mat('绿篱','426333',10,'leafy_grass',.58)
spring=mat('嫩叶','809a42',10,'leafy_grass',.58)
bark=mat('树干','584333',0,'brown_planks_03',.23)
flower=mat('朱槿','e54037')
water=mat('兰桂溪','3b8687',11)
canopy=mat('白帆','fffbeb',12)
track=mat('跑道','bd523c',0,'clean_asphalt',.47)
turf1=mat('草皮 A','287143',0,'leafy_grass',.16)
turf2=mat('草皮 B','4d8e3d',0,'leafy_grass',.16)
court=mat('蓝球场','29899a',0,'clean_asphalt',.31)
court2=mat('绿球场','318569',0,'clean_asphalt',.31)
ch1=mat('看台琥珀','efa52c')
ch2=mat('看台湖蓝','328dd0')
ch3=mat('看台翠绿','20866b')
ch4=mat('看台朱红','c93936')
wood=mat('橡木','af7950',0,'brown_planks_03',.4)
oak=mat('木饰面','7f482b',0,'brown_planks_03',.25)
paper=mat('纸页','f6e6ca',0,'painted_plaster_wall',.5)
gold=mat('金箔','f9bb50',13)
signwhite=mat('暖白字','fff4da',5)
screen=mat('屏幕','122c35',1)
roof=mat('天台','acb3ad',0,'concrete_wall_004',.14)
top=mat('岩灰','727b79',0,'concrete_wall_004',.22)
tan=mat('淡金','d1b078',0,'plastered_wall_04',.32)
silk=mat('绛红','981928',12)
mirr=mat('水磨石','c6b9ac',14,'rectangular_paving',.32)
lightblue=mat('冷光','b8e6ff',7)
warmred=mat('尾灯','ff3218',7)
sblue=mat('蓝玻璃','246484',2)
hill=mat('远山','405841',15,'grass_ground',.008)
cloudwhite=mat('瓷白','f3f0de',16)
midnight=mat('靛蓝','113142',0,'painted_plaster_wall',.48)
soil=mat('土壤','6b4d30',0,'grass_ground',.16)
farm_a=mat('蔗田','475e2d',9,'grass_ground',.038)
farm_b=mat('丘陵','597138',9,'leafy_grass',.031)
farm_c=mat('陶土','8b7942',9,'grass_ground',.032)
citywall=mat('城墙','968a7d',0,'painted_plaster_wall',.19)
citywin=mat('天空线','4b6573',18,'clean_asphalt',.061)
farhill=mat('松林','243e30',15,'leafy_grass',.041)
bike=mat('青单车','47bfca',1)
cardark=mat('云黑','152633',1)
carred=mat('赭红','933626',1)
carblue=mat('瓦蓝','395869',1)
charcoal=mat('炭黑','0c1118')
warmglass=mat('内窗','699597',19)
parch=mat('象牙纸','f5e7bf',20,'painted_plaster_wall',.064)
lcd=mat('显示墙','18394c',17)
# local context
groups=[]; trees=[]; points=[]; lights=[];footprints=[]; roads=[];no_trees=[];pageobjs=[]
basis=np.eye(3); origin=np.zeros(3)
def world(p):return np.asarray(p)@basis.T+origin
@contextmanager
def tr(x=0,y=0,z=0,ang=0,rot=None,scale=1):
 global basis,origin
 old=basis,origin
 if rot is None:
  co=cos(ang);si=sin(ang);rot=np.array([[co,-si,0],[si,co,0],[0,0,1.]])
 origin=world((x,y,z));basis=basis@rot*scale
 try:yield
 finally:basis,origin=old
def unit(x):
 x=np.asarray(x);return x/(np.linalg.norm(x,axis=-1,keepdims=True)+1.e-16)
def Ry(a):return np.array([[cos(a),0,sin(a)],[0,1,0],[-sin(a),0,cos(a)]])
def Rx(a):return np.array([[1,0,0],[0,cos(a),-sin(a)],[0,sin(a),cos(a)]])
CC=np.array([[-1,-1,-1],[1,-1,-1],[1,1,-1],[-1,1,-1],[-1,-1,1],[1,-1,1],[1,1,1],[-1,1,1]],np.float32)*.5
CF=np.array([[0,3,2,1],[4,5,6,7],[0,1,5,4],[1,2,6,5],[2,3,7,6],[3,0,4,7]])
CS=CC[CF]
class Assembly:
 def __init__(self,name,layer='校园',build=0,typ='regular'):
  self.name=name;self.layer=layer;self.build=build;self.typ=typ;self.bs=[];self.qs=[];self.ms=[]
 def finish(self):
  if self.bs:
   a=np.array(self.bs,dtype=np.float32)
   q=a[:,None,None,:3]+(CS[None,:,:,:]*a[:,None,None,3:6])@a[:,None,6:15].reshape(-1,1,3,3)
   self.qs.append(q.reshape(-1,4,3));self.ms.append(np.repeat(a[:,15],6))
  if not self.qs:return
  q=np.concatenate(self.qs).astype(np.float32);m=np.concatenate(self.ms).astype(np.float32)
  mn=q.min((0,1));mx=q.max((0,1))
  n=len(groups);fn='%04d.npz'%n
  assert np.isfinite(q).all(),self.name
  np.savez(MD/fn,q=q,m=m)
  groups.append(dict(name=self.name,layer=self.layer,build=self.build,typ=self.typ,file=fn,bounds=[mn.tolist(),mx.tolist()],count=len(q)))
  self.qs=[];self.bs=[];self.ms=[]
active=None
@contextmanager
def group(name,layer='校园',build=0,typ='regular'):
 global active
 before=active;active=Assembly(name,layer,build,typ)
 try:yield
 finally:active.finish();active=before
def box(x,y,z,w,d,h,m):
 if w<=0 or d<=0 or h<=0:return
 active.bs.append((*world((x,y,z)),w,d,h,*basis.T.ravel(),m))
def base(x,y,z,w,d,h,m):box(x,y,z+.5*h,w,d,h,m)
def cubes(c,d,m):
 c=np.asarray(c);d=np.broadcast_to(d,c.shape)
 qs=(c[:,None,None,:]+CS[None,:,:,:]*d[:,None,None,:]).reshape(-1,4,3)
 faces(qs,np.repeat(m,6) if np.ndim(m) else m)
def faces(q,m):
 a=np.asarray(q).reshape(-1,4,3)
 if len(a)==0:return
 active.qs.append(world(a));active.ms.append(np.full(len(a),m) if np.ndim(m)==0 else np.asarray(m).flatten())
def quad(a,b,c,d,m):faces([[a,b,c,d]],m)
def tri(a,b,c,m):quad(a,b,c,c,m)
def rect(x,y,z,w,d,m):
 a=w*.5;b=d*.5;quad((x-a,y-b,z),(x+a,y-b,z),(x+a,y+b,z),(x-a,y+b,z),m)
def strip(a,b,m,closed=False,flip=False):
 a=np.asarray(a);b=np.asarray(b)
 if closed:
  a=np.concatenate([a,a[:1]]);b=np.concatenate([b,b[:1]])
 if flip:a,b=b,a
 faces(np.stack((a[:-1],a[1:],b[1:],b[:-1]),1),m)
def ramp(x0,y0,z0,x1,y1,z1,w,m):
 d=hypot(x0-x1,y0-y1);v=np.array((y0-y1,x1-x0,0))*(w*.5/max(.001,d))
 a=np.array([x0,y0,z0]);b=np.array([x1,y1,z1]);quad(a-v,b-v,b+v,a+v,m)
def line(a,b,w,z,m):ramp(*a,z,*b,z,w,m)
def path(p,w,z,m,closed=False):
 a=np.asarray(p,dtype=float);d=unit(np.roll(a,-1,0)-a)
 if not closed:d[-1]=d[-2]
 l=np.stack([-d[:,1],d[:,0]],1);h=np.roll(l,1,0)
 if not closed:h[0]=l[0]
 v=unit(h+l);v*=w*.5/np.maximum(.46,(v*l).sum(-1,keepdims=True))
 add=lambda a:np.column_stack([a,np.full(len(a),z)])
 strip(add(a-v),add(a+v),m,closed)
def beam(a,b,w,m,d=None):
 a=np.array(a);b=np.array(b);ax=b-a;ln=np.linalg.norm(ax)
 if ln<1.e-7:return
 t=ax/ln;u=unit(np.cross([0,0,1] if abs(t[2])<.97 else [0,1,0],t));v=np.cross(t,u)
 with tr(*((a+b)*.5),rot=np.array([u,v,t]).T):box(0,0,0,w,d or w,ln,m)
@lru_cache(None)
def circle(n): 
 a=np.arange(n)*2*pi/n;return np.column_stack([np.cos(a),np.sin(a)])
def oval(x,y,rx,ry,n=64):return circle(n)*[rx,ry]+[x,y]
def rounded(x,y,w,d,r,n=8):
 r=min(r,w/2,d/2);pts=[]
 for i,(i1,i2) in enumerate(((1,1),(-1,1),(-1,-1),(1,-1))):
  a=np.linspace(i*pi/2,(i+1)*pi/2,n+1)
  pts.extend(np.stack([x+i1*(w/2-r)+r*np.cos(a),y+i2*(d/2-r)+r*np.sin(a)],-1))
 return fixpoly(np.array(pts))
def fixpoly(p):
 p=np.asarray(p);return p[np.sum((p-np.roll(p,1,0))**2,1)>1.e-12]
def triangulate(p,holes=()):
 rings=[fixpoly(t).astype(np.float64) for t in (p,*holes)]
 v=np.vstack(rings);end=np.cumsum([len(t) for t in rings]).astype(np.uint32)
 ind=earcut.triangulate_float64(v,end).reshape(-1,3)
 return v,ind
def polygon(p,z,m,h=0,holes=()):
 v,ind=triangulate(p,holes)
 def at(p,t):return np.column_stack((p,np.full(len(p),t)))
 topq=at(v,z)[ind[:,[0,1,2,2]]];faces(topq,m)
 if h:
  faces(topq[:,[2,1,0,0]]-[0,0,h],m)
  for k,u in enumerate((p,*holes)):
   u=fixpoly(u)
   if (np.sum(u[:,0]*np.roll(u[:,1],-1)-u[:,1]*np.roll(u[:,0],-1))<0) != bool(k):u=u[::-1]
   strip(at(u,z-h),at(u,z),m,True)
def wall(p,y,d,m,holes=()):
 with tr(0,y+d/2,0,rot=Rx(pi/2)):polygon(p,d,m,d,holes)
def cone(x,y,z,r,R,h,m,n=16,caps=True):
 v=circle(n);a=np.column_stack(([x,y]+v*r,np.full(n,z)));b=np.column_stack(([x,y]+v*R,np.full(n,z+h)))
 strip(a,b,m,True)
 if caps:
  for p,v,r in [(a,[x,y,z],r),(b[::-1],[x,y,z+h],R)]:
   if r>0: strip(p,np.broadcast_to(v,p.shape),m,True,True)
def cyl(x,y,z,r,h,m,n=16):cone(x,y,z,r,r,h,m,n)
def rod(a,b,r,m,n=8,r2=None):
 a=np.array(a);b=np.array(b);ax=b-a;ln=np.linalg.norm(ax)
 if ln<1.e-6:return
 t=ax/ln;u=unit(np.cross([0,0,1] if abs(t[2])<.97 else [0,1,0],t));v=np.cross(t,u)
 with tr(*a,rot=np.array([u,v,t]).T):cone(0,0,0,r,r2 if r2!=None else r,ln,m,n,False)
def ring(x,y,z,r,R,h,m,n=72):
 v=circle(n);a=np.column_stack(([x,y]+v*r,np.full(n,z)));b=np.column_stack(([x,y]+v*R,np.full(n,z)))
 c=a+[0,0,h];d=b+[0,0,h]
 strip(c,d,m,True,True)
 if h:strip(a,b,m,True);strip(c,a,m,True);strip(b,d,m,True)
def ell(x,y,z,rx,ry,rz,m,n=10,k=6):
 u=circle(n);theta=np.linspace(-pi/2,pi/2,k+1);v=np.zeros((k+1,n,3))
 v[:,:,:2]=np.cos(theta)[:,None,None]*u[None,:,:];v[:,:,2]=np.sin(theta)[:,None]
 v=v*[rx,ry,rz]+[x,y,z];s=np.roll(v,-1,1)
 faces(np.stack([v[:-1],s[:-1],s[1:],v[1:]],2),m)
def arch(x,y,z,w,rise,hd,d,m,n=16):
 t=np.linspace(pi,0,n+1)
 p=np.stack((x+np.cos(t)*w/2,z+rise*np.sin(t)),1)
 wall(np.concatenate([p,[[x+w/2,z+rise+hd],[x-w/2,z+rise+hd]]]),y,d,m)
def arcband(x,y,z,w,rise,d,b,m,n=18):
 t=np.linspace(pi,0,n+1)
 def curve(u):return np.stack((x+np.cos(t)*(w/2+u),z+(rise+u)*np.sin(t)),1)
 wall(np.vstack((curve(0),curve(b)[::-1])),y,d,m)
def tree(x,y,size=6,kind=0,z=0,squash=1):
 trees.append([*world((x,y,z)),size,kind,squash,random.random()*6.28,random.random()])
def light(x,y,z,r=1,style=0):lights.append([*world((x,y,z)),r,style])
def block(x,y,w,d):
 corners=world(np.array([[-.5,-.5,0],[.5,-.5,0],[.5,.5,0],[-.5,.5,0]])*[w,d,1]+[x,y,0])
 footprints.append(corners[:,:2].tolist())
def save():
 data=dict(groups=groups,trees=trees,lights=lights,mats=specs,footprints=footprints)
 (MD/'layout.json').write_text(json.dumps(data,ensure_ascii=False),encoding='utf8')
 print('Assemblies:',len(groups),'Quads:',sum(g['count'] for g in groups),'Plants:',len(trees),'Lights:',len(lights))

