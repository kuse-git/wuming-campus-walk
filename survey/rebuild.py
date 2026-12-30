"""Wuming game 1.1. All coordinates in metres. Survey source is the supplied 6265 x 2863 perspective campus plan.
The game scene lives here independently of the film assets. The original remains untouched.
"""
from geom import *
import geom,cv2,sys
from grounds import avenue,lamp,crossing,shrubby
import grounds,arts,creek,sport,academy,wings,fringes,streets
from letters import text3
from scipy.interpolate import CubicSpline
from shapely.geometry import Polygon
import shapely
from pathlib import Path
import shutil, math
random.seed(797)
SRC=SOURCES/'stage'/'mesh'
raw=json.loads((SRC/'layout.json').read_text(encoding='utf8'))
labelred=geom.label
boards=[];carspots=[];record=[];nets=[];finish=[]
def old(i,at=(0,0),new=None,sx=1,sy=1,name=None):
 assert len(groups)==i,(len(groups),i)
 g=raw['groups'][i]
 with group(name or g['name'],g['layer'],g['build'],g['typ']):
  with np.load(SRC/g['file'])as a:
   q=a['q'].copy()
   if new is not None:q[:,:,:2]=(q[:,:,:2]-at)*[sx,sy]+new
   faces(q,a['m'])
def mark(name,x,y,w=0,d=0):
 record.append([name,round(float(x),2),round(float(y),2),round(float(w),2),round(float(d),2)])
def label(txt,x,y,z=3.8,w=None,ang=0,scheme=0):
 w=w or max(3.35,len(txt)*.751)
 h=max(.92,min(1.51,w/(len(txt)+.5)*1.69))
 with tr(x,y,z,ang):
  m=[midnight,brick,slate,carblue][scheme%4]
  box(0,.022,0,w+.14,.19,h+.12,copper)
  box(0,-.037,0,w,.14,h,m)
  # Front face is a single printed plaque. Its atlas UVs are assigned in the exporter.
  j=len(boards)
  p=world([[-w/2,-.116,-h/2],[w/2,-.116,-h/2],[w/2,-.116,h/2],[-w/2,-.116,h/2]])
  boards.append([txt,scheme,round(w/h,4),p.tolist()])
  quad((-w/2,-.116,-h/2),(w/2,-.116,-h/2),(w/2,-.116,h/2),(-w/2,-.116,h/2),1000+j)
def directory(x,y,name,angle=0):
 with tr(x,y,0,angle):
  base(0,0,0,3.93,.66,.235,stone)
  for s in [-1,1]:
   box(s*1.55,0,1,.104,.13,1.8,black)
   box(s*1.55,0,1.93,.202,.22,.18,led)
  box(0,0,1.68,3.91,.36,1.29,slate)
  box(0,0,2.35,4.05,.51,.108,copper)
  label(name,0,-.167,1.72,3.74,0,0)
  label(name,0,.167,1.72,3.74,pi,0)
  light(0,-.52,2.21,.18)
def bench(x,y,a=0):
 with tr(x,y,0,a):
  for t in (-.78,.78):
   box(t,0,.29,.14,.59,.48,metal)
   beam((t,.27,.19),(t,.35,1.04),.086,slate)
  for i in range(4):box(0,-.21+.144*i,.536,2.19,.131,.074,wood)
  for i in range(2):box(0,.313+.025*i,.802+.16*i,2.19,.063,.138,wood)
def lot(x,y,rows,n,ang=0,wide=2.71,pop=.59):
 with tr(x,y,0,ang):
  d=11.3*rows
  rect(0,0,.064,n*wide+1.61,d+1.21,road)
  for r in range(rows):
   dy=11.3*(r-(rows-1)/2)
   rect(0,dy-2.78,.072,n*wide,.117,stripe)
   rect(0,dy+2.98,.073,n*wide,.089,stone)
   for j in range(n+1):
    xx=(j-n*.5)*wide
    rect(xx,dy-5.38+5.34,.077,.092,5.58,stripe)
    if j<n and random.random()<pop:
     a0=world((xx+wide/2,dy,.081))
     carspots.append([*a0,ang+random.choice([0,pi]),random.randrange(5)])
   for s in [-1,1]:
    if r%2==0:lamp(s*(wide*n*.5+1.22),dy,pi/2*s,5.45)
def linegrove(a,b,every=8,ht=6.5):
 vec=np.subtract(b,a);N=max(1,int(np.linalg.norm(vec)/every))
 for i in range(N):
  pt=np.asarray(a)+vec*((i+.44)/N)
  tree(*pt,random.uniform(.8,1.15)*ht,random.choice([0,1,1,2]))
def doorface(x,y,floors=6,nm=None,ang=0,style=1):
 with tr(x,y,0,ang):
  for j in [-1,1]:
   base(j*3.19,-.68,0,.73,2.54,4.51,cream)
   box(j*3.19,-1.994,2.66,.39,.182,3.44,brick)
   box(j*3.19,-2.08,2.91,.12,.048,1.29,lit)
  base(0,-1.02,4.43,8.69,3.25,.51,cream)
  base(0,-1.02,4.93,8.85,3.34,.104,slate)
  base(0,-2.46,4.32,7.42,.132,.105,led)
  box(0,-.2,1.78,5.55,.37,3.67,glass)
  for xx in [-2.45,-1.23,0,1.23,2.45]:box(xx,-.422,1.92,.068,.12,3.61,metal)
  for j in [-1,1]:rod((j*.14,-.58,1.25),(j*.14,-.58,2.01),.032,copper,6)
  for k in range(3):base(0,-1.8,.132*k,6.85-k*.145,3.7-k*.66,.138,stone)
  if nm:streets.opening(nm)
  if nm:label(nm,0,-2.72,4.68,8.13 if len(nm)>8 else 5.39,0,style)
  light(0,-2.22,4.28,.49)
def colonnade(a,b,levels=2,width=3.86,redbrick=0):
 d=np.subtract(b,a);le=np.linalg.norm(d);rot=atan2(d[1],d[0])
 with tr(*(np.add(a,b)*.5),0,rot):
  rect(0,0,.118,le,width+.58,stone)
  for k in range(levels):
   ht=4.06*(k+1)
   box(0,0,ht,le,width,.31,cream)
   for s in [-1,1]:
    box(0,s*(width*.5-.09),ht+.51,le,.16,.77,red if redbrick else cream)
    box(0,s*width*.5,ht+.99,le,.128,.13,white)
  box(0,0,4.06*(levels+1),le+.48,width+.85,.421,slate)
  for u in np.linspace(-le/2+.35,le/2-.35,1+int(math.ceil(le/6.25))):
   for s in [-1,1]:
    base(u,s*(width*.5-.36),.081,.49,.48,4.06*(levels+1),cream)
    base(u,s*(width*.5-.36),.039,.78,.81,.87,brick)
def hall(x,y,w,d,title,style=0,h=12.66):
 with tr(x,y):
  block(0,0,w+1,d+3)
  rect(0,0,.044,w+7,d+5.3,plaz)
  arts.modern(0,0,.064,w,d,h,3,cream,brick if style!=2 else metal,True)
  for j in [-1,1]:
   base(j*(w/2-3),.1,.07,5.77,d+.93,h+1.1,red if style==2 else brick)
   box(j*(w/2-3),.1,h+1.28,6.3,d+1.4,.34,white)
  box(-w*.1,0,h+.82,w*.32,d*.29,1.21,slate)
  for j in range(6):box(-w*.1+w*(j-2.5)*.05,0,h+1.55,w*.037,d*.245,.28,sblue)
  doorface(0,-d*.5-.47,nm=title,style=style)
  for j in [-1,1]:
   bench(j*w*.36,-d*.5-1.65)
   for y0 in np.arange(-d*.5+3.56,d*.5,4.17):
    for k in range(3):
     box(j*(w/2+.477),y0,2.41+k*h/3,.14,2.58,2.25,gl)
     box(j*(w/2+.531),y0,2.41+k*h/3,.17,.109,2.26,cream)
     box(j*(w/2+.552),y0,1.29+k*h/3,.249,2.68,.162,white)
   label(title,j*(w/2+.693),0,h-1.73,8.65,j*pi/2,style)
  path([(0,-d/2-1),(0,-d/2-9.6)],6.18,.116,stone)
  mark(title,x,y,w,d)
def simple(x,y,w,d,nm):
 arts.modern(x,y,.09,w,d,6.89,2,cream,red,False)
 block(x,y,w,d);label(nm,x,y-d/2-.47,4.69,5.59)
 mark(nm,x,y,w,d)



def college(x,y,index,side):
 # The guide shows three parallel bars, two courtyards and a narrow connecting gallery on the axis side.
 names=[["第一教学楼","第二教学楼"],["自然资源与测绘学院","旅游与文化学院"],["地理与海洋研究院","数学与统计学院"]]
 back=[['第一教学楼','第二教学楼'],['地理科学与规划学院','计算机与信息工程学院'],['环境与生命科学学院','化学与材料学院']]
 nm=names[index][side>0];other=back[index][side>0]
 hh=5 if not index else 6;w=62 if index==0 else 74
 gap=36.6 if not index else 36
 with group(nm+' · '+other,'03 教学组团',.38+y*.00068),tr(x,y):
  mark(nm,x,y-gap,w,15);mark(other,x,y+gap,w,15)
  block(0,0,w+3,2*gap+16.5)
  rect(0,0,.068,w+8,2*gap+24,plaz)
  for t in [-1,0,1]:
   with tr(0,gap*t):
    wid=w if t==0 else (w-9 if index else w-3)
    academy.academic_bar(wid,14.25,round(wid/4.31),hh,hero=(t==-1 or index==0),theme=int(index>0))
    if t==-1:doorface(0,-7.36,hh,nm)
    if t==1 and index:doorface(0,7.51,hh,other,pi,0)
  a=-side*(w/2-3.4)
  colonnade((a,-gap),(a,gap),hh-1,7.86,1)
  for j in [-1,1]:
   rect(0,j*gap/2,.091,w-15,gap-20,grass)
   rect(0,j*gap/2,.105,4.56,gap-10,stone)
   for i in [-1,1]:
    tree(i*10,j*gap/2,5.26,0)
    bench(i*5,j*gap/2,-i*pi/2)
   base(-a,gap*j-4,.14,4.81,6.31,hh*4.14+.57,brick)
   base(-a,gap*j-4,hh*4.14+.49,5.85,6.78,.53,cream)
  if index==0:
   # Brick arches over both approaches to the lawn, with the path clear beneath.
   with tr(a-side*10,-gap):
    for u in [-9.15,0,9.15]:
     base(u,0,.06,1.24,4.4,8.7,cream)
     base(u,-2.1,.6,.78,.46,7.2,red)
    for u in [-4.575,4.575]:arch(u,0,4.9,8.22,2.1,1.12,3.78,cream,14)
    box(0,0,8.8,20.4,5.1,.5,white)
    label(nm,0,-2.56,8.1,6.11,0,1)
def center():
 for i in range(4):old(i)
 mark('南门',0,0)
 # Refit axial spacing to the ground plane without changing the flag riser or school crest.
 offset=len(trees);lamps=len(lights);grounds.ceremonial()
 def warp(a):
  x=a[...,0];y=a[...,1];x[...]=np.sign(x)*np.interp(abs(x),[0,15,32,45,55,59,68,158,176],[0,15,28,37.5,48,56,63,168,183])
  y[...]=np.interp(y,[0,12,42,74,86,96,114,222,240,258,318,333,340,440,518,544],[0,15,56,74,86,102,134,239,283,298,356,372,379,478,546,574])
 for ls,start in [(trees,offset),(lights,lamps)]:
  pts=np.array(ls[start:]);warp(pts);ls[start:]=pts.tolist()
 for i in [4,5]:
  file=MD/groups[i]['file']
  with np.load(file)as data:q,m=data['q'],data['m']
  warp(q);np.savez(file,q=q,m=m)
  groups[i]['bounds']=[q.min((0,1)).tolist(),q.max((0,1)).tolist()]
 # Both library floors and interior portal rise from the same front stair.
 for i in [6,7]:old(i,(0,0),(0,39))
 mark('图书馆',0,436,104,81)
 for j in [-1,1]:
  for t,y in enumerate([198,345,487]):college(j*(81 if t==0 else 95),y,t,j)
 with group('南师广场 · 轴线与城市道路','05 校园环境',.028):
  mark('南师广场',0,91)
  for yy,amp,d in [(162,7.5,1),(195,9,-1),(226,6,-1),(298,6,1),(327,8,-1),(348,5,1)]:
   xs=np.linspace(-29,29,24)
   path(list(zip(xs,yy+d*amp*np.sin((xs+29)/58*pi))),2.8,.195,plaz)
  for s in [-1,1]:
   avenue([(s*37.5,136),(s*37.5,375)],7.4,plant=0,z=.081)
   for y in [65,103,168,200,233,309,332,350]:bench(s*30.2,y,-s*pi/2)
   avenue([(s*27,57),(s*129,57),(s*161,67),(s*168,89)],7.3,plant=0,z=.086)
   for y in [133,283,373,477,548]:crossing(s*168,y,8.25)
   linegrove((s*151,132),(s*151,539),8.91)
   for y in [62,120,242,290,364]:
    lamp(s*33,y,pi/2*s)
   avenue([(s*163,282),(s*184,282)],9.11,plant=0,z=.077)
   avenue([(s*37.5,239),(s*166,239)],6.4,plant=0,z=.072)
   avenue([(s*37.5,372),(s*55,372),(s*56,386)],7.88,plant=0,z=.069)
  linegrove((-41,488),(41,488),10.8,6.4)
  path([(-55,371),(55,371)],10.7,.136,plaz)
  avenue([(0,484),(0,601)],8.25,plant=1,z=.067)
  # South gateway car parks and the spur to the arts quarter.
  lot(-120,21,4,23,0,2.78,.55)
  lot(66,30,2,17,0,2.82,.47)
  for x in [-156,-84,37,95]:avenue([(x,-1 if x<0 else 20),(x,58)],4.91,plant=0,z=.07)
  avenue([(-350,-58),(-155,-58),(-75,-54),(0,-47),(171,-32),(414,-14),(545,-4),(614,-1),(664,-6),(709,-25),(744,-49),(804,5),(993,185),(1141,327),(1165,369),(1174,603),(1172,636),(186,637),(-363,635),(-363,291),(-865,291),(-858,-59),(-350,-58)],25,True,plant=2,z=.045)
  for x,y1,y2 in [(-363,-58,291),(183,-32,637)]:
   avenue([(x,y1),(x,y2)],20.9,True,plant=2,z=.049)
   for ya,yb in ([(-11,115),(148,265),(302,526),(570,612)] if x>0 else [(-32,-1),(17,253)]):
    rect(x,(ya+yb)/2,.09,2.78,yb-ya,juniper)
    linegrove((x,ya),(x,yb),12.12,6.6)
    for y in (ya-4,yb+4):crossing(x,y,20.73)
  for x in [-325,-299,-273,-247]:crossing(x,290,20,pi*.5)
  avenue([(-339,-1),(-340,276),(-339,589)],7.1,plant=0,z=.073)
  avenue([(-337,284),(-167,284)],8.71,plant=2,z=.074)
  avenue([(-169,-11),(-169,574)],9.27,plant=0,z=.083)
  avenue([(-169,544),(157,544)],7.15,plant=0,z=.085)
  directory(-31,52,'南师广场')
  directory(30,126,'教学区')
  directory(-162,265,'体育馆',pi*.5)
  directory(46,369,'图书馆',-.2)
  directory(7,580,'北校门',pi)
  directory(-153,390,'松园',pi*.5)
  directory(-146,554,'中环北路',pi)
  directory(169,441,'中环东路',-pi*.5)
  directory(-161,321,'中环西路',pi*.5)
  directory(37,74,'中环南路')
  directory(-88,53,'行政办公楼')
  directory(24,4,'1号校门（南）')
  # A secondary north entrance on the axis and gate piers with a clear pedestrian passage.
  for x in (-14,-6,6,14):
   base(x,588,0,2.6,3.1,4.76,brick);base(x,588,4.61,3.13,3.49,.51,cream)
   box(x,588,5.49,.51,.51,.93,lit)
  avenue([(0,581),(0,637)],11.9,plant=0,z=.081)
  streets.gateblock(0,588,0,'北校门',label,6,False)
  mark('北校门',0,588)
  simple(-93,568,75,13,'1号后勤服务用房')
  simple(65,566,34,13,'后勤仓库');simple(116,566,34,13,'实训车间')
 old(15,(653,509),(617,575))
 mark('东北门',617,575)



def athletics():
 assert len(groups)==16
 old(16,(-265,86),(-265,74))
 old(17,(-265,86),(-265,74))
 mark('主体育场',-265,74,95,179)
 with group('主体育场 · 分区球场和停车坪','06 运动场',.26):
  sport.courtset(-199,100,1,4,tennis=1)
  sport.courtset(-199,14,1,1)
  sport.courtset(-263,179,1,2,pi/2,1)
  for a in [-331,-214,-182]:linegrove((a,-4),(a,162),9.31,5.73)
  for y in range(3,179,33):
   for x in [-313,-183]:lamp(x,y,-1.57,7.82)
  lot(-326,230,1,21,pi/2,2.7,.68)
  mark('体育馆',-259,235,99,66)
  directory(-208,184,'体育与健康学院')
  doorface(-259,206.06,nm='体育馆',style=0)
  for s in [-1,1]:streets.planter(-259+s*5.3,203.86,flower,1)
  doorface(-124,71.2,nm='行政办公楼',style=1)
  avenue([(-332,193),(-176,193)],6.65,plant=0,z=.054)
 old(19)
 with group('西区田径场','06 运动场',.68),tr(-758,73,scale=.959):
  sport.pitch(False);block(0,0,99,183)
 with group('兰园田径场','06 运动场',.77),tr(1083,490,scale=.937):
  sport.pitch(False);block(0,0,98,181)
 mark('西区田径场',-758,73,91,171);mark('兰园田径场',1083,490,90,168)
 with group('兰园与桂园 · 网球篮球排球场','06 运动场',.41):
  sport.courtset(813,475,3,1)
  sport.courtset(810,532,1,3,pi/2,1)
  sport.courtset(805,569,1,4,pi/2)
  sport.courtset(547,50,1,4,pi/2,tennis=1)
  sport.courtset(632,46,2,1)
  sport.courtset(-758,182,1,2,pi/2,1)
  sport.courtset(786,130,1,1,.76,1)
  for x in [465,567,765,845]:
   linegrove((x,25),(x+52,25),7.5,5.4)
def waterfront():
 assert len(groups)==23;creek.clockmain()
 mark('3号实验教学楼',612,435,50,33)
 mark('1号实验教学楼',530,481,68,119);mark('2号实验教学楼',693,481,68,119)
 with group('兰桂溪 · 三处宽水面与游步道','04 溪畔',.035):
  # Traced from bank-to-bank widths and bridge anchors in plan space, including the southern meander.
  route=np.array([[224,-36,4],[268,-34,6],[332,-25,5],[360,-5,7],[395,23,11],[425,54,30],[432,83,29],[432,114,16],[427,149,10],[424,184,9],[425,226,10],[441,260,9],[468,300,17],[481,324,12],[528,350,12],[563,354,16],[610,351,33],[640,352,29],[680,349,19],[709,354,12],[743,365,10],[763,381,11],[802,423,10],[841,442,16],[872,462,12],[901,495,10],[917,540,6],[920,562,5],[892,610,6],[886,649,5],[880,721,5.6],[897,801,6.1]])
  steps=np.r_[0.,np.cumsum(np.linalg.norm(np.diff(route[:,:2],axis=0),axis=1))]
  pts=CubicSpline(steps,route)(np.linspace(0,steps[-1],418))
  center=pts[:,:2];d=unit(np.gradient(center,axis=0));normal=np.c_[-d[:,1],d[:,0]]
  radii=pts[:,2:3]*(1.+np.sin(np.arange(len(pts))*.55)[:,None]*.068)
  sides=[center+sgn*normal*radii for sgn in [-1,1]]
  shape=Polygon(np.concatenate([sides[0],sides[1][::-1]])).buffer(0)
  polygon(np.array(shape.buffer(2.6).exterior.coords)[:-1],.08,grass,.157)
  polygon(np.array(shape.exterior.coords)[:-1],.10,water)
  for side,margin in zip([-1,1],sides):
   outer=margin+side*normal*2.31
   walkpts=margin+side*normal*5.48
   for j in range(len(outer)-1):
    x,y=margin[j]
    if (side==1 and 551<x<671 and y>300) or y>607:continue
    quad((*margin[j],.11),(*margin[j+1],.11),(*outer[j+1],.24),(*outer[j],.24),juniper)
    if y>33 and not (y>555 and x>894):
     line(walkpts[j],walkpts[j+1],2.56,.158,walk)
    if y<5 or (x<447 and abs(y-253)<12) or (746<x<792 and y<418):continue
    if j%3==0:
     q=outer[j]+normal[j]*side*random.uniform(.1,1.22)
     tree(*q,random.uniform(4.1,8.76),random.choice([0,1,2]),.14)
     ell(x,y,.161,1.11,.74,.32,top,7,4)
    if j%12==0 and y>20:
     cyl(*outer[j],.16,.119,.69,metal,8);cyl(*outer[j],.83,.13,.18,led,8);light(*outer[j],1.04,.2)
    for k in range(2):
     q=margin[j]+side*normal[j]*random.uniform(.12,1.86)+d[j]*random.uniform(-1.61,1.61)
     tree(*q,random.uniform(.51,1.34),random.choice([3,4]),.14,1.19)
  for x,y,r in [(442,65,4.5),(416,58,4),(539,349,2.8),(627,341,4.9),(671,359,3.9),(851,443,4.98)]:
   polygon(oval(x,y,r,r*.75,22),.375,juniper,.34);tree(x,y,5.55,0,.39)
   for a in np.arange(0,6.28,.87):tree(x+r*.7*cos(a),y+r*.52*sin(a),.95,3,.41)
  for pts in [[(534,328),(552,313),(575,315),(598,323),(626,314),(650,316),(680,318),(708,320),(735,315),(766,297)],[(473,377),(505,380),(555,383),(579,389)],[(655,391),(697,382),(751,391)],[(775,385),(805,382),(853,399),(901,405),(933,447)],[(861,409),(884,444),(902,469),(927,476)]]:
   path(pts,3.06,.185,stone)
  for i in range(8):
   a=pi*(.5+i/7);p0=(928+cos(a)*18,453+sin(a)*18)
   bench(*p0,a-pi/2)
  polygon(oval(929,453,19,23,44),.151,plaz)
  path(oval(929,453,12,15,41),.8,.172,cream,True)
  for x,y in [(548,361),(697,375),(488,329),(433,82)]:
   if not shape.contains(__import__('shapely').Point(x,y)):bench(x,y,.33)
  directory(568,389,'3号实验教学楼')
  for i,x in [(1,530),(2,693)]:directory(x,406,str(i)+'号实验教学楼')
  directory(628,561,'东门（东北）',pi)
  label('3号实验教学楼',612,395.76,5.27,9.51,0,0)
  directory(596,389,'3号实验教学楼')
  for j in [-1,1]:streets.planter(612+j*6.72,395.14,red,1)
  directory(938,553,'东环北路',pi)
  directory(206,184,'东环西路',pi*.5)
  directory(221,149,'东环南路')
  directory(455,268,'兰桂溪',-pi*.5)
  directory(532,396,'实验教学区')
  for t in [-1,1]:
   ramp(612+t*35,368,.15,612+t*35,387,.59,6.12,stone)
   ramp(612+t*49,393,.575,612+t*66,392,.093,5.43,stone)
  fringes.southern_stream()
  # The three western crossings and islands are distinct features of the guide.
  for j,(x,y) in enumerate([(431,112),(425,177),(426,223)]):
   directory(x-23,y-5,'兰桂桥'+str(j+1)+'号',pi*.5)
  for x,y in [(457,121),(450,175),(449,218)]:bench(x,y,-pi/2)
 for j,(x,y,l,w,angle) in enumerate([(431,112,49,6.3,pi/2+.32),(425,177,39,5.2,pi/2+.03),(426,223,38,4.6,pi/2),(548,354,41,4.2,.18),(704,354,42,4.7,.27)]):
  creek.bridge(x,y,l,w,angle,j+1);mark('兰桂桥'+str(j+1)+'号',x,y)
 old(33,(-108,65),(-124,98),.901,1)
 old(34,(309,193),(295,222),.983,1)
 old(35,(309,87),(294,105),1,1.05)
 for t,x,y in [('行政办公楼',-124,98),('美术与设计学院',295,222),('音乐与舞蹈学院',294,105)]:mark(t,x,y)
def labs():
 # Six double-bar volumes with cross-galleries and a pocket court on the west of the teaching tower.
 for j,(x,y,name) in enumerate([(258,469,'4号实验教学楼'),(258,359,'5号实验教学楼'),(345,343,'6号实验教学楼'),(409,374,'实验教学楼东座'),(409,461,'7号实验教学楼南座'),(365,506,'7号实验教学楼北座')]):
  with group(name,'08 实验教学区',.56+j*.036):
   w=55;d=54
   with tr(x,y):
    for s in [-1,1]:
     with tr(0,s*19):academy.academic_bar(w,13.52,13,5+(j%2),j in (0,1) and s<0,1)
     colonnade((s*23,-15),(s*23,15),4,5.1,1)
     tree(s*8,0,5.6,1)
    doorface(0,-25.48,nm=name)
    block(0,0,w+4,d)
    rect(0,0,.042,w+4,d+1,plaz)
    rect(0,0,.066,w-19,d-34,grass)
   mark(name,x,y,w,d)
 with group('东区 · 教学路与门前停车场','08 实验教学区',.102):
  avenue([(207,47),(207,533),(238,552),(614,552),(907,552),(1011,552)],9.4,plant=2)
  for y in (158,282):avenue([(188,y),(404,y)],9.11,plant=2)
  avenue([(212,420),(301,420),(339,424),(443,424)],7.6,plant=1)
  avenue([(299,284),(299,519),(329,549)],9.2,plant=2)
  avenue([(364,283),(365,313),(375,342),(374,401)],7.8,plant=1)
  avenue([(398,283),(438,337),(458,395),(457,513),(450,551)],8.4,plant=1)
  avenue([(457,394),(558,394)],7.14,plant=2)
  avenue([(666,395),(746,395),(749,468),(751,552)],8.32,plant=2)
  avenue([(617,451),(617,563),(617,637)],9.58,plant=1)
  for x in [300,441,544,693,984]:
   lot(x,579,2,29 if x!=441 else 33,0,2.77,.64)
   avenue([(x-36,557),(x-36,588)],4.4,plant=0,z=.077)
  for x in [-1,1]:
   linegrove((617+15*x,542),(617+15*x,600))
  bench(271,155,.04);bench(321,155,-.02)
  directory(284,167,'美术与设计学院');directory(309,138,'音乐与舞蹈学院',pi)
  directory(354,166,'保卫处值班室')
  for s in [-1,1]:linegrove((239,161+s*3),(274,161+s*3),8,5.9)
  path([(210,42),(270,63),(313,54),(356,86),(395,135),(403,216),(417,251)],3.94,.119,walk)



def dorm(x,y,name,w=61,n=6,ang=0,style=1,sign=True):
 d=14.4
 with tr(x,y,0,ang):
  wings.residential(0,0,w,d,n,0,style,detail=1)
  if sign:doorface(0,-d*.5-.81,n,name,style=1 if style%2 else 0)
  for j in [-1,1]:
   # Stair core, solar canopy, rain pipe and small parapet caps.
   x0=j*(w*.5-4.3);ht=3.41*n+.56
   for i in [-1,1]:
    base(x0,i*(d/2+1.09),.083,.24,.25,ht-.2,metal)
    box(j*w*.34,-d*.5-1.07,1.35,1.21,.34,1.78,plaz)
   box(x0,0,ht+2.92,5.94,5.98,.17,slate)
   for k in range(3):box(x0+(k-1)*1.81,0,ht+3.09,1.69,5.69,.155,sblue)
  if sign:
   path([(0,-d/2-1),(0,-d/2-9.2)],4.72,.093,stone)
   path([(-w/2-4.86,-d/2-7.4),(w/2+4.86,-d/2-7.4)],3.63,.087,walk)
   mark(name,x,y,w,d)
def linkrow(x,ys,names,w=60,style=1,ht=6,join=True):
 for k,y in enumerate(ys):
  nm=names[k]
  dorm(x,y,nm,w,ht,style=style,sign=nm!=None)
 if join:
  for cur,nxt in zip(ys,ys[1:]):
   for s in [-1,1]:
    a=x+s*(w/2-5.36)
    colonnade((a,cur-5.85),(a,nxt+5.85),2,4.11,style%2)
def housing():
 assert len(groups)==43
 with group('松园 · 1至14栋、餐厅','09 生活区',.5):
  linkrow(-290,[565,532,499,465],['松园公寓'+str(i)+'栋' for i in range(1,5)],59,0,6,False)
  linkrow(-290,[358,325],['松园公寓5栋','松园公寓6栋'],59,0,6,False)
  linkrow(-212,[574,540,506,472,438,378,345,312],['松园公寓'+str(i)+'栋' for i in range(7,15)],60,0,6,False)
  hall(-292,398,62,48,'松园餐厅',0)
  doorface(-260.73,398,nm='松园餐厅',ang=pi*.5,style=0)
  path([(-261,398),(-250,398)],6.23,.155,stone)
  for x in [-331,-255,-171]:avenue([(x,290),(x,595)],7.8,plant=0,z=.072)
  for y in [298,396,591]:avenue([(-340,y),(-166,y)] if y!=396 else [(-255,y),(-163,y)],7.88,plant=1,z=.078)
  avenue([(-327,373),(-257,373)],5.12,plant=0,z=.103)
  for y in [548,514,480,446,370,341]:linegrove((-321,y),(-264,y),8.9,5.65)
  linegrove((-247,412),(-184,412))
  for s in [-1,1]:bench(-292+12*s,370)
  directory(-256,366,'松园餐厅',pi*.5)
 with group('桂园 · 公寓、餐厅、医务室、师生公寓','09 生活区',.69):
  for x,ys,n0 in [(492,[243,213],1),(506,[178,144,111],3),(567,[271,238,205],6),(658,[282,247,213],9),(735,[247,213],12)]:
   linkrow(x,ys,['桂园公寓'+str(n0+i)+'栋' for i in range(len(ys))],58 if x!=735 else 60,1,8)
  hall(611,138,53.4,62.5,'桂园餐厅',1)
  with tr(611,136):
   box(13,0,13.46,24,5.91,.89,gl)
   label('超市',-15,-29.88,3.42,3.97)
   box(-15,-30,3.93,6.5,1.5,.26,brick)
  for x,y0,y1 in [(458,88,252),(547,86,257),(620,175,299),(696,186,277),(779,151,378)]:
   avenue([(x,y0),(x,y1)],8.15,plant=1,z=.065)
  for pts in [[(452,104),(467,81),(648,81),(667,74)],[(455,257),(540,258),(544,291),(607,297),(628,307),(689,304),(713,269),(771,266)],[(550,181),(772,181),(803,181)],[(476,190),(458,195),(449,254)]]:
   avenue(pts,7.36,plant=1,z=.068)
  for p in [[(460,118),(454,112),(444,112)],[(448,177),(462,177)],[(446,223),(464,223)],[(547,260),(545,335)],[(702,263),(711,297),(712,335)]]:
   path(p,3.75,.176,stone)
  for x in [572,651]:avenue([(x,87),(x,177)],5.8,plant=0,z=.064)
  for j,(x,y,count,w) in enumerate([(690,86,3,58),(751,105,3,44),(809,173,2,45)]):
   a=.734
   for k in range(count):
    u=x+sin(a)*k*31.46;v=y-cos(a)*k*31.46
    name=['桂园公寓'+str(14+k)+'栋','教师公寓','学员公寓'][j]
    dorm(u,v,name,w,8 if j==0 else 7,a,j%2,sign=(j==0 or k==0))
    if j==1 and k==0:
     with tr(u,v,0,a):
      label('校医务室',0,8.57,3.43,5.78,pi,1)
      box(-4,8.66,3.52,1.24,.13,.39,labelred)
      box(-4,8.66,3.52,.38,.135,1.24,labelred)
      mark('校医务室',u-5,v+6)
    if k==0:
     with tr(x,y,0,a):
      for s in [-1,1]:colonnade((s*(w/2-6),-6),(s*(w/2-6),-31.46*(count-1)+5.5),2,4.21)
  dorm(838,133,'学员公寓南楼',44,6,.735,1,False)
  avenue([(651,65),(665,82),(702,112),(746,142),(802,193),(835,217)],8.15,plant=1,z=.069)
  avenue([(665,64),(685,31),(718,-3),(752,12),(832,84),(894,143)],7.71,plant=1,z=.067)
  avenue([(713,112),(766,48)],6.15,plant=0,z=.07)
  avenue([(781,174),(795,155),(825,113),(839,101)],5.64,plant=0,z=.071)
  path([(663,143),(677,149),(705,146),(718,156),(741,155),(762,167)],3.56,.098,walk)
  path([(702,144),(692,123),(691,107)],2.65,.094,walk)
  lot(865,145,2,11,.727,2.67,.61)
  directory(647,90,'桂园餐厅')
  directory(741,142,'校医务室',.711)
  directory(562,316,'兰桂溪')
  for x in (655,679,698):bench(x,157,-.221)
  # Three piers at the east-south entrance and a pedestrian arch.
  with tr(891,153,0,.731):
   for x in [-16,-9,9,16]:
    base(x,0,.06,2.6,3.26,4.65,brick)
    box(x,0,4.81,3.25,3.86,.49,cream)
   for s in [-1,1]:
    box(s*12.5,0,2.54,5.8,.38,1.12,cream)
    for x in range(10,16):box(x*s,0,2.15,.18,.58,3.83,metal)
   label('3号校门（东南）',-12.5,-.41,2.7,4.26,0,1)
  streets.gateblock(891,153,.731,'3号校门（东南）',label,9,False)
  avenue([(838,217),(891,153),(908,126)],11,plant=0,z=.069);mark('东南门',891,153)
 with group('兰园 · 餐厅、公寓、后勤服务与天井体育馆','09 生活区',.77):
  # Ring-shaped sports centre with a real open lightwell through the roof.
  with tr(992,470):
   block(0,0,89,120)
   rect(0,0,.084,100,127,stone)
   for a,b,w,d in [(0,-39,87,40),(0,38,87,42),(-32.2,-1,22.55,37),(25.7,-1,35.7,37)]:
    arts.modern(a,b,.067,w,d,16.74,3,cream,wood,False)
   polygon(np.array([[-45,-60],[45,-60],[45,60],[-45,60]]),18.02,white,1.01,[np.array([[-21,-19],[8,-19],[8,17],[-21,17]])])
   for s in [-1,1]:
    base(s*44.9,0,.12,1.14,119,17.76,brick)
    for y in np.arange(-57,58,4.82):
     box(s*45.48,y,8.61,.47,1.42,16.89,cream)
    box(0,s*59.95,17.71,89,.47,.55,metal)
   box(-6.51,-1,.12,26,34,.124,grass)
   for x in [-15,1]:tree(x,0,6.32,0)
   doorface(0,-59.75,nm='体育馆')
   for t in range(9):box(46.6+t*1.04,0,2.52-.265*t,1.17,88,4.95-.53*t,slate)
   mark('兰园体育馆',992,470,90,120)
  linkrow(1038,[398,365],['兰园公寓1栋',None],81,1,8)
  linkrow(978,[333,301],['兰园公寓2栋',None],81,1,8)
  hall(868,296,65,48,'兰园餐厅',2)
  rect(816,295,.045,39,64,plaz)
  for s in [-1,1]:
   for x in range(5):bench(798+7*x,295+25*s,pi if s<0 else 0)
  with tr(914,235):
   arts.modern(0,0,.043,33,25,19,5,cream,gl,False)
   doorface(0,-12.74,nm='3号后勤服务用房')
   for s in [-1,1]:
    with tr(s*28,0):wings.residential(0,0,27,11.4,4,0,1,1)
    with tr(s*49,8,0,s*.81):wings.residential(0,0,26,11.4,4,0,1,1)
   mark('3号后勤服务用房',914,235)
  for pts in [[(779,163),(791,212),(791,345),(785,381),(770,417),(750,452)],[(792,345),(922,345),(925,545)],[(789,269),(972,269),(1057,320),(1112,363)],[(798,406),(913,406),(922,404),(1087,410)],[(907,345),(975,345),(986,369),(985,406)]]:
   avenue(pts,8.54,plant=1,z=.071)
  path([(771,422),(788,499),(883,514),(910,549)],4,.145,walk)
  for x,txt in [(883,'兰园餐厅'),(1012,'兰园公寓')]:directory(x,265 if x==883 else 356,txt)
  directory(927,414,'体育馆')
  for x in (933,1080):linegrove((x,545),(x+46,545),7,6.05)
  for x in [946,1013,1054]:lot(x,570,2,17,0,2.61,.67)



def ringblock(x,y,w,d,name):
 with tr(x,y):
  block(0,0,w,d)
  rect(0,0,.06,w+4,d+4,plaz)
  rect(0,0,.1,w-15.2,d-16,grass)
  for i in [-1,1]:
   with tr(0,i*(d/2-4.88)):academy.academic_bar(w-1,10.36,13,4,False,1)
   with tr(i*(w*.5-4.41),0,0,pi/2):academy.academic_bar(d-17,9.38,5,4,False,1)
   tree(i*6,0,6.21,2)
  polygon(np.array([[-w/2,-d/2],[w/2,-d/2],[w/2,d/2],[-w/2,d/2]]),18.91,slate,.78,[np.array([[-w*.235,-d*.17],[w*.235,-d*.17],[w*.235,d*.17],[-w*.235,d*.17]])])
  doorface(0,-d/2-.03,nm=name)
  mark(name,x,y,w,d)
def west():
 assert len(groups)==46
 with group('柳园 · 六组公寓与餐厅','09 生活区',.838):
  for j,(x,y,ys) in enumerate([(-481,232,[244,212]),(-418,232,[251,219]),(-419,170,[188,157]),(-419,81,[98,66]),(-478,57,[75,42]),(-417,12,[27,-4])]):
   linkrow(x,ys,[None,'柳园公寓'+str(j+1)+'栋'],49,0,6)
  dorm(-481,174,'',50,6,style=0,sign=False)
  dorm(-481,8,'',48,6,style=0,sign=False)
  hall(-479,123,46,37,'柳园餐厅',1)
  directory(-503,95,'柳园餐厅',-pi*.5)
  for x in [-519,-450,-385]:
   if x!=-450:avenue([(x,-18),(x,275)],7.12,plant=1)
   else:avenue([(x,-15),(x,154),(x,279)],5.67,plant=0)
  avenue([(-525,146),(-448,146),(-390,138)],5.67,plant=0)
  avenue([(-514,97),(-449,97),(-443,118),(-382,118)],5.8,plant=0)
  linegrove((-513,-10),(-513,274),8,6.04)
  for s in [-1,1]:bench(-481+s*9,101)
 with group('西区 · 产学研用房与架空长廊','08 实验教学区',.79):
  ringblock(-750,226,63,46,'1号产学研用房')
  for x,j in [(-668,2),(-602,3)]:
   with tr(x,222):
    for i in [-1,1]:
     wings.residential(0,i*15.41,54,12.42,4,0,2,1)
     colonnade((i*22,-12),(i*22,12),1,4.47)
    nm=str(j)+'号产学研用房'
    doorface(0,-22.34,nm=nm)
    mark(nm,x,222)
  for k,y in enumerate([150,83,17]):
   ringblock(-650,y,60,42,'4号产学研用房' if k==1 else ('北院' if k==0 else '南院'))
  ringblock(-554,150,49,41,'东院')
  with tr(-552,7):
   academy.academic_bar(51,15.74,11,4,True,1)
   doorface(0,-8.21,nm='5号产学研用房')
   mark('5号产学研用房',-552,7)
  colonnade((-614,14),(-614,148),3,7.26,1)
  for y in [15,84,148]:colonnade((-627,y),(-612,y),2,5.7)
  colonnade((-614,146),(-568,146),2,6.1,1)
  rect(-566,78,.107,71,99,stone)
  for i in (-1,1):
   for j in range(3):
    x=-566+i*19;y=47+j*29
    polygon(rounded(x,y,7.1,7.1,.7),.319,plaz,.22)
    polygon(rounded(x,y,6.6,6.6,.31),.382,juniper,.11)
    tree(x,y,7.82,1,.38)
    bench(x,y-4.16)
  directory(-538,19,'产学研用房')
  directory(-509,146,'西环东路',pi*.5)
  directory(-706,270,'西环北路',pi)
  directory(-483,-11,'西环南路')
  directory(-820,61,'西环西路',pi*.5)
  for pts in [[(-822,-29),(-822,265),(-362,265)],[(-819,-23),(-367,-23)],[(-695,-26),(-695,198),(-537,198)],[(-532,-57),(-532,-27),(-519,-16)],[(-819,199),(-694,199)],[(-696,175),(-515,175)],[(-557,183),(-557,263)]]:
   avenue(pts,8.45,plant=0,z=.042)
  for x in [-830,-688,-607,-380]:linegrove((x,-12),(x,170),7.8)
  linegrove((-809,266),(-382,266),8.2,7.5)
  for x,y,nm,ang in [(-540,-27,'西南校区入口',.0),(-382,267,'西北校门',pi),(-342,277,'西校门',1.571)]:
   directory(x,y,nm,ang);mark(nm,x,y)
  for s in [-1,1]: 
   base(-532+s*9,-32,0,2.66,2.81,5.17,brick)
   box(-532+s*9,-32,5.27,3.18,3.31,.48,stone)
  streets.gateblock(-532,-32,0,'西南校区入口',label,9,False)
  streets.gateblock(-384,265,pi*.5,'西北校门',label,6.78)
  streets.gateblock(-339,275,-pi*.5,'西校门',label,6.77)
  avenue([(-363,275),(-340,275),(-311,275),(-299,283)],7.6,plant=0,z=.081)
  lot(-472,-17.8,1,16,0,2.69,.62)
  directory(-808,5,'西区田径场',pi/2)
def roadbridges():
 for x,y,l,w,a in [(440,258,48.,9.7,-1.44),(769,387,52,10.5,.3),(909,552,35,11.4,-pi/2),(316,-21.1,101,25.74,-1.496)]:
  with group('兰桂溪 · 校道桥','04 溪畔',.054),tr(x,y,0,a):
   base(0,0,.031,w+2.51,l,.255,plaz)
   box(0,0,.304,w,l,.046,road)
   for j in [-1,1]:
    ramp(0,j*l*.5,.322,0,j*(l*.5+3.4),.065,w+1.88,plaz)
    box(j*(w*.5-.3),0,.341,.135,l,.02,white)
    box(j*(w*.5+.56),0,.439,.91,l,.28,cream)
    for z in [.845,1.48]:box(j*(w*.5+.66),0,z,.112,l,.115,metal)
    for i,yy in enumerate(np.linspace(-l*.5+.56,l*.5-.56,int(l/2))):
     box(j*(w*.5+.66),yy,1,.213,.21,1.32,stone)
     if i%4==0:cyl(j*(w*.5+.66),yy,1.6,.15,.264,led,6);light(j*(w*.5+.66),yy,1.78,.26)
def finishmap():
 assert len(groups)==48
 fringes.landscape(SRC,raw)
 for i in [49,50]:old(i)
 roadbridges()
 for i in range(55,62):old(i)
 for i in range(62,64):old(i,(0,0),(0,39))
 assert len(groups)==64
 # Remove all procedural trees from asphalt, building floors, soccer fields and walls.
 # Retain the original distant hills; the playable area gets a seeded street tree and landscape pass.
 fac=2;H=1950;W=4780
 cover=np.zeros((H,W),'uint8');forbid=cover.copy()
 def px(p):return np.rint((np.array(p)+[1040,165])*fac).astype('i4')
 for i,g in enumerate(groups):
  if i in (0,48,49,50) or i>54:continue
  with np.load(MD/g['file'])as npz:q,m=npz['q'],npz['m']
  hi=q.max(1);lo=q.min(1);size=(hi[:,0]-lo[:,0])*(hi[:,1]-lo[:,1])
  mask=(lo[:,2]<.66)&(size>1.12)&(m!=grass)&(m!=juniper)&(m!=spring)
  for p in px(q[mask,:,:2]):cv2.fillConvexPoly(cover,p,255)
  mask=(lo[:,2]>2.42)&(hi[:,2]>4.1)&(size>14.1)
  for p in px(q[mask,:,:2]):cv2.fillConvexPoly(forbid,p,255)
 for x,y,w,d in [(-265,74,106,186),(-758,73,98,180),(1083,490,91,173),(-259,235,96,58),(0,435,106,73),(-123,99,65,48)]:
  cv2.rectangle(forbid,px((x-w/2,y-d/2)),px((x+w/2,y+d/2)),255,-1)
 for a in footprints:
  if np.ptp(np.array(a)[:,1])<300:cv2.fillConvexPoly(cover,px(a),255)
 # Leave clear sight lines along paved axes, door approaches, challenge routes and between the two plazas.
 for points in [[(-31,-23),(30,-23),(31,133),(-31,133)], [(-13,357),(13,357),(12,401),(-12,401)],[(560,375),(665,375),(657,428),(564,428)],[(596,418),(634,418),(634,592),(596,592)],[(462,306),(516,290),(683,302),(726,330),(663,371),(487,368)],[(259,115),(343,115),(343,167),(259,167)]]:
  cv2.fillPoly(cover,[px(points)],255)
 # Preserve the full walking width of the five bridges, including access ramps.
 clear=np.zeros_like(cover)
 for x,y,span,ang in [(431,112,49,pi/2+.32),(425,177,39,pi/2+.03),(426,223,38,pi/2),(548,354,41,.18),(704,354,42,.27),(440,258,48.,-1.44),(769,387,52,.3),(909,552,35,-pi/2)]:
  d=np.array([-sin(ang),cos(ang)])*(span/2+3.1)
  cv2.line(clear,px(np.array([x,y])-d),px(np.array([x,y])+d),255,int(fac*(11.4 if x<435 or x in (548,704) else 15.6)))
 for name,k,ratio,p in boards:
  c=np.mean(p,axis=0);lo=((-np.array(p[0]))+np.array(p[1]))[:2];fwd=unit(np.array([lo[1],-lo[0]]))
  cv2.line(clear,px(c[:2]-fwd),px(c[:2]+10*fwd),255,round(fac*7.9))
 for x in [-38.5,38.5]:
  cv2.line(clear,px((x,118)),px((x,379)),255,12)
 cv2.line(clear,px((-43,372)),px((44,372)),255,12)
 for x,y,r in [(-758,73,9),(1083,490,9),(617,577,19),(295,148,20),(0,377,15)]:
  cv2.circle(clear,px((x,y)),int(r*fac),255,-1)
 cover|=clear
 keep=trees[:];trees.clear()
 for row in keep:
  x,y,z,h,k,a,b,r=row;u,v=px((x,y))
  if not(0<=u<W and 0<=v<H):continue
  if clear[v,u]:continue
  if h>2.12 and (forbid[v,u] or (abs(x)<32 and y<128) or (abs(x)<15 and 354<y<401)):continue
  if h>2.12 and z<.12 and cover[v,u] and not (y>147 and abs(x)<34):continue
  trees.append(row);cv2.circle(cover,(u,v),int((h*.185+1.31)*fac),255,-1)
 mask=cv2.dilate(cover|forbid,np.ones((8,8),'u1'))
 kernal=Polygon([(-846,-45),(-842,280),(-352,281),(-350,607),(1142,606),(1140,361),(735,-36),(633,8),(450,1),(0,-31),(-253,-46)])
 gen=np.random.default_rng(70254)
 pts=gen.uniform([-850,-60],[1162,615],(132000,2));pts=pts[shapely.contains_xy(kernal,pts[:,0],pts[:,1])]
 for x,y in pts:
  u,v=px((x,y))
  if mask[v,u]:continue
  if abs(x)<52 or (120<y<285 and -195<x<180) or (321<y<474 and 420<x<900):
   if random.random()<.78:continue
  ht=random.uniform(4.75,9.73);tree(x,y,ht,random.choice([0,0,1,1,1,2]),.02,random.uniform(.91,1.26))
  cv2.circle(mask,(u,v),int(fac*(2.69+ht*.371)),255,-1)
 # Fill the forest outside the cadastral outline and leave the roads open.
 exclusion=Polygon([(-885,-88),(-875,325),(-403,324),(-401,668),(1202,673),(1209,330),(762,-88),(661,-29),(23,-83)])
 fringes.groves(raw,exclusion)
 print('District coverage',len(record),'locations',len(boards),'plaques',len(carspots),'parking stalls occupied')
 (MD/'survey.json').write_text(json.dumps(dict(labels=boards,locations=record,parked=carspots),ensure_ascii=False),encoding='utf8')
 save()
def signs():
 # One atlas, rendered as actual 3D entrance plates and freestanding metal direction signs.
 from PIL import Image,ImageFont,ImageDraw
 atlas=Image.new('RGB',(4096,4096),'#253e45')
 data=json.loads((MD/'survey.json').read_text(encoding='utf8'))
 assert len(data['labels'])<=256
 for k,(name,kind,aspect,_) in enumerate(data['labels']):
  w=round(186*aspect);h=186
  bg=['#113e43','#963a2d','#284658','#163e59'][kind%4]
  tile=Image.new('RGB',(w,h),bg);d=ImageDraw.Draw(tile)
  d.rounded_rectangle((10,9,w-10,h-9),radius=8,outline='#dcbe81',width=3)
  sz=int(min(.58*h,.814*w/len(name)))
  ft=ImageFont.truetype('C:/Windows/Fonts/msyhbd.ttc',sz)
  d.text((w/2,h*.482),name,fill='#fff3d4',font=ft,anchor='mm',stroke_width=1)
  atlas.paste(tile.resize((512,128),Image.Resampling.LANCZOS),(k%8*512,k//8*128))
 atlas.save(ROOT.parent/'game/data/campus-signs.png',compress_level=8)
if __name__=='__main__':
 center();athletics();waterfront();labs();housing();west();finishmap();signs()

