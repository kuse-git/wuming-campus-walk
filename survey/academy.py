from geom import *
from gate import pilaster
from letters import text3
LIB=362.
def roofdeck(x,y,z,w,d,style=0):
 with tr(x,y,z):
  box(0,0,.1,w+1,d+1,.38,cream)
  if style==1:
   # low Chinese hip roof
   lo=np.array([[-w/2,-d/2,.3],[w/2,-d/2,.3],[w/2,d/2,.3],[-w/2,d/2,.3]])*np.array([1.011,1.05,1])
   hi=lo*[1-min(d*.5/w,.22),.28,1]+[0,0,min(2.25,d*.22)]
   strip(lo,hi,slate,True);faces(hi,slate)
   for a,b in zip(lo,hi):beam(a,b,.14,top)
   for t in [-1,1]:box(0,t*hi[2][1],hi[2][2],hi[2][0]*2,.14,.15,top)
  else:
   rect(0,0,.305,w,d,roof)
   for t in [-1,1]:
    box(0,t*(d/2-.1),.64,w,.23,.84,cream);box(t*(w/2-.1),0,.64,.23,d,.84,cream)
   for a in [-.27,.27]:
    box(a*w,0,.95,4.4,5.8,1.2,top)
    for j in [-1.4,1.4]:
     cyl(a*w,j,1.55,1.08,.3,metal,10);cyl(a*w,j,1.86,.84,.03,off,10)
def library():
 with group('图书馆 · 东西书库与光井','02 图书馆',.72),tr(0,LIB,0):
  block(0,31,108,65)
  # facade set back behind open classical colonnade and white rectangular frame
  base(0,32,0,99,59.5,32.56,cream)
  for s in [-1,1]:
   with tr(0,31.8,0,ang=0 if s==1 else pi):
    box(0,-30.3,30.85,98,2.05,3.82,cream)
    box(0,-30.3,32.88,99,2.35,.28,white)
    for u in [-1,1]:
     x=46.95*u
     base(x,-30.4,0,4.9,1.87,31.6,cream)
     for y in [-.48,.48]:
      for i in range(1,24):box(x,-31.34,1.34*i,4.87,.018,.027,sand)
     box(44.44*u,-31.32,17.02,.22,.19,24.52,white)
     box(45.29*u,-31.34,16.46,.06,.21,29.32,led)
    # repeated bays
    for a in [-1,1]:
     x=27.75*a
     box(x,-29.88,17.22,33.16,.84,24.5,gl)
     box(x,-29.11,2.28,32.8,.9,4.32,glass)
     for z,h,m in [(5.2,1.32,red),(10.59,.96,cream),(14.69,.84,cream),(18.81,.84,cream),(23.05,1.06,red),(29.09,.77,red)]:
      box(x,-30.4,z,33.29,.6,h,m)
      box(x,-30.64,z+.5*h+.006,33.29,.37,.083,white)
     for z in [8.14,12.51,16.61,20.71,25.67,27.24]:
      box(x,-30.34,z,33.27,.12,.084,black)
     for j in range(8):
      xx=a*(11.25+(j+.5)*4.125)
      for h in [-.974,.974]:box(xx+h,-30.36,17.2,.083,.14,23.56,metal)
      arch(xx,-30.61,26.02,3.79,1.09,1.86,.45,red,12)
      arcband(xx,-30.92,26.03,3.85,1.13,.19,.16,cream,12)
      box(xx,-31,29.16,3.68,.48,.31,white)
      for dx in [-.58,.58]:box(xx+dx,-29.7,2.43,.09,.23,3.91,metal)
     for j in range(9):
      xx=a*(11.25+j*4.125)
      base(xx,-30.26,0,.84,2.33,5.27,cream)
      base(xx,-30.95,.01,1.07,1.29,1.14,plaz)
      base(xx,-30.91,4.62,.69,1.12,25.07,red)
      box(xx+.27*a,-31.49,17.11,.081,.05,22.57,cream)
      for z in [4.86,23.35,29.42]:
       box(xx,-31.26,z,.93,1.02,.38,cream)
       box(xx,-31.49,z-.48,.46,.58,1.1,cream)
      box(xx,-31.49,24.11,.088,.18,2.76,white)
      base(xx,-31.7,.11,.51,.31,.15,led)
      light(xx,-31.85,.34,.33,1)
    # central recessed curtain wall
    box(0,-29.51,15.5,22,.41,28,glass)
    for j in range(-7,8):box(j*1.46,-29.8,15.5,.10,.24,28.4,metal)
    for z in np.arange(1,29,1.66):box(0,-29.81,z,21.56,.21,.095,metal)
    box(0,-30.45,22.98,22.58,2.12,.86,cream);box(0,-31.12,23.65,23.76,1.23,.41,white)
    for u in range(-1,2):box(u*4.17,-30.71,26.74,.71,1.11,6.04,red)
    box(0,-30.8,28.66,22,.71,.71,red)
    if s==1:
     box(0,-29.97,17.15,16.77,.39,7.52,cream)
     box(0,-30.24,17.15,16.08,.26,6.88,lcd)
     box(0,-30.4,17.15,16.24,.06,6.46,midnight)
     text3('德才并育  知行合一',0,-30.466,17.21,1.06,lit,.042,font='simkai.ttf',width=12.75)
     for u in (-1,1):
      box(6.02*u,-32.64,7.49,6.18,6.68,5.76,glass)
      box(2.947*u,-35.866,6.858,.131,.531,3.732,black)
      box(3.004*u,-36.113,6.858,.044,.015,3.59,led)
      box(4.364*u,-36.094,6.87,2.78,.061,3.54,gl)
      box(4.364*u,-36.155,6.267,2.8,.041,.057,white)
     box(0,-32.64,9.54,5.874,6.68,1.78,glass)
     for u in range(-6,7):
      if abs(u)>=2:box(u*1.47,-36.01,7.52,.11,.14,5.63,metal)
     for z in [5,8.64,10.24]:box(0,-36,z,18.21,.13,.14,black)
     box(0,-36.38,8.95,13.4,1.4,.32,metal)
     box(0,-37.095,8.84,13.31,.044,.065,led)
     for j in [-1,1]:
      base(j*9.63,-31.18,.12,.76,2.92,22.45,cream)
      box(j*10.75,-31.98,14.03,.19,.5,16.62,lit)
    else:base(0,-36.63,0,39,14.1,8.38,red);roofdeck(0,-36.63,8.3,39,14.1)
    text3('图书馆',0,-32.03,32.62,4.27,label,.4,space=2.46,width=27.37)
    for j in np.linspace(-13.4,13.4,7):base(j,-31.72,29.37,.12,.18,5.37,metal)
   with tr(49.76*s,31.52,0,ang=s*pi/2):
    base(0,0,.13,61.9,1.92,33.4,glass)
    for z in np.arange(.46,33.58,.66):box(0,-1.101,z,62.29,.32,.117,metal)
    for j in np.arange(-30.6,30.8,1.99):box(j,-1.12,16.87,.165,.25,33.59,black)
    for j in [-1,1]:
     box(j*17.83,-1.1,16.76,5.68,1.24,33.54,slate)
     box(j*17.83,-1.82,17.02,.14,.22,30.7,led)
  roofdeck(0,31.46,32.74,99.6,60.6)
  for s in [-1,1]:
   box(0,31.6+s*30,34.13,102,1.05,1.59,glass)
   box(0,31.6+s*30,34.98,102,1.09,.14,black)
   for x in np.arange(-50,51,2.2):box(x,31.6+s*30.59,34.36,.13,.13,1.45,black)
   for j in range(7):box(31.2*s,14.5+j*5.6,33.46,15,3.72,.32,slate)
  cyl(0,31.43,33.,13.71,1.21,cream,80);cyl(0,31.43,34.2,12.25,.18,sblue,84)
  for a in np.arange(0,pi,.19635): 
   with tr(0,31.43,0,ang=a):box(0,0,34.46,24.5,.14,.19,metal)
 with group('图书馆 · 大台阶与花池','02 图书馆',.66),tr(0,LIB,0):
  box(0,-3.3,2.44,25.87,9,4.82,plaz)
  box(0,-3.32,4.86,26.65,9.27,.24,stone)
  for i in range(33):
   h=(i+1)*.147+.13;y=-20.39+i*.395
   base(0,y,0,23.74,.41,h,stone)
   if (i%4)==0:box(0,y-.211,h-.054,23.68,.03,.034,led)
  for s in [-1,1]:
   for i in range(10):
    x=s*12.88
    base(x,-19.7+1.31*i,0,2,1.32,(i+1)*.475+.59,plaz)
    tree(x,-19.64+1.305*i,1.03,3,(i+1)*.475+.52,1.22)
   for dx in [11.84,13.83]:beam((s*dx,-20.6,.74),(s*dx,-7.1,5.66),.25,cream,.29)
   ramp(s*12.82,-20.6,.67,s*12.82,-7.1,5.54,1.95,juniper)
   for x in [16.2,34.86]:
    box(s*x,-4.58,.46,8,3.09,.68,stone);box(s*x,-4.55,.88,7.88,2.96,.21,juniper)
    for i in np.arange(-3,4,1.31):tree(x*s+i,-4.54,random.uniform(1.21,2.02),3,.89,1.05)
   for x in np.arange(16.25,47,3.35):ell(x*s,-9.65,.39,.305,.305,.35,top,12)
   for y in [-3,-6.3,-15.7,-21.8]:
    for x in [15,42]:
     base(s*x,y,0,.26,.26,.73,metal);base(s*x,y,.735,.21,.21,.22,led)
     light(s*x,y,.845,.38)
def academic_bar(w,d,n,floors,hero=True,theme=0):
 h=floors*4.14+1.18
 base(0,0,.03,w,d-2.2,h-.26,brick if theme==0 else red)
 for j in [-1,1]:
  with tr(0,j*(d/2-1.19),0,ang=pi if j>0 else 0):
   step=w/n;lo=4.89;hi=h-4.63
   box(0,.054,2.28,w-.35,.48,4.37,glass)
   for f in range(1,floors):
    z=f*4.14+1.95
    box(0,-.26,z,w-.41,.47,2.83,gl)
    box(0,-.53,z+0.48,w-.48,.075,.08,black)
    box(0,-.52,z-1.53,w-.31,.28,.25,cream)
    if hero and f in [2,3]:
     for a in range(0,n,3):
      x=(a-n*.5+.5)*step
      box(x,-.84,z-1.11,1.36,.69,.82,cream);box(x,-1.21,z-1.09,1.26,.12,.63,metal)
      for c in [0,.18,-.18]:box(x,-1.27,z-1.09+c,1.27,.12,.052,white)
   for i in range(n+1):
    x=(i-n*.5)*step
    base(x,-.39,0,.82,1.73,h-.22,cream)
    base(x,-.78,lo,.94,1.05,hi-lo,red if theme==0 else brick)
    box(x,-1.31,(lo+hi)*.5,.60,.044,hi-lo-.13,brick)
    for z,sz in [(1,2),(lo,.35),(hi,.39),(h-.49,.73)]:box(x,-.73,z,1.03,1.51,sz,cream)
    if i==n:continue
    x+=step*.5
    if hero:
     arch(x,-.78,3.36,step-.61,.94,.44,.78,cream,9)
     arcband(x,-1.18,3.36,step-.61,.95,.13,.111,white,9)
     arch(x,-.78,h-2.64,step-.71,1.15,1.05,.59,cream,10)
     for y in [-.72,.72]:
      box(x+y,-.52,(h+4.76)*.5,.082,.12,h-5.62,metal)
     box(x,-1.11,h-3.79,step-.54,.19,.39,cream)
     for dx in [-1.08,-.48,.48,1.08]:box(x+dx,-1.11,h-3.4,.106,.12,.68,cream)
    else:
     box(x,-.77,4.15,step,.84,.96,cream)
     box(x,-.77,h-1.76,step,.8,1.16,cream)
     box(x,-.51,h*.5,.11,.12,h-1,metal)
   for z in [4.7,hi,h-.52]:
    box(0,-.76,z,w+1.07,1.51,.27,white)
    box(0,-1.45,z+.17,w+.84,.16,.109,cream)
    if hero:box(0,-1.33,z-.19,w-.75,.16,.054,led)
   for x in [w/2,-w/2]:
    box(x,.29,h/2,1.05,2.5,h,cream)
  box(w*.5*j,0,h/2,1.56,d-1.38,h,red)
  for y in [-d/2+1.68,d/2-1.68,0]:box(w*.5*j,y,h/2,1.81,1.06,h,cream)
  for z in [4.7,h-4.63,h-.52]:box(w*.5*j,0,z,2,d-.04,.28,cream)
 roofdeck(0,0,h,w+1.45,d+.41,1)
 for x in np.linspace(-w*.36,w*.36,4):
  base(x,0,h+1.71,2.45,2.21,1.09,roof);box(x,0,h+2.84,2.29,2.1,.11,metal)
 if hero:
  for i in range(n):light((i-n*.5+.5)*w/n,-d*.5,4.2,.24,1)
def school(x,y,name,side,idx,hero=True):
 with group(name,'03 教学组团',.32+.001*y+.024*idx),tr(x,y,0,ang=0 if side==-1 else pi):
  block(0,0,88,71)
  rect(0,0,.073,91,74,stone)
  rect(0,0,.092,67,21.6,grass)
  rect(0,0,.099,7.9,31,plaz)
  for yy in [-24.2,24.2]:
   with tr(0,yy):academic_bar(76,17.7,16,5 if idx==0 else 6,hero)
  with tr(-37,0,0,ang=pi/2):academic_bar(36,10.6,8,5 if idx==0 else 6,False)
  with tr(0,0):academic_bar(69.3,12.36,14,5 if idx==0 else 6,False)
  for yy in [-11.8,11.8]:
   for xx in [-24,-16,-9,8,16,24]:tree(xx,yy,random.uniform(4.5,6.9),1)
  for yy in [-24,24]:
   with tr(0,yy,ang=pi if yy>0 else 0):
    pilaster(37,-8,21.9,4.25,5.28,brick,hero)
  with tr(35,-33,0):
   for xx in [4,14.94,26]:
    base(xx,0,0,2.53,5,10.35,cream);base(xx,-2.39,.72,1.82,.36,9.76,red)
    for z in [.7,1,9.8,10.4]:box(xx,-2.45,z,2.37,.48,.16,white)
   for xx in [9.4,20.54]:
    arch(xx,0,5.95,9.38,3.04,1.72,4.39,cream,16)
    arcband(xx,-2.32,5.98,9.3,3,.3,.25,white,16)
    box(xx,0,5.09,9.89,4.47,.64,cream)
    box(xx,0,5.87,9.7,4.2,.97,glass)
    for dx in np.arange(-4.32,4.7,1.11):box(xx+dx,-2.1,6,.07,.07,1.29,metal)
   for z in [10.65,11.09]:box(14.2,0,z,26.1,5.53,.46,cream)
   pilaster(27,0,22.4,5.8,5.92,red)
   for dx in [-1.22,0,1.22]:
    box(27+dx,-2.92,11.55,.35,.49,13.64,cream)
   for z in [5.1,5.56,17.42,17.81,20.6]:box(27,0,z,6.24,6.32,.19,white)
   if hero:text3(name,14.94,-2.64,5.37,6.51,signwhite,.095,'simkai.ttf',True,1.16,1.21)
  for x0 in [-34,30]:
   for y0 in [-14,14]:base(x0,y0,.11,5.55,3.02,14.19,brick)

