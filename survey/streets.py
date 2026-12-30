"""Street scale. Built around a clear pedestrian path; use existing materials for all openings."""
from geom import *
def planter(x,y,tone,kind=0):
 with tr(x,y):
  if kind==1:
   base(0,0,.067,1.691,.845,.47,plaz)
   box(0,0,.568,1.72,.88,.088,cream)
   box(0,0,.624,1.596,.754,.06,soil)
   for i in range(-2,3):
    ell(.296*i,0,.793,.279,.337,.293+(i%2)*.116,juniper if i%2 else grass,6,4)
    for j in range(2):
     ell(.295*i+(-.062+.173*j),-.211,.951+(i%2)*.109,.112,.096,.082,tone if j else silk,5,3)
  else:
   cone(0,0,.11,.246,.366,.57,oak,10)
   cyl(0,0,.623,.402,.113,cream,10)
   cyl(0,0,.739,.368,.013,soil,10)
   cyl(0,0,.74,.065,.486,bark,7)
   ell(0,0,1.259,.434,.414,.419,juniper,8,5)
   ell(0,0,1.526,.266,.259,.252,grass,7,4)
   for i in [-1,1]:ell(.219*i,-.331,1.29,.097,.059,.077,tone,6,4)
def notice(x,y,tone):
 with tr(x,y):
  box(0,-.145,1.81,1.59,.175,1.14,slate)
  box(0,-.248,1.84,1.46,.057,.997,tan)
  box(0,-.293,2.252,1.43,.04,.139,tone)
  box(0,-.197,2.425,1.86,.71,.091,cream)
  for c in range(4):
   with tr(-.52+.351*c,-.295,1.76,0):
    box(0,0,0,.292,.04,.554,white)
    box(0,-.024,.141,.259,.016,.151,[carblue,silk,tone,warmglass][c])
    for k in range(3):box(0,-.024,-.024-k*.065,.215-.019*k,.022,.021,metal)
def opening(nm):
 # In the local door frame, +Y is the interior.
 dorm='公寓'in nm;refectory='餐厅'in nm
 accent=carblue if '松园'in nm else brick if '桂园'in nm else midnight if '兰园'in nm else ch3 if '柳园'in nm else copper
 box(0,-.494,2.857,5.33,.114,.085,metal)
 box(0,-.538,.589,5.32,.036,.093,metal)
 for j in [-1,1]:
  box(j*1.826,-.475,1.71,1.097,.05,2.157,warmglass if dorm else sblue)
  box(j*1.826,-.511,1.444,1.11,.039,.124,tan)
  box(j*.631,-.448,1.677,1.14,.038,2.235,gl)
  box(j*1.838,-.492,3.228,1.151,.06,.491,glass)
  # Wall sconces, badge reader and canopy soffit.
  box(j*2.79,-.64,1.68,.114,.413,.261,metal)
  box(j*2.712,-.64,1.709,.063,.311,.167,lightblue)
  for k in range(3):box(j*(.598+k*.913),-1.52,4.421,.446,1.61,.087,wood if dorm else slate)
  box(j*3.192,-2.061,.735,.754,.244,.596,slate)
  box(j*3.191,-2.117,3.878,.571,.183,.087,copper)
  if refectory:
   with tr(j*8.27,-.046):
    base(0,-.224,3.21,7.48,2.83,.18,cream)
    for a in range(17):
     tone=[brick,tan][a%2]
     box((a-8)*.443,-1.611,3.163,.44,.06,.37,tone)
     box((a-8)*.443,-.922,3.422,.44,1.44,.044,tone)
    notice(0,-.18,red)
  if dorm or refectory:
   planter(j*4.52,-1.64,flower if j<0 else gold,int(refectory or '兰园'in nm or '松园'in nm))
  elif '教学'in nm or '学院'in nm:
   planter(j*5.17,-1.67,gold if j<0 else silk,1)
 if dorm:
  notice(-5.625,-.54,accent)
  # A low covered rack of two colour-coded recycling bins.
  for k in range(2):
   x=6.54+k*.704
   box(x,-1.01,.592,.64,.748,1.019,[carblue,ch3][k])
   box(x,-1.01,1.062,.69,.783,.192,metal)
   box(x,-1.413,1.032,.531,.023,.136,black)
   box(x,-1.392,.77,.169,.012,.133,signwhite)
  for k in range(4):box(-1.74+k*1.16,-3.883,.135,.834,.311,.062,copper)
 if refectory:
  for j in [-1,1]:
   box(8.2*j,-2.03,1.027,.73,.12,1.736,slate)
   box(8.2*j,-2.104,1.047,.656,.038,1.481,cream)
   box(8.2*j,-2.122,1.384,.587,.031,.637,brick)
   for n in range(5):box(8.2*j,-2.132,.951-n*.117,.516,.021,.042,wood)
def gateblock(x,y,ang,name,label,span=7,posts=True):
 with tr(x,y,0,ang):
  for j in [-1,1]:
   cx=j*span
   if posts:
    base(cx,0,.076,1.857,2.3,4.324,brick)
    base(cx,0,4.401,2.311,2.59,.437,cream)
   for t in [-1,1]:
    box(cx,1.22*t,2.227,1.24,.358,3.511,cream)
    box(cx,1.421*t,2.102,.546,.054,2.582,red)
    box(cx,1.452*t,3.28,.386,.061,.139,lit)
   box(cx,0,4.936,1.47,1.83,.223,slate)
   # Side cabin, stone plinth, wraparound windows, mullions.
   if j>0:
    with tr(cx+2.84,0):
     base(0,0,0,3.61,3.56,.37,slate)
     base(0,0,.36,3.45,3.43,.96,brick)
     base(0,0,1.31,3.452,3.431,1.736,sblue)
     base(0,0,3.01,4.41,4.33,.329,cream)
     base(0,0,3.31,4.16,4.11,.241,slate)
     for k in [-1,0,1]:
      for s in [-1,1]:
       box(k*1.72,s*1.72,2.211,.14,.14,1.88,cream)
       box(s*1.72,k*1.72,2.211,.14,.14,1.88,cream)
     label(name,0,-2.24,3.051,4.61,0,0)
     label(name,0,2.24,3.051,4.61,pi,0)
   else:
    box(cx-3.51,0,1.09,5.421,.851,2.145,cream)
    box(cx-3.51,0,2.249,5.621,1.04,.169,slate)
    label(name,cx-3.51,-.49,1.31,4.45,0,1)
    label(name,cx-3.51,.49,1.31,4.45,pi,1)
   # Retracted barrier and curb outside of the driving lane.
   with tr(j*(span-1.83),0):
    box(0,0,.161,.631,4.88,.269,plaz)
    box(0,-1.252,.845,.363,.473,1.29,yellow)
    box(0,-1.252,1.433,.382,.491,.261,metal)
    for k in range(9):
     beam((-.082*k*j,-1.25,1.44+.385*k),(-.082*(k+1)*j,-1.25,1.44+.385*(k+1)),.109,white if k%2==0 else red)
    cyl(0,1.497,.256,.073,2.176,metal,6)
    box(0,1.531,2.296,.277,.511,.271,black)
    box(0,1.25,2.296,.165,.062,.156,led)
    light(0,.17,2.47,.41)
   for z in [-1,1]:rect(j*(span-1.354),z*4.324,.129,.144,3.621,white)

