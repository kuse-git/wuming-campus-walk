from geom import *
from PIL import Image,ImageDraw,ImageFont
import cv2
@lru_cache(None)
def glyph(txt,font='msyhbd.ttc',vertical=False,space=1.28):
 if txt in ['校牌','校徽','校训']:
  p=SOURCES/'refs'/('l%d.jpg'%({'校牌':10,'校徽':11,'校训':12}[txt]))
  f=np.array(Image.open(p).convert('RGB'))[:,:,1]
  a=np.pad(255-f,4)
  if vertical and txt=='校牌':
   img=np.zeros((6*86,86),np.uint8)
   for j,l in enumerate([64,136,202,271,348,416]):
    img[j*86:j*86+83,9:77]=a[9:92,l:l+68]
   a=img
  a=cv2.resize(a,None,fx=4,fy=4,interpolation=cv2.INTER_CUBIC)
 else:
  n=220;ft=ImageFont.truetype('C:/Windows/Fonts/'+font,n)
  if font[0:3] in ['ari','geo','tim','bah']:
   x,y,w,h=ft.getbbox(txt)
   img=Image.new('L',(w-x+12,h-y+12),0);d=ImageDraw.Draw(img)
   d.text((6-x,6-y),txt,font=ft,fill=255)
  else:
   l=int(n*(1+space*(len(txt)-1)))+20
   img=Image.new('L',(n+20,l) if vertical else (l,n+20),0);d=ImageDraw.Draw(img)
   for j,c in enumerate(txt):
    x,y,w,h=ft.getbbox(c);tx=(n+20-x-w)*.5;ty=(n+20-y-h)*.5
    d.text((tx+(0 if vertical else j*n*space),ty+(j*n*space if vertical else 0)),c,font=ft,fill=255)
  a=np.asarray(img)
 v=(a>118).astype(np.uint8)
 y,x=np.where(v);xm,ym=(x.max()+x.min())/2,(y.max()+y.min())/2;s=y.max()-y.min()
 cs,hr=cv2.findContours(v,cv2.RETR_CCOMP,cv2.CHAIN_APPROX_SIMPLE)
 loops=[]
 def cv(c):
  t=cv2.approxPolyDP(c,1.1 if txt!='校徽' else 1.65,True).reshape(-1,2).astype(float)
  return (t-[xm,ym])*[1,-1]/s
 for i,t in enumerate(cs):
  if hr[0,i,3]!=-1 or abs(cv2.contourArea(t))<9:continue
  p=cv(t)
  if len(p)<3: continue
  holes=[];a=hr[0,i,2]
  while a>=0:
   h=cv(cs[a]);a=hr[0,a,0]
   if len(h)>2:holes.append(h)
  loops.append((p,holes))
 return loops,(x.max()-x.min())/s
def text3(txt,x,y,z,h,m,d=.05,font='msyhbd.ttc',vertical=False,space=1.28,width=None,horiz=False):
 loops,aspect=glyph(txt,font,vertical,space)
 s=np.array([width/aspect if width else h,h])
 for p,holes in loops:
  if horiz:polygon(p*s+[x,y],z,m,d,[f*s+[x,y] for f in holes])
  else:wall(p*s+[x,z],y,d,m,[f*s+[x,z] for f in holes])

