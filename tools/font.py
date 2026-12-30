"""Bake cropped glyphs for the game's HD interface, without distributing TTFs."""
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
from fontTools.ttLib import TTFont
import re,math,subprocess,os,urllib.parse,concurrent.futures as fut,hashlib
root=Path(__file__).resolve().parents[1]
out=root/'game'/'data'
cache=root/'vendor'/'fonts'
cache.mkdir(exist_ok=True)
title='南师漫游武鸣校区'
ascii=''.join(chr(i) for i in range(32,127))
code=''.join(p.read_text(encoding='utf-8') for p in sorted((root/'code').glob('*')) if p.suffix in ('.hpp','.cpp'))
charset=ascii+''.join(sorted(set(c for c in code+title+'一二三四五六七八九十零上下左右返回选中  ·，。！？、（）×℃…—　' if ord(c)>127 and c not in '\ufeff')))
tasks=[]
def curl(url):
 a=subprocess.run(['curl.exe','-fsSL','--connect-timeout','9','--max-time','25','--retry','1',url],capture_output=True,check=True)
 return a.stdout
def getfont(tag,string):
 family=['Noto+Sans+SC:wght@500','Noto+Sans+SC:wght@700','Barlow:wght@700','Ma+Shan+Zheng'][tag]
 name='f'+str(tag)+'_'+hashlib.sha256(string.encode()).hexdigest()[:16]+'.ttf'
 dest=cache/name
 if dest.is_file():return dest
 u='https://fonts.googleapis.com/css2?family='+family+'&text='+urllib.parse.quote(string,safe='')
 css=curl(u).decode()
 a=re.search(r'url\((https://fonts\.gstatic\.com/[^)]+)\)',css)
 if a is None:raise Exception('font CSS '+family)
 blob=curl(a[1]);dest.write_bytes(blob)
 return dest
def find(tag,chars):
 bychar={}
 for p in sorted(cache.glob(f'f{tag}_*.ttf')):
  try:
   font=TTFont(p);codes=font.getBestCmap();bychar.update({chr(c):p for c in codes});font.close()
  except:continue
 need=''.join(c for c in chars if c not in bychar)
 for j in range(0,len(need),150):tasks.append((tag,need[j:j+150]))
 return bychar
sets=[charset,charset,ascii,title]
for i,string in enumerate(sets):find(i,string)
print('raster font',len(charset),'symbols',len(tasks),'subsets',flush=True)
def acquire(task):
 try:return getfont(*task)
 except Exception as e:print('Unable to cache group',task[0],str(e)[:105]);return None
if tasks:
 with fut.ThreadPoolExecutor(6)as pool:list(pool.map(acquire,list(tasks)))
sizes=[48,48,64,192]
w=2048;h=4096;x=y=8;row=0
a=Image.new('L',(w,h),0);draw=ImageDraw.Draw(a)
lines=[];fonts={};fallback=set()
for tag,letters in enumerate(sets):
 mapping=find(tag,letters)
 for c in letters:
  p=mapping.get(c)
  if p is None:
   fallback.add((tag,c));p=Path('C:/Windows/Fonts')/['msyh.ttc','msyhbd.ttc','arialbd.ttf','simkai.ttf'][tag]
  if (tag,p)not in fonts:fonts[tag,p]=ImageFont.truetype(str(p),sizes[tag])
  f=fonts[tag,p]
  left,top,right,bottom=f.getbbox(c,anchor='ls')
  if c==' ':left=top=0;right=bottom=1
  sw=right-left;sh=bottom-top
  if x+sw+9>w:y+=row+11;x=8;row=0
  row=max(sh,row)
  draw.text((x-left,y-top),c,anchor='ls',font=f,fill=255)
  lines.append(f'{tag} {ord(c)} {x-1} {y-1} {sw+2} {sh+2} {f.getlength(c):.4f} {left-1} {top-1} {sizes[tag]}')
  x+=sw+11
print('height',y+row,'fallback fonts',len(fallback),''.join(str(t)+c for t,c in sorted(fallback)[:16]))
assert y+row+2<h
h=2**math.ceil(math.log2(y+row+4))
a.crop((0,0,w,h)).save(out/'letters.png',compress_level=6)
(out/'letters.info').write_text(f'{w} {h}\n'+'\n'.join(lines)+'\n',encoding='ascii')

