"""Outer green belts reconstructed from the supplied map. Source imagery isn't shipped."""
from geom import *
from scipy.interpolate import CubicSpline
import cv2,shapely
import shapely.geometry as sg
sys.path.insert(0,str(ROOT.parent/'tools'))
import perspective as view
south=[[-84,-402],[-54,-373],[-27,-371],[-5,-367],[25,-338],[56,-298],[48,-274],[-7,-226],[6,-187],[32,-142],[71,-94],[132,-74],[235,-68],[260,-66],[270,-60],[269,-34]]
north=[[897,801],[903,843],[926,882],[961,949],[1005,1010],[1049,1112],[1088,1163]]
routes=[
 [(-1730,-148),(-1200,-79),(-858,-59)],[(-363,635),(-367,1740)],[(1172,636),(1619,1037)],[(1172,636),(2200,640)],
 [(744,-49),(906,-185),(1492,-679)],[(-865,291),(-1466,301),(-2452,503)],[(-1479,-680),(820,-713),(1675,-692)],
 [(617,636),(617,1370)],[(183,634),(165,1761)],[(744,-49),(721,-66),(668,-79),(659,-103),(660,-920)],
 [(668,-79),(854,-78),(954,-56),(1235,-43),(1722,-54)],
 [(1174,370),(1385,358),(1755,355)],[(183,-32),(183,-42)]]
def trace(points,n):
 a=np.array(points);d=np.r_[0,np.cumsum(np.linalg.norm(np.diff(a,axis=0),axis=1))]
 return CubicSpline(d,a)(np.linspace(0,d[-1],n))
def southern_stream():
 # A narrow tributary curling south from the fourth road bridge. Keep road decks higher.
 mid=trace(south,172)
 dy=unit(np.gradient(mid,axis=0));normal=np.c_[-dy[:,1],dy[:,0]]
 wid=(5.1+.63*np.sin(np.arange(len(mid))*.42)+1.45*np.sin(np.arange(len(mid))*.051))[:,None]
 shores=[mid+s*normal*wid for s in [-1,1]]
 polygon(np.vstack((shores[0],shores[1][::-1])),.013,water)
 for s,r in zip([-1,1],shores):
  outer=r+1.75*s*normal
  for i in range(len(r)-1):
   quad((*r[i],.022),(*r[i+1],.022),(*outer[i+1],.062),(*outer[i],.062),grass)
def landscape(src,raw):
 # Near campus the plate shows open grass and woods, with the fields much further away.
 with group('武鸣 · 外围林带与道路','10 远景',0,'backdrop'):
  with np.load(src/raw['groups'][48]['file'])as f:
   q=f['q'];m=f['m'];p=q.mean(1)
   take=(np.maximum(abs(p[:,0]-150)/1415,abs(p[:,1]-230)/1000)>1)&np.isin(m,[57,58,59,23])
   faces(q[take],m[take])
  for path0 in routes:
   path(path0,27.25,-.02,top);path(path0,22.88,.039,road);path(path0,.37,.044,yellow)
   for a,b in zip(path0,path0[1:]):
    a,b=np.array(a),np.array(b);u=unit(b-a);n=np.array([-u[1],u[0]])
    for s in [-1,1]:
     line(a+n*10.75*s,b+n*10.75*s,.19,.054,white)
     for t in np.arange(0,np.linalg.norm(b-a)-3,11.7):
      line(a+n*s*5.35+u*t,a+n*s*5.35+u*(t+3),.17,.056,white)
  mid=trace(north,100)
  path(mid,11.8,.015,water)
def groves(raw,outline):
 old=np.array(raw['trees']);far=np.maximum(abs(old[:,0]-150)/1460,abs(old[:,1]-230)/950)>1
 trees.extend(old[far].tolist())
 rng=np.random.default_rng(6793)
 # The darkest, green-dominant portions of the rectified plan determine the forest envelope.
 # Jitter a grid inside it, leaving gaps for the roads and waterways.
 p=Path.home()/'Downloads'/'Image_1695803600983.jpg'
 cache=ROOT/'tree-belt.npz'
 if p.is_file():
  x,y=np.mgrid[-1320:1615:7.48,-727:1192:7.48]
  xy=np.c_[x.ravel(),y.ravel()]+rng.uniform(-2.24,2.24,(x.size,2))
  u=view.project(*xy.T,5.2)
  im=cv2.imdecode(np.fromfile(p,np.uint8),cv2.IMREAD_COLOR|cv2.IMREAD_IGNORE_ORIENTATION)
  x0,y0=np.round(u*im.shape[1]/2050.).astype(int).T
  valid=(x0>45)&(y0>39)&(x0<im.shape[1]-46)&(y0<im.shape[0]-40)
  blue,green,red=cv2.blur(im,(27,27))[y0.clip(0,im.shape[0]-1),x0.clip(0,im.shape[1]-1)].astype(float).T
  wood=(green>1.17*red)&(green>blue*.91)&(green<131+.18*blue)&(red<96)
  pattern=np.sin(xy[:,0]*.015+np.sin(.035*xy[:,1]))+np.cos(xy[:,1]*.023+xy[:,0]*.019)
  region=np.where(valid,wood|((blue>75)&(green>red*1.2)&(green<154)&(pattern>-.37)),pattern>.06)
  density=rng.random(len(region))
  chosen=xy[(region&(density>.074))|(~region&(density<.014))];np.savez_compressed(cache,xy=chosen.astype('f'))
 else:chosen=np.load(cache)['xy']
 xy=chosen.astype('f')
 corridors=shapely.union_all([sg.LineString(a).buffer(16.73)for a in routes]+[outline,sg.LineString(south).buffer(7.85),sg.LineString(north).buffer(8.1),sg.LineString([(886,635),(880,721),(897,801)]).buffer(8.57)])
 shapely.prepare(corridors)
 xy=xy[~shapely.contains_xy(corridors,*xy.T)]
 rng=np.random.default_rng(6175)
 idx=rng.choice([0,0,0,1,1,2],len(xy))
 heights=rng.uniform(7.9,13.97,len(xy))
 widths=rng.uniform(1.,1.37,len(xy))
 trees.extend(np.c_[xy,np.full(len(xy),-.06),heights,idx,widths,rng.random(len(xy))*6.28,rng.random(len(xy))].tolist())
 for row in routes:
  for a,b in zip(row,row[1:]):
   a,b=np.asarray(a),np.asarray(b);u=unit(b-a);n=np.array([-u[1],u[0]])
   for s in [-1,1]:
    for t in np.arange(18,np.linalg.norm(b-a)-16,14.82):
     pt=a+u*t+n*s*15.67
     if (abs(pt[0]-150)<1460 and abs(pt[1]-230)<950 and not outline.contains(sg.Point(pt))):
      tree(*pt,rng.uniform(5.68,9.75),0)

