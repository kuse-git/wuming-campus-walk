from geom import *
from academy import LIB
from letters import text3
def lamp(x,y,a=0,h=6.05,twin=False):
 with tr(x,y,0,a):
  cyl(0,0,.04,.173,.59,slate,7);cone(0,0,.57,.099,.051,h-.57,metal,7)
  for s in ([1,-1] if twin else [1]):
   rod((0,0,h*.87),(0,1.2*s,h),.056,metal,6)
   box(0,1.22*s,h,.35,.67,.13,black);box(0,1.25*s,h-.075,.265,.53,.046,led)
   light(0,1.24*s,h-.13,.51,0)
def avenue(p,w,main=False,both=True,plant=1,z=.033,street=False):
 path(p,w+3.8,z-.008,walk if not main else plaz);path(p,w+.53,z-.004,cream);path(p,w,z,road)
 if main:
  for dx in [-.19,.19]:
   for a,b in zip(p,p[1:]):
    dx1,dy1=unit(np.subtract(b,a)); l=np.array([-dy1,dx1])*dx
    line(a+l,b+l,.12,z+.007,yellow)
 for a,b in zip(p,p[1:]):
  d=np.subtract(b,a);le=np.linalg.norm(d)
  if le<1.5:continue
  t=d/le;v=np.array([-t[1],t[0]]);ang=atan2(t[1],t[0])
  for j in [-1,1]:
   off=v*j*(w*.5-.32);line(a+off,b+off,.108,z+.003,cream)
   if main or street:
    for f in np.arange(3,le-4.2,6.6):
     k=a+t*f+v*j*w*.255;line(k,k+3.45*t,.126,z+.022,white)
   if plant:
    if not both and j==-1:continue
    for i,f in enumerate(np.arange(6,le-4,8.5 if main else 7.35)):
     k=a+t*f+v*j*(w*.5+2.65)
     if plant>1 or i%2==0:
      if not (abs(k[0])<41 and -69<k[1]<110):tree(*k,random.uniform(5.5,9.3) if main else random.uniform(4.41,7.13),random.choice([0,0,1,2]))
     if i%4==1:
      k=a+t*(f+2)+v*j*(w*.5+.63)
      if not (abs(k[0])<41 and -69<k[1]<110):lamp(*k,ang+(pi if j==1 else 0),7.6 if main else 5.36)
  if not main and w>=7:
   for f in np.arange(2,le-2.8,5.4):line(a+t*f,a+t*(f+2.4),.108,z+.004,yellow)
def crossing(x,y,w,ang=0,z=.076):
 with tr(x,y,z,ang):
  for i in np.arange(-w*.5+.21,w*.5,.78):rect(i,0,0,.42,3.7,stripe)
def shrubby(x,y,w,d,h=1,m=juniper,num=1):
 box(x,y,h*.5+.07,w,d,h,m)
 for k in range(int(0.94*max(w,d)*num)):
  tree(x+random.uniform(-.44,.44)*w,y+random.uniform(-.44,.44)*d,random.uniform(h*.72,h*1.17),3 if m==juniper else 4,.22,1.18)
def ceremonial():
 with group('南师广场 · 仪典前庭','01 南师广场',.04):
  block(0,217,107,407)
  rect(0,205,.028,113,339,stone)
  rect(0,62,.04,86,98,stone)
  for i in range(17):
   y=16+5.51*i
   rect(0,y,.044,86,.36,plaz)
  for dx in np.arange(-36,37,6):rect(dx,61,.048,.31,96,plaz)
  for side in [-1,1]:
   rect(31*side,63,.065,2.45,95,plaz)
   for y in np.arange(22,104,10.15):
    rect(side*35.1,y,.075,2.6,2.6,plaz);rect(side*35.1,y,.08,2.2,2.2,soil)
    tree(side*35.1,y,random.uniform(7.2,10.5),2)
    tree(side*42.9,y+3.1,random.uniform(6.5,9.5),0)
    if int(y)%3==0:lamp(side*32,y,side*pi/2,6.85,True)
   for y in [24,66,97]:
    with tr(43*side,y):
     cyl(0,0,0,1.225,.37,plaz)
     cone(0,0,.24,.51,.26,11.56,red,12)
     for z in [.82,7.96,9.86,10.88,11.81]:
      cyl(0,0,z,.58 if z<8 else .4,.21,copper,12)
     for th in range(5):
      with tr(0,0,0,ang=th*2*pi/5):
       rod((0,0,9.8),(0,.88,11.4),.053,copper)
       ell(0,.85,11.5,.167,.167,.39,led)
     ell(0,0,12.38,.24,.24,.52,led)
     light(0,0,11.92,1.23)
   for i in range(6):
    y=19.6+15.5*i
    shrubby(side*46.5,y,2.3,12.55,.8)
   for x0 in range(51,127,10):
    for y0 in range(23,120,11):
     if (x0>72 and y0>40 and side<0) or (x0>106 and y0>84):continue
     if 59<x0<69:continue
     tree(side*(x0+random.uniform(-3,3)),y0+random.uniform(-3,3),random.uniform(4.8,9.9),random.choice([0,1,1,2]))
   rect(side*68,62,.025,3.44,112,walk)
   path([(side*31,13),(side*70,31),(side*106,41),(side*149,48)],4.7,.072,plaz)
   for j in [1,-1]:line([31*side,12+j*2.15],[70*side,30+j*2.15],.18,.082,cream)
   for yy in np.arange(132,340,8.78):
    for x0 in [37.25,53.37]:
     if abs(yy-240)<16:continue
     rect(x0*side,yy,.124,1.83,1.83,stone)
     rect(x0*side,yy,.13,1.61,1.61,soil)
     tree(x0*side,yy,random.uniform(4.56,6.78),random.choice([1,0,2]),.116)
     if (int((yy-132)/8.78+.5)%3==0 and x0<45):lamp(39.4*side,yy+1.21,-side*pi/2,5.62)
   for a,b in [(136,222),(258,318)]:
    for v in np.arange(a,b,15):shrubby(34.12*side,v,1.01,12.31,.55)
  for z in range(5):
   base(0,86,z*.155+.05,20-z*.94,6.7-.61*z,.156,stone)
  for i in [-1,0,1]:
   h=15.33 if i else 17.46
   cyl(i*4.7,86,.85,.192,.34,plaz,10);cone(i*4.7,86,1.06,.082,.047,h,metal,12)
   ell(i*4.7,86,h+1.06,.129,.129,.129,copper)
  shrubby(0,82.37,19.1,.82,.64);shrubby(0,81.63,15.43,.62,.49,spring)
  for x in np.arange(-7.6,7.68,.52):tree(x,81.6,.674,5,.08)
  # lawns and paths
  for y0,le in [(177,110),(289,84),(463,37)]:
   polygon(rounded(0,y0,65.3,le+1.33,6),.099,plaz,.085)
   polygon(rounded(0,y0,63.3,le,5.3),.15,grass,.057)
   for side in [-1,1]:
    for y in np.arange(y0-le*.5+3,y0+le*.5,9):
     base(30.96*side,y,.1,.165,.165,.53,metal);box(30.96*side,y,.63,.19,.19,.17,led);light(30.96*side,y,.73,.25)
  for y0 in [128.5,233.3,248.2,335.4]:
   for x in range(-36,36,4):rect(x,y0,.067,1.01,4.69,plaz)
  for s in [-1,1]:
   for x in [14,21,28,36.5,41,48,55,63]:
    rect(x*s,348.7,.102,.71,26.01,walk)
   for x in np.arange(41,136,7.6):tree(s*x,337,random.uniform(4.83,7.3),1)
  for x in np.arange(-50,53,7.3):
   if abs(x)>18:tree(x,439,random.uniform(5.3,7.41),2)
 with group('广场 · 道路','01 南师广场',.008):
  for j in [-1,1]:
   avenue([(45*j,124),(45*j,234),(45*j,333)],9,plant=0,z=.054)
   for yy in [130,224,256,328]:crossing(j*45,yy,8.3)
   avenue([(j*59,341),(j*59,444)],8.72,plant=0,z=.056)
   avenue([(j*58,439),(j*58,531)],8.1,plant=1)
  for y in [114,239.8,435,518]:
   avenue([(-176,y),(170,y)],10.6,plant=0,z=.065)
   for s in [-1,1]:crossing(34.46*s,y,9.9,pi/2)
   for xx in np.arange(-152,152,11.1):
    if abs(xx)>62 and abs(xx)<142:
     tree(xx,y-7.56,random.uniform(5.32,7.2),1)
  for s in [-1,1]:
   avenue([(s*158,13),(s*158,518)],9.61,plant=2,z=.068)
   for y in [119,235,441]:crossing(s*158,y,9)
def streets():
 with group('校道 · 林荫路网','05 校园环境',.006):
  for x,p in [(184,(-61,619)),(-373,(-45,312))]:
   avenue([(x,p[0]),(x,p[1])],21.3,True,plant=2)
   for a in np.arange(p[0]+25,p[1]-32,14.6):tree(x,a,6.31,1)
   rect(x,(p[1]+p[0])/2,.056,2.54,p[1]-p[0],juniper)
  avenue([(-1083,-26),(-790,-33),(-372,-47),(-150,-54),(173,-52),(460,-48),(640,-46),(724,-53),(830,-95),(1294,301),(1299,603),(1146,611),(200,632),(-366,639),(-372,312),(-927,307)],27.5,True,plant=2,z=.041)
  avenue([(-965,-18),(-491,-37),(-162,-24),(-73,-21)],9,False,plant=1,z=.047)
  avenue([(-1084,265),(-389,270),(-196,269),(-179,270)],11,plant=2)
  avenue([(-181,-20),(-181,575)],8.5,plant=2)
  avenue([(-353,256),(-353,-14)],8,plant=1)
  for y in [5,285,539]:avenue([(206,y),(415,y)],9.47,plant=2)
  avenue([(211,10),(211,540)],9,plant=2)
  avenue([(404,297),(415,417),(415,553)],9.4,plant=1)
  for y in [141]:avenue([(200,y),(423,y)],8.44,plant=1)
  avenue([(425,539),(649,536),(948,526),(1255,520)],11.2,plant=2)
  avenue([(655,437),(653,711)],9.87,plant=0)
  avenue([(840,546),(848,391),(889,285),(902,184),(995,78)],10.6,plant=1)
  avenue([(478,44),(470,213),(489,251),(583,262),(687,268),(834,243),(944,310)],8.3,plant=1)
  avenue([(648,269),(647,101),(680,70)],8.6,plant=1)
  avenue([(553,136),(641,133),(811,125),(860,211)],7.42,plant=1)
  avenue([(483,7),(672,-12),(801,-62),(1142,205),(1248,303),(1248,503)],9.44,plant=1)
  avenue([(-811,14),(-396,13)],8.93,plant=1)
def landscape():
 with group('武鸣 · 地平面','05 校园环境',0):
  rect(0,200,-.09,7900,6900,grass)
  rect(0,200,-.25,26000,26000,darkgreen)

