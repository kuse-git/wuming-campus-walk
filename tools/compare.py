"""Export a single-file, keyboard accessible survey viewer, from the game asset build."""
from pathlib import Path
import re,base64,json,sys,subprocess
from perspective import project
W=Path(__file__).resolve().parents[1]
A=W/'build'/'proof'
A.mkdir(exist_ok=True,parents=True)
# Original pixels are stored landscape with EXIF=6. Use the native landscape pixel order.
def transcode(src,dst,q,count=1):
    args=['ffmpeg.exe','-v','error','-y','-noautorotate','-i',str(src),'-map_metadata','-1','-c:v','libwebp','-quality',str(q),'-frames:v',str(count)]
    if count>1:args+=['-start_number','0']
    subprocess.run(args+[str(A/dst)],check=True)
if '--refresh' in sys.argv:
    transcode(Path.home()/'Downloads'/'Image_1695803600983.jpg','original.webp',94)
    transcode(W/'tests'/'views'/'survey.jpg','engine.webp',91)
    transcode(W/'tests'/'visits'/'p%03d.jpg','v%03d.webp',83,108)
    transcode(W/'tests'/'views'/'region%d.jpg','map%d.webp',90,7)
def uri(stem):
    raw=(A/(stem+'.webp')).read_bytes()
    assert raw[8:12]==b'WEBP'
    return 'data:image/webp;base64,'+base64.b64encode(raw).decode()
source=(W/'code'/'places.hpp').read_text('utf8')
matches=re.findall(r'\{(\d),"([^"]*)",\{(-?[\d.]+)f,(-?[\d.]+)f\},\{(-?[\d.]+)f,(-?[\d.]+)f\}',source)
regions=re.search(r'const char\* districts\[\]=\{(.*?)\}',source)[1].replace('"','').split(',')
places=[]
for i,(k,n,x,y,px,py) in enumerate(matches):
    # Ring centres use the horizontal footprint. For upper floors, perspective will shift the apparent roof.
    p=project(float(x),float(y),0)/[2050,937]
    places.append(dict(region=int(k),title=n,p=[round(float(v),6) for v in p],photo=uri('v%03d'%i)))
assert len(places)==108 and len(regions)==7
bundle=dict(regions=regions,map=[uri('map%d'%i) for i in range(7)],places=places)
html=(W/'tools'/'compare.html').read_text('utf8')
for token,val in [('@ORIGINAL@',uri('original')),('@SURVEY@',uri('engine')),('@DATA@',json.dumps(bundle,ensure_ascii=False,separators=(',',':')))]:
    assert html.count(token)==1
    html=html.replace(token,val)
dst=W.parent/'南师漫游-校区对照.html'
dst.write_text(html,'utf-8')
print(dst.name,len(places),dst.stat().st_size)

