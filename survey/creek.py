from geom import *
from academy import roofdeck,academic_bar
from gate import pilaster
from grounds import lamp,shrubby,avenue
from letters import text3
from scipy.interpolate import CubicSpline
import shapely.geometry as sg
TX,TY=612,419
def clockmain():
 with group('3号实验教学楼 · 临溪钟楼','04 溪畔',.8),tr(TX,TY):
  block(0,15,64,58)
  # 13 levels, projecting clock gable, glazed panels, double bands
  base(0,16.6,.02,50.38,32.1,62.18,brick)
  for s in [-1,1]:
   with tr(0,16.38,0,ang=0 if s<0 else pi):
    box(0,-16.91,33.32,41.11,1.41,53.29,sblue)
    for j in range(13):
     z=8.26+j*4.006
     box(0,-17.66,z+1.45,41.63,.51,1.42,cream)
     box(0,-17.89,z+.63,41.64,.26,.119,sand)
     box(0,-17.65,z-.24,42,.11,.107,slate)
    for x in np.linspace(-20.5,20.5,42):
     box(x,-17.69,33.31,.081,.213,51.87,metal)
    box(0,-18.06,33.49,.99,1.,52.78,cream)
    for d in [-1,1]:
     for x in [6.2,10.42,14.31,18.33]:
      box(x*d,-17.94,33.31,1.04,1.29,51.85,red)
      box(x*d,-18.58,33.22,.47,.09,51.22,brick)
     x=22.06*d
     base(x,-16.81,.04,6.82,5.17,63.14,red)
     for a in [-1,1]:
      base(x+a*2.18,-19.443,0,1.89,.66,61.83,brick)
      base(x+a*1.0,-19.52,0,.76,.51,60.51,cream)
      base(x+a*.51,-19.61,7.2,.62,.54,52.73,glass)
      base(x+a*1.412,-19.94,8.9,.126,.153,50.62,led)
     for z in np.arange(10.1,60,4.006):box(x,-19.82,z,2.64,.21,1.81,cream)
     box(x,-16.64,61.62,7.05,7.17,5.22,cream)
     box(x,-20.24,61.66,2.71,.2,3.45,glass)
     arch(x,-20.29,62.17,2.82,1.06,.92,.33,cream)
     for z,w in [(58.94,7.7),(59.28,7.34),(63.76,7.55),(64.26,7.92)]:
      box(x,-16.79,z,w,w,.33,cream)
     for x1 in [x-2.28,x+2.28]:box(x1,-20.32,61.39,.51,.64,4.17,white)
    for z in [7.68,8.02,51.15,59.15]:
     box(0,-18.2,z,48,1.05,.34,cream)
    box(0,-17.74,59.43,42.91,2.45,.59,cream)
    # arched portal in a projecting colonnade
    box(0,-17.65,3.76,40,.73,7.43,glass)
    for x in np.arange(-19.26,20,1.62):box(x,-18.12,3.51,.12,.33,7,metal)
    for x in [-24,-21,-18,-15,15,18,21,24]:base(x,-18.92,.016,1.5,2.42,7.84,cream)
    for x in [-14,-6.52,0,6.52,14]:
     base(x,-21,0,1.34 if x else 1.02,3.21,8.6,cream)
     base(x,-21,.13,1.59,3.44,.68,sand)
    for x,w in [(-10.35,6.75),(0,12.39),(10.35,6.75)]:
     arch(x,-21,5.12,w,2.,.77,2.72,cream)
     arcband(x,-22.5,5.12,w,2.,.26,.221,sand)
    box(0,-20.26,8.21,29.1,6.03,.53,cream)
    box(0,-22.57,8.46,29.38,1.76,.13,white)
    text3('南宁师范大学',0,-22.93,7.68,.605,copper,.087,font='simkai.ttf',space=1.34,width=5.4)
    # pediment with clock and copper trim
    wall([[-14.49,59.22],[14.49,59.22],[14.49,64.37],[0,76.29],[-14.49,64.37]],-16.62,4.71,cream)
    wall([[-6.9,60],[6.9,60],[6.9,67.3],[0,73.34],[-6.9,67.3]],-19.04,.33,sblue)
    for x in np.arange(-6.72,6.99,1.74):
     h=13.29-.84*abs(x)
     base(x,-19.26,60,.145,.18,h,black)
    for z in [61.5,64.,66.5,69.]:
     box(0,-19.28,z,min(13.97,(73.5-z)*2.3),.15,.15,black)
    for a in [-1,1]:
     beam((0,-19.12,76.12),(a*14.64,-19.12,64.31),.68,cream,.64)
     beam((0,-19.33,74.71),(a*14.39,-19.33,63.01),.22,sand,.21)
     box(a*10.49,-19.05,61.92,5.05,.23,3.6,glass)
     arch(a*10.49,-19.07,62.21,5.13,1.64,1.87,.41,cream)
     arcband(a*10.49,-19.38,62.2,5.05,1.7,.26,.28,sand)
     for i in [-1.56,0,1.56]:box(a*10.49+i,-19.31,61.57,.112,.16,3,metal)
    with tr(0,-19.51,66.65,rot=Rx(pi/2)):
     cyl(0,0,0,2.62,.22,black,72);cyl(0,0,.23,2.44,.22,cream,72);ring(0,0,.489,2.31,2.46,.056,copper,72)
     for i in range(60):
      with tr(ang=i*pi/30):
       box(0,2.03 if i%5==0 else 2.13,.54,.138 if i%5==0 else .058,.52 if i%5==0 else .21,.095,black)
     for l,ang in [(1.27,1.11),(1.88,-1.05)]:
      with tr(ang=ang):box(0,l*.38,.66,.17,l*1.21,.13,black)
     cyl(0,0,.72,.17,.098,copper,16)
    light(0,-19.87,66.61,.55)
  roofdeck(0,16.74,62.29,45,28)
  wall([[-14.4,62.69],[0,76.25],[14.4,62.69]],16.26,35.98,cream)
  for j in [-1,1]:
   quad((0,-2.7,76.59),(0,35.65,76.59),(j*14.97,35.65,64.02),(j*14.97,-2.7,64.02),slate)
   for y in np.arange(-2.65,35,1.43):beam((0,y,76.67),(j*14.97,y,64.07),.122,metal)
  for x in [-25,25]:
   for z in [7.81,51.81,59.28]:box(x,16.6,z,1.56,34.12,.4,cream)
   for y in np.arange(4.2,30,6.25):
    box(x,y,32.77,1.05,1.87,52,cream)
    box(x*1.02,y,32.77,.38,1.22,51.7,glass)
    for z in np.arange(10,59,4):box(x*1.02,y,z,.45,1.38,1.64,cream)
  for j in range(12):base(0,-11.31+j*.38,0,45-j*.48,.4,.14+j*.157,stone)
  # connecting arcades
  for j in [-1,1]:
   for u in [30.64,41.24]:
    arch(u*j,3,5.69,10.58,4.27,2.61,5.7,cream)
    arcband(u*j,-.02,5.69,10.58,4.27,.46,.349,white)
    for x in np.arange(-4.5,5,.66):box(u*j+x,.07,11.41,.22,.44,1.79,red)
   base(35.93*j,3,.06,.79,5.63,12.31,cream)
   box(35.68*j,3,12.51,23.1,6.25,.38,white)
   box(35.68*j,3,12.31,23,6.48,.165,led)
  for i in [-1,1]:
   for j in range(4):
    for x in [12,24,30]:light(i*x,-5.27+j*2,2.23,.41)
 for s in [-1,1]:
  with group('临溪教学楼群 · '+('西' if s<0 else '东'),'04 溪畔',.69),tr(TX+s*81,TY+12):
   for y in [0,48.,91.]:
    with tr(0,y):academic_bar(67,15.6,15,7 if y==0 else 6,y==0,1)
    block(0,y,72,21)
    for i in np.arange(-32,33,6.58):
     tree(i,y-11.61,random.uniform(4.21,6.54),random.choice([1,0]))
   for j in [-1,1]:
    with tr(j*30,47):
     base(0,0,.08,5,91,13.56,cream)
     box(0,0,13.68,5.82,91,.47,slate)
     for k in [0,48,91]:pilaster(.27,k-53.88,28.85,5.62,6.29,brick,False)
   avenue([(-37,22),(37,22)],7.68,plant=0)
   for i in np.arange(-29,31,8.6):
    tree(i,15,5.4);tree(i,64,6.1)
   rect(0,42,.033,79,130,stone)
 with group('钟楼广场 · 临水平台','04 溪畔',.22),tr(TX,TY):
  place=rounded(0,-17.41,110,41,13)
  place[:,1]-=7.65*(1-(place[:,0]/54)**2)*np.clip(-place[:,1]/35,0,1)
  polygon(place,.56,stone,.771);path(place,.54,.579,walk,True)
  for y in np.arange(-33,-8,4.39):rect(0,y,.57,99,.27,plaz)
  for x in np.arange(-47,48,4.3):rect(x,-21.7,.581,.245,30.3,plaz)
  for x in range(-53,54,4):
   y=-37.2-7.73*(1-(x/54.)**2)+max(0,abs(x)-43.)**1.7*.119
   cyl(x,y,.54,.106,.82,black,6);cyl(x,y,1.35,.13,.126,led,6)
   if x%8==3:light(x,y,1.4,.28)
   if x<52:
    xx=x+4;yy=-37.2-7.73*(1-(xx/54.)**2)+max(0,abs(xx)-43.)**1.7*.119
    for z in [1.32,.86]:rod((x,y,z),(xx,yy,z),.043,metal,6)
  for j in [-1,1]:
   for x in range(61,118,9):tree(j*x,-21,random.uniform(5.55,8.1),1)
   for y in [-14,-25,-33]:lamp(j*43,y,j*pi/2,6.37)
   for x in [23.7,30,36]:
    shrubby(j*x,-16,4.89,3,1.)
   for z in [.3,.6,.9]:
    path(oval(0,-17,10+z*6,6+4*z,64),.29,.596+z*.004,plaz,True)
  rect(0,65,.052,37,56,grass)
  for j in [-1,1]:
   avenue([(j*26,38),(j*26,121)],8.72,plant=2)
def bridge(x,y,l,w,ang,index):
 with group('兰桂桥 · '+str(index),'04 溪畔',.32),tr(x,y,0,ang=ang):
  def zc(t):return .23+2.32*(1.-(2*t/l)**2)
  us=np.linspace(-l*.5,l*.5,44)
  for i in range(len(us)-1):
   y1=us[i];y2=us[i+1]
   ramp(0,y1,zc(y1),0,y2,zc(y2),w,wood)
   for s in [-1,1]:
    beam((s*w*.49,y1,zc(y1)-.24),(s*w*.49,y2,zc(y2)-.24),.33,oak,.52)
    for h in [1.11,.47]:
     beam((s*w*.465,y1,zc(y1)+h),(s*w*.465,y2,zc(y2)+h),.11,oak)
  for j,y0 in enumerate(np.linspace(-l*.5,l*.5,int(l/1.77))):
   for s in [-1,1]:
    base(s*w*.465,y0,zc(y0)-.16,.164,.164,1.35,oak)
    if j%3==0:
     base(s*w*.465,y0,zc(y0)+1.19,.22,.22,.128,led)
     light(s*w*.465,y0,zc(y0)+1.21,.16)
    if j%6==3:base(s*w*.423,y0,-.1,.4,.4,zc(y0)+.02,top)
def lan_gui():
 # creek centreline and banks as in the supplied drawing
 course=np.array([[166.,-18,4],[276,-15,5],[386,-12,8],[415,6,14],[446,39,28],[440,100,12],[429,149,8],[426,190,9],[463,257,11],[514,300,14],[560,312,13],[600,309,24],[650,307,27],[705,312,24],[753,322,16],[798,341,9],[851,370,11],[925,381,11],[977,414,15],[1002,464,9],[1013,527,5],[1021,609,6],[1033,688,7],[1095,751,8],[1173,782,7]])
 u=np.r_[0,np.cumsum(np.linalg.norm(np.diff(course[:,:2],axis=0),axis=1))]
 a=CubicSpline(u,course)(np.linspace(0,u[-1],435))
 center=a[:,:2];dir=unit(np.gradient(center,axis=0));v=np.stack([-dir[:,1],dir[:,0]],1)
 ra=a[:,2:3]*(1+np.sin(np.arange(len(a))*.48)[:,None]*.066)
 left=center+v*ra;right=center-v*ra
 with group('兰桂溪 · 曲岸','04 溪畔',.03):
  shape=sg.Polygon(np.concatenate([left,right[::-1]])).buffer(0)
  polygon(np.array(shape.buffer(2.5).exterior.coords)[:-1],.069,grass,.153)
  # water rendered as a separate surface to capture true planar reflection
  polygon(np.array(shape.exterior.coords)[:-1],.10,water)
  for side in [-1,1]:
   margin=center+side*v*ra
   new=center+side*v*(ra+2.31)
   for i in range(0,len(new)-1):
    x,y=margin[i]
    if 598<x<703 and side==1:continue
    quad((*margin[i],.11),(*margin[i+1],.11),(*new[i+1],.28),(*new[i],.28),juniper)
    if 161<x<196 or 838<x<859:continue
    if i%2==0:
     q=new[i]+v[i]*side*random.uniform(1.12,3.61)
     if not (side<0 and 589<x<716) and not (428<x<452 and y<185 and side==1):
      tree(*q,random.uniform(3.3,8.22),random.choice([0,0,2,1]))
    if i%3==0:
     ell(x,y,.173,random.uniform(.37,1.4),random.uniform(.4,1.62),random.uniform(.21,.61),top,7,4)
    for j in range(2):
     q=margin[i]+side*v[i]*random.uniform(.21,1.64)+dir[i]*random.uniform(-1.5,1.5)
     tree(*q,random.uniform(.46,1.49),random.choice([3,4]),.16,1.18)
   for lower,upper in [(0,145),(145,336),(338,406)]:
    path((center+side*v*(ra+5.3))[lower:upper],2.64,.298,walk)
  for x,y,r in [(632,286,3.5),(727,324,3.4),(599,307,2.59),(446,33,5.08),(958,392,3.8)]:
   polygon(oval(x,y,r,r*.72,21),.43,juniper,.34)
   tree(x,y,6.83,0,.45)
   for a1 in np.linspace(0,2*pi,7):tree(x+cos(a1)*r*.68,y+.51*r*sin(a1),1.18,3,.37,1.15)
  path([[594,344],[545,346],[501,331],[473,324],[427,324]],4,.24,walk)
  for x in np.arange(513,584,9.7):tree(x,339,random.uniform(5.24,7.83),0)
 bridge(562,312,39,4.22,-.14,1)
 bridge(784,337,38,4.43,.27,2)
 bridge(429,141,34,5.44,pi/2+.07,3)
 bridge(444,99,47,3.99,pi/2+.05,4)
 bridge(976,417,51,4.77,.63,5)

