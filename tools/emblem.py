"""Hand-drawn shapes from our paper-plane HUD motif for the Windows icon."""
from pathlib import Path
from PIL import Image,ImageDraw
P=Path(__file__).resolve().parents[1];n=1024
im=Image.new('RGBA',(n,n));a=ImageDraw.Draw(im)
a.rounded_rectangle((31,49,996,1002),213,fill='#071a26')
a.rounded_rectangle((29,24,994,977),215,fill='#0d3743')
a.rounded_rectangle((65,60,958,941),184,outline='#1e5561',width=12)
a.ellipse((201,168,620,585),fill='#fa714d')
a.polygon([(135,320),(884,167),(450,492),(408,635)],fill='#efa935')
a.polygon([(135,320),(884,167),(379,449)],fill='#ffda79')
a.polygon([(884,167),(408,635),(438,461)],fill='#92602b')
a.polygon([(884,167),(438,461),(667,612)],fill='#ffc047')
a.polygon([(884,167),(611,482),(667,612)],fill='#ffcc5f')
for s in (-1,1):
 def pts(a):return [(512+s*x,y)for x,y in a]
 a.polygon(pts([(2,744),(185,680),(315,660),(360,714),(360,797),(215,789),(86,817),(0,861)]),fill='#58c9b4')
 a.polygon(pts([(0,713),(110,664),(217,639),(323,631),(323,735),(169,747),(0,807)]),fill='#fbf7d9' if s==1 else '#e5eee6')
a.polygon([(506,714),(519,714),(517,802),(512,816),(507,807)],fill='#c9b985')
im.save(P/'build'/'icon-master.png')
icon=im.resize((256,256),Image.Resampling.LANCZOS)
icon.save(P/'code'/'campus.ico',sizes=[(16,16),(24,24),(32,32),(48,48),(64,64),(128,128),(256,256)])
icon.save(P/'game'/'data'/'icon.png')

