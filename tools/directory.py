"""Build the playable district directory from geometric anchors and front-facing signs."""
from pathlib import Path
import numpy as np,json
base=Path(__file__).resolve().parents[1]
data=json.loads((base/'build/survey/survey.json').read_text('utf-8'))
loc=data['locations']
assert len(loc)==100 and loc[24][0]=='3号实验教学楼'
loc.extend([[name,x,y,0,0] for name,x,y in [('体育与健康学院',-208,184),('保卫处值班室',354,166),('超市',596,106),('主场东侧球场',-199,100),('主场北侧球场',-263,179),('西区网球场',-758,182),('兰园球场',813,475),('兰园北球场',810,551),('桂园网球场',547,50),('桂园篮球场',632,46)]])
groups=[
 [0,14,1,2,8,32,4,5,6,7,10,11,12,13,15,16,17,18],
 [20,21,100,103,104,55,*range(41,55)],
 [22,105,88,*range(82,88),*range(89,100)],
 [33,34,101,*range(35,41)],
 [24,25,26,19,27,28,29,30,31],
 [69,102,74,108,109,*range(56,69),70,71,72,73,75],
 [77,23,80,78,79,81,106,107,76]]
types=['中轴教学区','松园与主场','西区与柳园','艺苑与实验楼','兰桂溪畔','桂园','兰园']
assert set(sum(groups,[]))==set(range(110))-{3,9}
# Known approaches override plaque-derived positions. All are checked at run time against floor, ceiling, walls, water and vehicles.
manual={
 0:(-3,-11.6,0,3),1:(0,374,0,407),14:(0,56,0,85),15:(0,578,0,588),19:(617,561,617,581),
 20:(-265,40,-265,94),21:(-257,194,-259,204),22:(-758,49,-758,94),23:(1083,456,1083,512),
 24:(612,391,612,419),25:(530,397,530,423),26:(693,397,693,423),
 27:(405,105,431,112),28:(408,176,425,177),29:(406,223,426,223),30:(551,332,548,354),31:(710,333,704,354),
 32:(-124,59,-124,69),33:(295,161,295,213),34:(294,153,294,103),
 55:(-250,398,-260,398),89:(-743,197,-750,201),74:(741,116,746,111),76:(874,172,891,153),77:(992,400,992,422),
 97:(-532,-14,-532,-32),98:(-405,265,-384,265),99:(-320,275,-339,275),
 100:(-211,193,-206,181),101:(350,158,356,166),102:(596,95,596,106),
 103:(-199,66,-199,100),104:(-263,192,-263,179),105:(-758,195,-758,182),
 106:(813,455,813,475),107:(821,517,815,539),108:(547,66,547,50),109:(632,66,632,46)
}
names={19:'东门（东北）',0:'1号校门（南）',76:'3号校门（东南）',21:'体育馆（主场）',92:'产学研北院',94:'产学研南院',95:'产学研东院'}
out=['#pragma once','// Derived from survey.json. Positions are metres, +Y points from the main gate to the library.',
     'struct Landmark {int area;const char*name;P2 center,entry,lookAt;};',
     'static const char* districts[]={'+','.join('"'+a+'"' for a in types)+'};',
     'constexpr int DISTRICT_COUNT='+str(len(groups))+';',
     'static constexpr Landmark places[]={']
for k,ids in enumerate(groups):
 for i in ids:
  nm,x,y,w,d=loc[i]
  markers=[]
  for title,style,ratio,corners in data['labels']:
   if title==nm:
    p=np.array(corners)
    mid=p.mean(axis=0);u=p[1]-p[0];front=np.array([u[1],-u[0]])/np.linalg.norm(u[:2])
    markers.append((abs(mid[2]-4.67),mid[:2],front))
  if i in manual:
   ax,ay,tx,ty=manual[i]
  elif markers:
   _,target,forward=min(markers,key=lambda a:a[0]);tx,ty=target;ax,ay=target+forward*(6.2 if '公寓'in nm else 9.13)
  else:ax=x;ay=y-max(12,d/2+7);tx,ty=x,y
  if i in (2,8):y=198.
  nm=names.get(i,nm)
  out.append(' {%d,"%s",{%.2ff,%.2ff},{%.2ff,%.2ff},{%.2ff,%.2ff}},'%(k,nm,x,y,ax,ay,tx,ty))
out+=['};','constexpr int PLACE_COUNT=sizeof(places)/sizeof(Landmark);','']
(base/'code/places.hpp').write_text('\n'.join(out),'utf8')
print(sum(map(len,groups)),'destinations in',len(groups),'districts')

