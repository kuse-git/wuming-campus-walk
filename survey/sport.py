from geom import *
from math import asin
from grounds import lamp,avenue,shrubby,crossing
from letters import text3
def pitch(primary):
 z=.141
 polygon(rounded(0,0,96.7,181.09,48.35,34),.061,plaz)
 polygon(rounded(0,0,94.67,179.06,47.335,34),.068,track)
 polygon(rounded(0,0,72.3,156.69,36.15,34),.078,turf1)
 for i in range(9):
  r=36.5+i*1.22
  t=np.linspace(0,pi,100)
  p=np.column_stack([r*np.cos(t),r*np.sin(t)+42.195])
  path(np.vstack((p,-p)),.123,.104,stripe,True)
 for s in [-1,1]:
  p=np.linspace(-pi*.45,pi*.45,62)
  p=np.column_stack([35.95*np.sin(p),s*(42.2+35.95*np.cos(p))])
  p=p[(p[:,1]*s)>53.4]
  polygon(p,.097,track)
  for j in [1,-1]:
   t=np.linspace(.357,1.255,13)
   p=np.column_stack([j*35.2*np.cos(t),s*(42.195+35.2*np.sin(t))])
   polygon(np.vstack([p,[j*10,54.52]]),.11,turf2)
 for i in range(20):
  y=-52.5+(i+.5)*5.25
  x=35.22 if abs(y)<42 else sqrt(36**2-(abs(y)-40.5)**2)
  rect(0,y,.12,2*x,5.25,turf1 if i%2==1 else turf2)
 path([[-34,-52.5],[34,-52.5],[34,52.5],[-34,52.5]],.164,z,white,True)
 line([-34,0],[34,0],.165,z,white)
 path(oval(0,0,9.15,9.15,86),.164,z,white,True)
 polygon(oval(0,0,.205,.205,16),z+.002,white)
 for j in [-1,1]:
  for w,y in [(20.16,36),(9.16,47)]:
   path([[-w,j*52.5],[-w,j*y],[w,j*y],[w,j*52.5]],.164,z,white)
  polygon(oval(0,41.5*j,.22,.22,12),z,white)
  t=np.linspace(asin(5.5/9.15),pi-asin(5.5/9.15),33)
  path(np.column_stack([9.15*np.cos(t),j*(41.5-9.15*np.sin(t))]),.16,z,white)
  for s in [-1,1]:
   t=np.linspace(0,pi/2,16)
   path(np.column_stack([s*(34-np.cos(t)),j*(52.5-np.sin(t))]),.13,z+.003,white)
   cyl(s*34,j*52.5,z,.035,1.46,white,6);tri([s*34,j*52.5,z+1.46],[s*34,j*52.5,z+1.08],[s*34+.47,j*52.5-.14,z+1.31],ch1)
   cyl(s*3.66,j*52.5,z,.075,2.44,white,9);box(s*3.66,j*53.4,.15,.1,1.98,.115,white)
   rod((s*3.66,j*52.5,z+2.44),(s*3.66,j*54.34,z),.052,white)
  for y,h in [(52.5,2.44),(54.34,0)]:
   rod((-3.72,j*y,z+h),(3.72,j*y,z+h),.071,white)
  if primary:
   for x in np.arange(-3.62,3.65,.186):
    beam((x,52.5*j,z+2.4),(x,54.34*j,z),.013,white)
   for h in np.arange(.2,2.45,.2):box(0,(54.34-1.84*h/2.44)*j,z+h,7.3,.013,.013,white)
 for y in [-37,-36.4,-30,27.,39.2]:
  for s in [-1,1]:rect(41.36*s,y,.116,9.8,.087,white)
 if primary:
  for j in range(8):
   with tr(-37.11-1.22*j,31,0):
    text3(str(j+1),0,0,.12,1.26,stripe,.013,'arialbd.ttf',width=.75,horiz=True)
 for s in [-1,1]:
  for j in [-1,1]:
   with tr(49*s,66*j,0,ang=atan2(s,-j)):
    cone(0,0,.05,.36,.162,26.7,white,9)
    cyl(0,0,23.55,1.07,.163,metal,10)
    box(0,0,25.82,4.21,.31,2.39,top)
    for x in np.arange(-1.8,2,.593):
     for h in [25.02,25.57,26.12,26.67]:
      box(x,-.17,h,.47,.21,.448,led if primary else cream)
    light(0,-.46,26.13,1.62,2)
def grandstand():
 # Serrated tensile membrane over stepped color blocks
 with tr(-56.3,0,.04):
  box(-2.9,0,1.85,10.59,113.48,3.69,cream)
  for s in [-1,1]:
   box(-.8,s*56.46,4.05,15.51,.42,7.96,red)
   wallpoly=[[-8.3,0],[7.1,0],[7.1,1.66],[-8.3,9.8]]
   wall(wallpoly,s*57.17,.47,red)
  zones=[ch2,ch1,ch3,ch2,ch2,ch1,ch3,ch2]
  for j in range(18):
   x=6.38-j*.78;z=.8+j*.47
   base(x,0,.04,.816,112.66,z,plaz)
   for i in range(8):
    yc=-56+7+14*i
    box(x,yc,z+.071,.721,12.6,.146,zones[i]);box(x-.265,yc,z+.267,.16,12.6,.43,zones[i])
  box(-7.78,0,9.48,.21,112.4,.45,red)
  for j in range(-56,57,8):
   cyl(-8,j,.13,.235,16.58,white,10)
   beam((-7.95,j,10.05),(.54,j,14.76),.194,white)
   beam((-8.97,j,13.74),(7.32,j,13.97),.21,white)
   rod((.37,j,14.41),(.54,j,17.45),.082,white)
   if j==56:break
   def zc(u,v):return 13.6+.84*u+3.23*(1.-abs(v*2-1))**1.35*(1.-abs(u*2-1))**1.82+.36*(2*v-1)**2
   u=np.linspace(0,1,13)
   old=None
   for v in np.linspace(0,1,9):
    a=np.column_stack([-9.66+u*17.47,np.full(len(u),j+v*8),zc(u,v)])
    if old is not None:strip(old,a,canopy)
    old=a
   rod((-.92,j+4,17.43),(7.89,j+8,14.7),.052,white)
   rod((-.92,j+4,17.43),(7.89,j,14.7),.052,white)
   rod((-.92,j+4,17.13),(-.92,j+4,18.56),.067,white)
   box(-8.25,j+4,5.09,.21,7.36,6.21,red)
   box(-8.41,j+4,2.11,.31,4.9,3.98,gl)
   light(-.79,j,13.,.61,1)
def courtset(x,y,n,m,ang=0,tennis=0):
 with tr(x,y,0,ang=ang):
  w=18.22;d=31.56
  rect(0,0,.042,w*n+.94,d*m+.9,slate)
  rect(0,0,.051,w*n,d*m,court2)
  block(0,0,w*n+1,d*m+1)
  for i in range(n):
   for j in range(m):
    with tr((i-(n-1)/2)*w,(j-(m-1)/2)*d):
     wc=10.97 if tennis else 15;lc=23.77 if tennis else 28
     rect(0,0,.07,wc,lc,court if (i+j)%3!=0 else track)
     path([[-wc/2,-lc/2],[wc/2,-lc/2],[wc/2,lc/2],[-wc/2,lc/2]],.112,.086,white,True)
     rect(0,0,.09,wc,.102,white)
     if tennis:
      for j1 in [-1,1]:
       rect(j1*4.13,0,.086,.083,lc,white);rect(0,j1*6.4,.09,8.26,.093,white)
       cyl(j1*5.86,0,0,.051,1.15,black,5)
      box(0,0,1.08,11.7,.066,.066,white);box(0,0,.54,11.67,.025,.96,metal)
      rect(0,0,.09,.092,12.83,white)
     else:
      path(oval(0,0,1.79,1.79,29),.108,.085,white,True)
      for s in [-1,1]:
       rect(0,s*11.14,.084,4.7,5.78,walk)
       path([[-2.35,s*14],[-2.35,s*8.22],[2.35,s*8.22],[2.35,s*14]],.119,.09,white)
       path(oval(0,s*8.22,1.83,1.83,29),.091,.095,white,True)
       a=np.linspace(0,pi,42);path(np.column_stack([6.6*np.cos(a),s*(12.58-6.6*np.sin(a))]),.092,.091,white)
       box(0,s*14.63,1.53,.173,.24,2.9,metal)
       beam((0,s*14.63,2.4),(0,s*13.05,3.49),.136,metal)
       box(0,s*13.03,3.47,1.83,.116,1.07,white)
       box(0,s*12.95,3.4,.83,.063,.55,court)
       ring(0,s*12.54,3.15,.223,.263,.047,ch4,14)
  for s in [-1,1]:
   for a in np.linspace(-d*m/2,d*m/2,m*9+1):base(s*w*n/2,a,.08,.09,.09,3.6,metal)
   for a in np.linspace(-w*n/2,w*n/2,n*5+1):base(a,s*d*m/2,.08,.09,.09,3.6,metal)
   for z in [.61,2.81,3.65]:
    box(s*w*n/2,0,z,.06,d*m,.06,metal);box(0,s*d*m/2,z,w*n,.06,.06,metal)
def arena():
 with group('体育馆 · 折面与百叶','06 运动场',.55),tr(-259,235,0):
  block(0,0,114,78)
  rect(0,0,.073,112,81,stone)
  for i in range(16):rect((i-7.5)*6.8,0,.084,1.4,80,plaz)
  base(0,0,.095,88,52,5.4,glass)
  for j in [-1,1]:
   for x in np.arange(-43,43,4.93):box(x,j*26.29,2.69,1.41,1.41,5.3,cream)
   for y in np.arange(-25,26,4.97):box(j*44.5,y,2.7,1.31,1.47,5.41,cream)
  box(0,0,5.48,95.65,58.05,1.18,cream)
  base(0,0,5.67,90,55,13.53,glass)
  for sign in [-1,1]:
   for k in [0,1]:
    with tr(0,0,ang=(0 if sign<0 else pi)-k*pi*.5):
     w=95.4 if k==0 else 58.8;d=58.8 if k==0 else 95.4
     for j in range(2):
      # Side wings and flared, curved upper frame
      u=np.linspace(-1,1,37)
      x=u*w*.5
      def wallpt(f,pad=0.):
       z=5.51+f*(14.47+3.8*u*u)
       return np.column_stack([x*(1+f*.069), -np.full(len(u),d/2)-f*2.95+pad,z])
      if j==0:
       strip(wallpt(0),wallpt(.125),cream)
       strip(wallpt(.125,.19),wallpt(.79,.19),brick)
       strip(wallpt(.79),wallpt(.868),cream);strip(wallpt(.865,.64),wallpt(.996,.64),glass)
       strip(wallpt(1.015,-.21),wallpt(1.015,4.5),white)
       strip(wallpt(.98,-.23),wallpt(1.015,-.23),white)
       for f in np.linspace(.14,.785,24):strip(wallpt(f,.12),wallpt(f+.009,.12),darkred)
       for i in range(3,len(u)-3):
        beam(wallpt(.13,-.09)[i],wallpt(.795,-.09)[i],.119,white)
        if i%3==0:beam(wallpt(.865,.31)[i],wallpt(1.001,.31)[i],.11,black)
       for s in [-1,1]:
        sl=slice(0,4) if s<0 else slice(-4,None)
        strip(wallpt(0,-.42)[sl],wallpt(1.034,-.42)[sl],cream)
        strip(wallpt(1.034,-.42)[sl],wallpt(1.034,3.84)[sl],white)
        ix=3 if s<0 else -4
        quad(wallpt(0,-.42)[ix],wallpt(0,2.)[ix],wallpt(1.034,2.)[ix],wallpt(1.034,-.42)[ix],cream)
        light(s*w*.445,-d/2-2.1,7.,.78,1)
      else:
       box(0,-d/2,5.016,w,1.6,1.16,cream)
     if k==1 and sign==-1:
      with tr(.423*w,-d/2-2.63,19.17,rot=Rx(.165)):
       text3('体育馆',0,-.217,0,6.38,label,.26,'simhei.ttf',True,1.31,1.82)
  def textureRoof(x):
   y=np.linspace(-30.4,30.4,24)
   return np.column_stack([np.full(len(y),x),y,20.25+np.maximum((x/50.8)**2,(y/31.42)**2)*3.79])
  for x in np.linspace(-51.,51.,72)[:-1]:strip(textureRoof(x+102./71.),textureRoof(x),roof)
  for y in np.arange(-27,28,4):
   x=np.linspace(-50.3,50.3,26)
   z=20.37+np.maximum((x/50.8)**2,(y/31.42)**2)*3.79
   a=np.column_stack([x,np.full(len(x),y),z]);strip(a,a+[0,.179,.01],white)
def sports():
 with group('主体育场 · 红色跑道','06 运动场',.38),tr(-265,86,0):
  block(0,0,122,185);pitch(True)
 with group('主体育场 · 白帆看台','06 运动场',.49),tr(-265,86,0):grandstand()
 with group('网球与篮球场','06 运动场',.2):
  courtset(-201,116,1,5,tennis=1);courtset(-201,20,1,1)
  courtset(-257,184.93,1,3,ang=pi/2)
  for x in [-217,-187,-345]:
   for y in range(8,178,8):tree(x,y,random.uniform(4.42,6.55),1)
  for y in range(-10,175,31):
   for x in [-208,-310]:lamp(x,y,-1.57,7.82)
  for x in range(-342,-198,9):
   tree(x,283,7.33,0)
 arena()
 with group('西区田径场','06 运动场',.69),tr(-742,103,0,scale=.885):pitch(False);block(0,0,104,185)
 with group('兰园田径场','06 运动场',.71),tr(1198,417,0,scale=.844):pitch(False);block(0,0,108,190)
 with group('校区球场','06 运动场',.44):
  courtset(948,472,3,2);courtset(865,566,1,4,pi/2)
  courtset(568,22,1,5,pi/2,tennis=1);courtset(677,18,2,1)
  courtset(-738,214,3,1)

