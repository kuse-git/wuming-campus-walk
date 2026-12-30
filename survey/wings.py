from geom import *
from grounds import *
from academy import academic_bar,roofdeck
from arts import modern
def residential(x,y,w=65,d=15.6,n=6,ang=0,style=0,detail=0):
 with tr(x,y,0,ang):
  h=n*3.41+.56
  block(0,0,w+1,d+4.6)
  box(0,0,.072,w+3.6,d+4.35,.128,plaz)
  theme=cream if style<=1 else red
  alt=brick if style in (1,2) else sand
  base(0,0,.095,w,d-1.12,h,theme)
  for s in [-1,1]:
   for lvl in range(n):
    z=1.86+3.41*lvl
    box(0,s*(d*.5-.47),z,w-.41,.41,2.31,glass if style==1 else gl)
    box(0,s*(d*.5+.035),z-1.12,w+.14,1.36,.81,alt if lvl>0 else red)
    box(0,s*(d*.5+.45),z-.65,w-.37,.42,.14,white)
    if detail:
     box(0,s*(d*.5+.59),z-.31,w-.37,.057,.129,metal)
     for x0 in np.arange(-w*.482,w*.483,6.8):box(x0,s*(d*.5+.66),z-.52,.095,.12,.39,metal)
   for i,dx in enumerate(np.linspace(-w*.5+.37,w*.5-.37,1+round(w/3.8))):
    box(dx,s*d*.5,h*.5,.63,1.83,h,cream)
    if detail:box(dx+1.53,s*(d*.5-.24),h*.5,.1,.11,h-.33,metal)
   for j in [-1,1]:
    x0=(w*.5-5.16)*j
    box(x0,s*(d*.5+.52),h*.5,2.81,1.46,h,alt)
    box(x0,s*(d*.5+1.32),h*.53,1.06,.15,h*.83,gl)
    for z in np.arange(3.15,h,3.41):box(x0,s*(d*.5+1.36),z,1.52,.36,.56,cream)
   box(s*w*.5,0,h*.5,.96,d+1.33,h,cream)
   box(s*(w*.5+.51),0,h*.5,.22,d*.78,h-.75,red if style>=1 else sand)
   box(s*(w*.5+.67),0,h*.5,.13,d*.4,h-.91,cream)
   box(0,s*(d*.5+.85),h-.33,w+.37,.31,.3,white)
   box(0,s*(d*.5+.67),h-1.74,w,.93,.21,cream)
  roofdeck(0,0,h,w+1.22,d+2.19,1 if style>=2 else 0)
  if style<=1:
   for dx in [-w*.38,w*.38]:box(dx,0,h+1.36,5.86,7.24,2.56,cream);box(dx,0,h+2.76,6.35,7.81,.29,roof)
  for dx in np.arange(-w*.46,w*.49,10.26):
   tree(dx,-d*.5-3.94,random.uniform(4.33,6.74),random.choice([0,1]))
   if random.random()<.19:lamp(dx+3.61,-d*.5-3.94,pi)
def courtblock(x,y,n=6,w=66,d=52,detail=False):
 with tr(x,y):
  for s in [-1,1]:
   residential(0,s*(d*.5-6.5),w,13.88,n,0,2,detail)
   box(s*(w/2-3.81),0,7.63,7,d-10,14.83,glass)
   for z in [3.52,7.22,10.94,15.16]:
    box(s*(w/2-3.81),0,z,7.48,d-10,.43,cream)
   box(s*(w/2-3.81),0,15.53,7.75,d-10,.42,slate)
   for t in [-1,1]:
    box(s*(w/2-3.81),t*(d/2-4.3),10.46,6.69,6.53,20.91,red)
    box(s*(w/2-3.81),t*(d/2-4.3),21.21,7.46,7.27,.73,cream)
   for j in [-15,15]:tree(j,s*5,7.1,1)
  rect(0,0,.093,60,d-18,grass)
  rect(0,0,.108,6.32,d-18,walk)
def housing():
 for j,(x,y) in enumerate([(252,454),(255,346),(350,323),(375,384),(316,415),(316,486),(375,472)]):
  with group(f'实验教学楼群 {j+1:02}','08 实验教学区',.54+j*.033):courtblock(x,y,6 if j%2 else 5,57 if j<2 else 49,47,j<2)
 with group('松园 · 宿舍与餐厅','09 生活区',.52):
  for j,y in enumerate([318,358,404,447,491,531,568]):
   for x in [-310,-226]:
    if j in [2,3] and x==-310:continue
    residential(x,y,w=66,n=6,style=0,detail=j<2)
   if len([1 for t in [0,2,4,6]if t==j]):
    avenue([(-352,y+17),(-187,y+17)],6.56,plant=0)
  modern(-306,429,.2,58.2,48.36,14.84,3,cream,red,True)
  for x in [-353,-269,-185]:avenue([(x,305),(x,596)],7.7,plant=1)
  avenue([(-363,596),(168,595)],8.9,plant=2)
  for j in range(5):residential(-132+61*j,560,w=43,d=12.14,n=3,style=2)
 with group('桂园 · 公寓组团','09 生活区',.69):
  for x,ys in [(512,[80,116,152,189,225]),(600,[173,206,239]),(695,[166,201,236]),(783,[163,198])]:
   for y in ys:residential(x,y,w=69,n=6,style=1,detail=True)
  for x in [512,600,695,783]:
   ymin,ymax=(80,225) if x==512 else (174,236)
   if x==783:ymax=198
   for j in [-1,1]:
    box(x+j*28,(ymin+ymax)/2,4.16,6.68,ymax-ymin,7.93,cream)
    box(x+j*28,(ymin+ymax)/2,8.29,7.34,ymax-ymin,.47,slate)
  modern(601,79,.05,58.2,58.8,12.44,3,cream,red,True)
  text3('桂园餐厅',601,48.95,11.47,1.36,label,.12,'simhei.ttf',width=11.26)
  for j in [-1,1]:avenue([(512+42*j,41),(512+42*j,229)],6.55,plant=0)
  avenue([(498,251),(710,258),(810,235)],6.9,plant=1)
  for j,xx in enumerate([743,819,895]):
   for k in range(3 if j<2 else 2):
    residential(xx+k*16.24,52+56.3*j-k*31.69,w=68.52,d=16.23,n=8 if j==0 else 6,style=j%2,ang=.53)
  residential(947,110,60.45,13.72,7,.58,0)
 with group('兰园 · 综合训练馆','09 生活区',.79):
  for k in range(3):residential(998+104*k,279.,w=76.63,n=7,style=0)
  for k in range(2):residential(1048+93*k,323.,w=80.3,n=7,style=0)
  modern(954,230,.05,74.1,49.66,12.84,3,cream,wood,True)
  modern(1087,427,.071,103.9,119.7,15.68,3,cream,red,True)
  box(1087,427,16.83,104.6,120.1,.39,metal)
  box(1087,427,17.31,91,103,.43,roof)
  for s in [-1,0,1]:box(1087+s*22,427,17.66,11.9,73.51,.37,glass)
  text3('综合训练馆',1087,365.91,16.67,2.96,label,.29,'simhei.ttf',width=27.96)
  for h in [349,508]:avenue([(937,h),(1233,h)],7.88,plant=1)
 with group('西区 · 公寓组团','09 生活区',.91):
  for i in range(7):
   for x in [-429,-518]:
    if i==3 and x==-518:continue
    residential(x,37+34*i,w=66,n=6,style=0)
  for x in [-562,-477,-390]:avenue([(x,18),(x,275)],7.68,plant=1)
  modern(-523,137,0,56,43,13.68,3,sand,red,True)
 with group('西区 · 学院与连廊','08 实验教学区',.81):
  for y in [54,127,201]:
   courtblock(-645,y,n=5,w=56,d=51)
  for y in [57,200]:residential(-596,y,33,14.26,4,0,2)
  for x in [-688,-576]:avenue([(x,28),(x,271)],7.94,plant=1)
  avenue([(-804,4),(-806,297)],12.69,True,plant=2)

