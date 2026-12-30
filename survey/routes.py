"""Pedestrian paths, campus road traffic, and runners. No data from real individuals."""
from geom import *
def actor(key,xyz,yaw=0.,s=1.,phase=0.,amt=1.,params=0.,pitch=0.,roll=0.,basis=None):
 if basis is None:
  c=cos(yaw);v=sin(yaw)
  basis=np.array([[c,-v,0],[v,c,0],[.0,.0,1.]])
  if pitch:
   c=cos(pitch);v=sin(pitch)
   basis=basis@np.array([[1,0,0],[0,c,-v],[0,v,c]])
  if roll:
   c=cos(roll);v=sin(roll)
   basis=basis@np.array([[c,0,v],[0,1,0],[-v,0,c]])
 a=np.empty((4,4),'f')
 a[:3,:3]=basis*s;a[:3,3]=xyz;a[3]=[phase,amt,params,0.]
 return key,a
import random
rnd=random.Random(88)
emplace=[]
fixed=[]
def lane(a,b,typ='walk',count=8,side=1.,spread=.24,z=.077,speed=1.,both=True,register=True):
 d=np.subtract(b,a);l=np.linalg.norm(d);n=d/l
 for s in [-1,1] if both else [1]:
  heading=-atan2(n[0]*s,n[1]*s)
  g=rnd.uniform(0.,.84)
  for j in range(count):
   dy=(side+rnd.uniform(-spread,spread))*s
   speed0=speed*rnd.uniform(.84,1.16)
   if typ=='walk':
    idx=rnd.randrange(10);v=speed0*1.31
   elif typ=='ride':
    idx=rnd.randrange(6);v=speed0*4.47
   else:
    idx=rnd.choice([0,0,0,1,2,3,4,4,5]);v=speed0*9.42
   orig=np.array([*a,z])+np.array([n[1],-n[0],0])*dy
   t0=((j+g+rnd.uniform(-.22,.22))/count*l)
   lim=rnd.uniform(.93,1.07)
   period=v/(1.13*lim if typ=='walk' else 4.84)
   emplace.append((typ+str(idx),orig,np.r_[n,0.],l,v*s,t0,heading,lim,rnd.random()*6.28,2*pi*period))

for a,b,n in [((-22,66),(23,66),6),((-21,91),(21,91),4),((-19,22),(-20,112),8),((21,21),(21,111),10),((-14,-14),(-14,22),4),((15,-12),(14,24),3),((570,396),(650,396),6),((586,401),(649,401),5)]:
 lane(a,b,count=n,side=1.12,spread=.66,z=.62 if a[0]>500 else .079)
for x in [-1,1]:
 lane((x*32.45,142),(x*32.45,366),count=22,side=.43,spread=.14,z=.12)
 lane((x*37.5,138),(x*37.5,364),'ride',7,side=1.65,z=.09)
 lane((x*56.,384),(x*56.,471),count=8,side=.58,z=.131)
 lane((x*168.,24),(x*168.,536),'ride',9,side=1.91)
 lane((x*168.,24),(x*168.,537),'auto',2,side=2.13,speed=.64)
 lane((x*49,381),(x*14.,381),count=3,side=.9,spread=.47,z=.135)
 lane((x*48,391),(x*26.,391),count=4,side=.72,spread=.226,z=.14)
 lane((x*10,-15),(x*9,30),'ride',1,side=.93)
for y in [134.,283.,546.]:
 lane((-153,y),(159,y),count=13,side=3.53,spread=.52,z=.097)
 lane((-156,y),(161,y),'ride',4,side=1.57)
for a,b,n in [((-351,636),(1153,637),15),((-364,-44),(-364,274),4),((183,-27),(183,606),8),((-843,-58),(-163,-58),7),((2,-47),(416,-14),5),((748,-49),(1151,342),7),((1173,387),(1174,627),3)]:
 lane(a,b,'auto',n,side=4.15,spread=.12,speed=1.33,z=.068)
 lane(a,b,'auto',max(2,int(n*.56)),side=8.1,spread=.13,speed=1.18,z=.067)
for a,b,n in [((207,59),(207,520),13),((213,158),(399,158),8),((215,282),(400,282),8),((299,289),(299,516),8),((256,552),(902,552),14),((617,463),(617,610),5),((-812,265),(-394,265),8),((-695,5),(-696,146),5),((-339,284),(-178,284),6),((-256,290),(-256,577),10),((454,80),(648,80),8),((548,181),(775,181),10),((793,268),(971,268),7),((793,345),(916,345),5),((468,46),(462,222),2),((792,206),(792,331),4)]:
 lane(a,b,'ride',max(n//3,1),side=1.42)
 lane(a,b,count=n,side=2.81,spread=.32,z=.09)
for x,y,a,n in [(22,-10,0,15),(18,395,3.14,20),(-47,395,.02,17),(-135,231,3.14,21),(315,162,.18,12),(-306,369,.0,18),(571,102,.0,9),(834,261,.12,13),(736,197,.02,9),(-474,104,0,12)]:
 for j in range(n):
  if rnd.random()<.074:continue
  fixed.append(actor('cycle'+str(rnd.randrange(4)),(x+j*.78,y+rnd.uniform(-.175,.17),.091),yaw=a+rnd.uniform(-.2,.2),s=rnd.uniform(.94,1.023)))
for x,y,z,a,car in json.loads((MD/'survey.json').read_text(encoding='utf8'))['parked']:
 fixed.append(actor('auto'+str(car),(x,y,z),yaw=a,s=rnd.uniform(.88,.99)))
