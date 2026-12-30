from geom import *
from grounds import *
from letters import text3
from academy import roofdeck
def modern(x,y,z,w,d,h,floors,shade,accent,blinds):
 with tr(x,y,z):
  base(0,0,0,w-.9,d-.9,h,gl)
  base(0,0,0,w-1.65,d-1.65,h,shade)
  for j in range(floors+1):
   t=j*h/floors
   u=h/floors
   box(0,0,t,w+.25,d+.25,.94,shade)
   if j>0:box(0,0,t-.53,w+.15,d+.14,.088,white)
  for s in [-1,1]:
   for i in np.linspace(-w/2+.68,w/2-.68,max(4,int(w/3.7)+1)):
    box(i,s*(d*.5-.18),h*.5,.68,.71,h,shade)
    if blinds and i<w/2-1.6:box(i+.89,s*(d*.5-.15),h*.55,.27,.81,h-.67,accent)
   for i in np.linspace(-d/2+.76,d/2-.76,max(4,int(d/3.8)+1)):box(s*(w*.5-.18),i,h*.5,.79,.71,h,shade)
   if blinds:
    for t in np.arange(h/floors+1,h-.6,.62):box(0,s*(d*.5+.26),t,w,.46,.29,accent)
    for t in np.arange(-w*.47,w*.49,5.23):box(t,s*(d*.5+.31),h*.5+h/floors*.5,.15,.26,h-h/floors,metal)
   box(s*w/2,0,h*.5,.81,d+.47,h,shade)
  roofdeck(0,0,h,w+.37,d+.37,0)
def art():
 with group('美术与设计学院 · 展览馆','07 艺术楼',.52),tr(309,193):
  block(0,14,163,94)
  rect(0,0,.062,163,112,stone)
  for x in range(-79,83,9):rect(x,-36,.074,1.75,36,walk)
  for s in [-1,1]:
   for i in range(3):
    with tr(s*50,(i-1)*34+7,0,ang=(-s*.31 if i==2 else 0)):
     modern(0,0,0,53.34,17.79,17.2+(i%2)*3.72,4,cream,oak,i<2)
   base(39*s,7,.84,14,76,15.41,sand);box(39*s,7,16.3,15,77,.46,cream)
   for y in [-11,19]:
    box(18.5*s,y,8.06,21.51,6.52,9.06,glass)
    for z in [4.15,8.31,12.59]:box(s*18.53,y,z,22.49,7.16,.68,cream)
   for y in np.arange(-39,55,8.76):
    tree(s*76.9,y,6.77,1)
   for i in range(26):base(s*21,-47+i*.426,.065,4.16,.449,.15+i*.164,plaz)
   beam((s*23,-48,.81),(s*23,-36,5.22),.37,white,.81)
   for y in np.arange(-48,47,14.11):lamp(s*80,y,s*pi/2,5.36)
  cyl(0,5,0,17.51,17.46,glass,96)
  cyl(0,5,8.53,18.52,10.7,oak,124)
  for z in [4.36,8.51,19.21]:ring(0,5,z,17.06,18.65,.37,sand,124)
  for a in np.linspace(0,pi*2,176,endpoint=False):
   with tr(0,5,0,a):
    box(0,-18.51,13.81,.103,.118,10.68,copper)
    box(0,-17.46,5,.128,.11,7.,slate)
    base(0,-18.71,9.54,.118,.12,(1.68+.98*sin(4*a)+.38*cos(17*a))*(1.55+.34*sin(6*a)),tan)
  cyl(0,5,19.42,16.82,.28,cream,94);cyl(0,5,19.72,15.73,.15,roof,94)
  for j in np.arange(-18,19,5.68):cyl(j,-32.58,0,.41,4.51,white,12)
  box(0,-23,4.62,46.24,26.4,.67,stone);box(0,-36.29,5.42,46.22,.22,1.19,glass)
  text3('美术与设计学院',0,-36.52,5.32,1.04,signwhite,.07,'simhei.ttf',False,1.34,13.82)
def concert():
 with group('音乐与舞蹈学院 · 弧幕','07 艺术楼',.49),tr(309,87,0,pi):
  rect(0,0,.051,169,92,stone)
  block(0,0,164,82)
  x=np.linspace(-34,34,72);a=np.linspace(-.87,.87,len(x));ys=-13.91-15.9*(x/34.)**2
  def curve(z,f=0):return np.column_stack([x,ys+f,np.full(len(x),z)])
  strip(curve(5),curve(15.3),glass)
  for lo,hi in [(4.72,5.41),(14.66,16.61)]:
   strip(curve(lo,-.36),curve(hi,-.36),cream)
   strip(curve(hi,-.36),curve(hi,12.31),cream)
   strip(curve(lo,-.36),curve(lo,11.98),sand)
  strip(curve(4.88,12.29),curve(16.55,12.29),cream)
  for u,y in zip(x,ys):
   box(u,y-.53,9.96,.125,.32,9.57,metal)
   box(u,y-.63,9.94,.121,.37,3.3+1.8*sin(u*.31),white)
  for u,y in zip(x[::10],ys[::10]):
   base(u,y+2.37,.09,.92,.92,4.91,cream)
   light(u,y+1.61,4.34,.61)
  for s in [-1,1]:
   with tr(54*s,-21,0,ang=.26*s):
    base(0,0,.087,54,18,16.38,cream)
    for j in range(2):
     z=5.36+j*5.16
     base(0,-9.21,z,52,.74,4.58,gl)
     for col in np.arange(-26.1,26.4,2.18):box(col,-9.62,z+2.33,1.31,.88,4.91,sand)
    box(0,-9.02,2.35,51.96,.61,4.45,glass)
    for z in np.arange(.48,4.75,.6):box(0,-9.44,z,31,.33,.3,oak)
    box(0,-9.22,5.14,54,1.71,.51,cream);box(0,-9.22,15.91,54,1.71,1.82,cream)
    roofdeck(0,0,16.38,54,18)
    for k in range(-22,27,7):
     tree(k,-13.16,random.uniform(4.3,6.15),1)
   with tr(41*s,13,0,ang=.67*s):
    modern(0,0,.05,54.2,26.8,14.4,3,cream,wood,1)
    if s==1:
     cyl(23,0,.063,13.23,14.3,red,64);cyl(23,0,14.36,13.37,.43,roof,64)
  polygon(oval(0,-26.41,25.11,19.68),.084,plaz)
  polygon(oval(0,-26.41,24.36,18.96),.107,stone)
  polygon(oval(0,-31,6.3,2.91),.51,juniper,.51)
  for i in range(46):tree(random.uniform(-4.86,4.86),random.uniform(-32.6,-30.6),.62,5,.48)
  # central sculpture
  box(0,-34.57,.26,9,.87,.38,label)
  text3('NNNU',1.13,-34.77,1.18,1.57,signwhite,.34,'arialbd.ttf',width=5.72)
  text3('I',-3.97,-34.77,1.18,1.57,signwhite,.34,'arialbd.ttf',width=.39)
  a=np.arange(80)*pi/40
  wall(np.stack([-2.78+.052*16*np.sin(a)**3,1.22+.052*(13*np.cos(a)-5*np.cos(2*a)-2*np.cos(3*a)-np.cos(4*a))],1),-34.77,.39,label)
def admin():
 with group('行政办公楼 · 石韵园','03 教学组团',.31),tr(-108,65):
  block(0,0,89,56)
  rect(0,0,.071,100,61,stone)
  for j in [-1,1]:
   with tr(0,20*j): 
    from academy import academic_bar
    academic_bar(71,12,15,3,False,1)
   box(j*33,0,4.35,6.35,31,8.7,red)
   box(j*33,0,8.71,7.3,32,.45,cream)
  for i in [-1,1]:
   for x in np.arange(-38,38,6.76):tree(x,i*29.45,5.93,1)
   for x in [-7,0,7]:cyl(x,i*27,.12,.127,15,slate,8)
  with tr(0,-28,0):
   for x in [-9,-4,4,9]:base(x,-1,.05,.98,1.42,8.74,cream)
   box(0,-1,9.9,20.61,4.57,2.03,cream);box(0,-1,11,21.71,4.74,.26,white)
   text3('石韵园',0,-3.36,9.95,1.14,copper,.083,'simkai.ttf',width=6.15)
def gallery():
 admin();art();concert()

