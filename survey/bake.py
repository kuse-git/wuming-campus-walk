import json, cv2, numpy as np, moderngl as mg
from geom import MD
def bake(md=MD):
 c=mg.create_standalone_context(require=430)
 d=json.loads((md/'layout.json').read_text(encoding='utf8'))
 scale=2.5
 W,H=6144,2432
 X,Y=-995.,-221.
 def screen(x,y):
  return int((x-X)*scale),int((y-Y)*scale)
 def splat(map,x,y,rad,amp):
  i,j=screen(x,y)
  size=int(rad*1.54*scale)+1
  if not (size+2<i<W-size-2 and size+2<j<H-size-2):return
  xx=np.arange(-size,size+1,dtype=np.float32)
  r=(xx**2+xx[:,None]**2)/(rad*scale)**2
  a=np.maximum(0,(1.-r*.44))**3/(1.+r*2.49)
  map[j-size:j+size+1,i-size:i+size+1]+=amp*a
 tex=c.texture((W,H),1,dtype='f4');fb=c.framebuffer([tex],c.depth_renderbuffer((W,H)))
 fb.use();fb.clear()
 c.enable(mg.DEPTH_TEST)
 p=c.program(vertex_shader='''#version 430
 in vec3 position;
 uniform vec4 setup;
 out float H;
 void main(){
  H=position.z;
  gl_Position=vec4((position.xy-setup.xy)/setup.zw*2.-1.,.98-H*.02,1.);
 }''',fragment_shader='''#version 430
 in float H;
 out float height;
 void main(){height=max(.0,H);}
 ''')
 p['setup'].value=(X,Y,W/scale,H/scale)
 for g in d['groups']:
  if g['typ'] not in ['regular']:continue
  with np.load(md/g['file']) as a:q=a['q']
  vbo=c.buffer(np.ascontiguousarray(q[:,[0,1,2,2,3,0],:]))
  vao=c.vertex_array(p,[(vbo,'3f','position')])
  vao.render(mg.TRIANGLES);vao.release();vbo.release()
 h=np.frombuffer(fb.read(components=1,dtype='f4'),np.float32).reshape(H,W).copy()
 area=(h>2.1).astype('uint8')*255
 trig=np.zeros((H,W),np.float32)
 illumination=trig.copy()
 for x,y,z,r,k in d['lights']:
  if k==0:
   splat(illumination,x,y,4+z*1.33,.18+r*.65)
  if k==1:splat(illumination,x,y,4.0,.44*r)
  if k==2:splat(illumination,x,y,58.,.91)
 for xp,yp,size,amp in [[0,92,43,.21],[0,380,34,.19],[297,144,21,.45],[611,390,40,.44],[-264,74,69,.47],[0,1,27,.27],[-23,-5,16,.61],[23,-5,16,.61],[0,-23,13,.69],[0,45,41,.15],[298,226,31,.16],[620,574,29,.43],[620,506,23,.29]]:
  splat(illumination,xp,yp,size,amp)
 for x,y,z,h0,k,w,rot,r in d['trees']:
  cx,cy=screen(x,y)
  if -12<cx<W+12 and -12<cy<H+12:
   cv2.circle(trig,(cx,cy),max(1,int(h0*w*.39*scale)),1.,-1)
 hg=np.clip(h/3.6,0,1)
 cov=np.maximum(hg,trig*.57)
 blur=np.zeros_like(hg)
 for i,w in [(1.7,.48),(4,.51),(9.,.671),(24,.52),(55.,.24)]:
  ds=1 if i<10 else (4 if i<30 else 8)
  t=cv2.resize(cov,(W//ds,H//ds),interpolation=cv2.INTER_AREA) if ds>1 else cov
  g=cv2.GaussianBlur(t,(0,0),i/ds)
  blur+=w*(cv2.resize(g,(W,H)) if ds>1 else g)
 blur=np.maximum(blur-1.5*hg,0.)
 ao=np.exp(-blur*.93)
 area=cv2.resize(area,(W//3,H//3),interpolation=cv2.INTER_AREA)
 wallpool=cv2.resize(cv2.GaussianBlur(area,(0,0),11.),(W,H))/255.
 illumination=np.minimum(illumination+.71*wallpool,1.7)
 out=np.stack((ao,illumination*.55,np.minimum(1,h/89.)),2)
 ok,encoded=cv2.imencode('.png',np.uint8(out[:,:,::-1]*255))
 if not ok:raise RuntimeError('Failed to encode the lightmap')
 (md/'bake.png').write_bytes(encoded.tobytes())
 (md/'bake.json').write_text(json.dumps([X,Y,W/scale,H/scale]),encoding='utf8')
 print('Lightmap',W,H,round(float(illumination.mean()),3),flush=True)
if __name__=='__main__':bake()
