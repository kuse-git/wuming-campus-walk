from geom import *
from letters import text3
def pilaster(x,y,h,w,d,c=red,hero=True):
 base(x,y,.016,w,d,h-.8,cream)
 for s in (-1,1):
  for i in (-1,1):
   base(x+i*w*.319,y+s*(d*.5+.01),.75,w*.248,.12,h-2.78,c)
  base(x+s*w*.5,y,.78,.08,d*.5,h-2.8,c)
 for i,j,k in [(0,.3,1.12),(.28,.54,1.055),(.8,.12,1.09),(h-2.14,.21,1.08),(h-1.9,.15,1.13),(h-.34,.32,1.04),(h-.065,.1,1.09)]:
  base(x,y,i,w*k,d*k,j,white if j<.31 else cream)
 if hero:
  for j in (-1,1):
   base(x,y+j*(d*.5+.07),h-1.74,w*.26,.046,1.28,off)
   for z in [1.0,1.15,h-2.48,h-2.34]:box(x,y+j*(d*.5+.08),z,w*.48,.016,.032,sand)
   for s in [-1,1]:base(x+w*s*.20,y+j*(d*.5+.08),h-1.70,.12,.17,1.22,white)
   box(x,y+j*d*.56,h-2.13,.72,.21,.045,led)
  base(x,y,h-1.73,w*.98,d*.98,1.46,cream)
  for s in [-1,1]:base(x+s*w*.5,y,h-1.68,.05,d*.28,1.21,off)
def wuming_gate():
 with group('南门 · 双弧与校徽','01 南师广场',.15):
  for side in [-1,1]:
   for xx in [24.25,30.4]:
    pilaster(side*xx,0,13.18,3.28,4.05,red)
   for xx in [36.6,42.85]:pilaster(side*xx,0,10.76,1.85,2.32)
   for j in range(2):
    dx=[31.98,37.46][j];end=[35.72,41.93][j];w=end-dx;x=side*(dx+end)*.5
    arch(x,.15,5.46,w,2.36,1.35,1.18,cream)
    for f in [-1,1]:
     arcband(x,.15+f*.61,5.46,w,2.36,.15,.19,white)
     for q in np.arange(dx+.25,end,.39):base(side*q,.15+f*.48,7.94,.19,.36,1.18,brick)
    box(x,.16,9.17,w+.24,1.68,.22,white)
   box(side*27.32,.15,11.18,5,1.91,.3,cream)
   for k in np.arange(18.65,30.21,.69):
    h=9.4-(k-18)*.33 if side==1 else 11.48
    base(side*k,.33,.25,.26,.65,h-.26,white)
   for k in np.arange(26.05,28.95,.55):
    base(side*k,-.25,.53,.22,.52,10.55,sand)
   box(side*27,0,.29,16.66,1.1,.52,sand)
   box(side*18.67,.06,4.25,.58,1.08,8.6,cream)
   for xx in (24.3,30.3,36.6,42.85):
    light(side*xx,-2.46,.15,.72,1)
   # Unequal arch spans actually meet above and below the suspended university medallion
   u=np.linspace(0,1,56)
   x=side*(30.75-32.92*u)
   ht=15.55 if side==-1 else 11.69
   tt=1.49 if side==-1 else 1.32
   z=ht-(ht-2.95)*(1-u)**2
   bot=z-tt-(1-u)*1.02
   def offset(z,y):return np.column_stack([x,np.full(len(x),y),z])
   strip(offset(z,1.44),offset(z,-1.44),white,flip=side<0)
   strip(offset(bot,1.44),offset(bot,-1.44),cream,flip=side>0)
   for j in [-1,1]:
    strip(offset(bot,1.44*j),offset(z,1.44*j),white,flip=j*side<0)
    for a,sign in [(z,1),(bot,-1)]:
     strip(offset(a,1.63*j),offset(a+sign*.17,1.63*j),cream,flip=j*side*sign<0)
     strip(offset(a,1.63*j),offset(a,j*1.35),sand)
     strip(offset(a+sign*.17,1.63*j),offset(a+sign*.17,j*1.35),white)
     strip(offset(a-sign*.14,1.45*j),offset(a-sign*.19,1.45*j),led)
    for i in range(0,len(u),3):
     box(x[i],1.451*j,(z[i]+bot[i])*.5,.026,.02,z[i]-bot[i],sand)
   box(-side*2.17,0,(ht+ht-tt)/2,.21,3.22,tt+.29,white)
  rod((0,-1.37,12.9),(0,1.37,12.9),1.044,slate,72)
  for j in [-1,1]:
   with tr(0,0,0,ang=pi if j==1 else 0):
    with tr(0,-1.33,12.89,rot=Rx(pi/2)):
     cyl(0,0,0,1.09,.14,copper,72);cyl(0,0,.14,1.015,.05,white,72)
    text3('校徽',0,-1.536,12.89,1.93,slate,.028)
  text3('校牌',-24.25,-2.126,6.62,8.25,copper,.17,vertical=True,width=1.106)
 with group('南门 · 题名石','01 南师广场',0):
  with tr(0,-21.35,.13):
   pts=np.array([[-8.22,0],[-8.3,.31],[-7.98,1.38],[-7.44,1.88],[-6.1,2.01],[-2.8,1.93],[-1.6,2.13],[4.6,2.05],[6.97,1.96],[7.64,1.73],[8.28,.64],[8.38,0]])
   wall(pts,.07,1.48,cream)
   text3('校牌',0,-.725,1.081,1.36,label,.099,width=12.78)
   box(0,0,.026,17.19,2.11,.123,sand)
   for a in np.arange(-7,7.6,1.5):
    box(a,-1.36,.085,.4,.31,.14,metal);box(a,-1.36,.16,.33,.19,.035,led)
   for j,(m,sz) in enumerate(zip([plaz,grass,juniper,spring,juniper,flower],[1, .98,.89,.71,.58,.45])):
    p=oval(0,-.07,20.45*sz,6.29*sz,95);p[:,1]-=3.65*sz*(1-(p[:,0]/(20.45*sz))**2)
    polygon(p,.035+.081*j-.135,m,.22)
   for i in range(650):
    a=random.random()*2*pi;r=random.uniform(.45,.98);x=20.34*r*cos(a);y=6.28*r*sin(a)-3.65*r*sin(a)**2
    if abs(y)<1.3 and abs(x)<8.76:continue
    tree(x,y,random.uniform(.25,.72),5 if r<.55 else (4 if r<.82 else 3),.13,1.3)
 with group('南门 · 前场','01 南师广场',0):
  block(0,0,114,38)
  rect(0,-8,.012,148,65,road)
  for j in [-1,1]:
   shape=np.array([[18.1,19],[18.1,-3],[18.6,-5],[19.85,-6.7],[21.54,-7.7],[26,-8.65],[85,-8.65],[85,19]])*[j,1]
   polygon(shape,.16,stone,.16);path(shape.tolist()[:-1],.29,.169,cream)
   path([[j*19.6,25],[j*19.6,-1.8],[j*20.9,-5.1],[j*24,-7.05],[j*78,-7.05]],1.8,.166,walk)
   for x in np.arange(23,81,4):
    rect(j*x,1.05,.177,1.1,14.15,plaz)
   for x in np.arange(48,82,7):
    for y in [0,8,15]:
     box(j*x,y,.18,1.69,1.69,.15,plaz);rect(j*x,y,.26,1.47,1.47,soil)
     tree(j*x,y,random.uniform(5.1,8.55),1,.215)
   # security rails parked clear for the aerial approach
   for x in np.arange(15.85,18.8,.23):base(j*x,-.55,0,.084,.18,1.37,metal)
   for z in [.25,1.28]:box(j*17.35,-.55,z,3.24,.23,.1,metal)
   base(j*15.6,-.55,0,.36,.56,1.58,slate)
   for x in np.arange(21,58,12):light(j*x,-8.8,.9,.31)
  for yy in np.arange(-9,21,3.6):rect(0,yy,.023,.14,1.6,yellow)
def north_gate():
 with group('东北门 · 三联拱','04 溪畔',.42),tr(653,509,0,ang=pi):
  block(0,0,49,12)
  for s in [-1,1]:
   pilaster(s*10.9,0,17,3.4,6)
   pilaster(s*19,0,11.8,2.6,2.9)
   arch(s*15.1,0,4.4,6,3.1,2.1,2.4,red);arcband(s*15.1,-1.23,4.4,6,3.1,.22,.42,cream)
  arch(0,0,5.2,18.6,8.9,2.6,5.6,red,32)
  for a in [-1,1]:
   arcband(0,a*2.83,5.2,18.6,8.9,.26,.45,cream,32)
   with tr(0,0,0,ang=pi if a==1 else 0):
    box(0,-3.13,15.64,20.75,.51,2.6,cream)
    text3('校牌',0,-3.44,15.6,1.33,label,.11,width=13.5)
  box(0,0,17.04,25,7.05,.58,cream)
  wall([[-12.4,17.3],[0,21.4],[12.4,17.3]],0,6.8,cream)
  for i in [-1,1]:
   beam((i*12.7,-3.44,17.21),(0,-3.44,21.52),.36,white)
   beam((i*12.95,0,17.52),(0,0,21.7),.35,slate,7.15)
  text3('校徽',0,-3.45,18.92,2.06,label,.06)

