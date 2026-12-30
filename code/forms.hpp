#pragma once
#include "world.hpp"
#include "motion.hpp"
enum Paint {INK=160,NAVY,CREAM,RED,RUBY,JADE,HONEY,BLUE,SKIN,HAIR,DARK,CHROME,SNOW,STEEL,DEEP,GLASS,RUBBER,AXLE,TANGERINE,SEA,HELM,TEAL,COCOA,SAND,AZURE,INDIGO,CORAL,BROWN,PEACH,PINK,CHESTNUT,OLIVE,
 LIGHT=192,PLASMA,TAIL,HEAD,HOTBLUE,BULB,MINT,MOON,EMERALD,AMBER,SKYBLUE,SKYBRIGHT,WARM,SIGNAL,COOL,DUSK};
#include "workshop.hpp"
struct Forms{
 vector<WV>&v;M m;
 Forms(vector<WV>&b,M mat=M::I()):v(b),m(mat){}
 Forms local(M mat)const{return Forms(v,m*mat);}
 void vertex(V p,V n,int c){v.push_back({m*p,m.lin(n),float(c),0.f});}
 void tri(V a,V b,V d,int c){V n=unit(cross(b-a,d-a));vertex(a,n,c);vertex(b,n,c);vertex(d,n,c);}
 void quad(V a,V b,V d,V e,int c){
  V n=unit(cross(b-a,d-a));vertex(a,n,c);vertex(b,n,c);vertex(d,n,c);vertex(a,n,c);vertex(d,n,c);vertex(e,n,c);
 }
 void smoothQ(V a,V b,V d,V e,V n,V o,V q,V r,int c){
  vertex(a,n,c);vertex(b,o,c);vertex(d,q,c);vertex(a,n,c);vertex(d,q,c);vertex(e,r,c);
 }
 void box(V p,V dim,int c){
  V a=dim*.5f;
  for(int k=0;k<3;k++){
   int u=(k+1)%3,r=(u+1)%3;V x,y,z;x[k]=a[k];y[u]=a[u];z[r]=a[r];
   quad(p+x-y-z,p+x+y-z,p+x+y+z,p+x-y+z,c);
   quad(p-x-y-z,p-x-y+z,p-x+y+z,p-x+y-z,c);
  }
 }
 void bevel(V p,V dim,float r,int c){
  V a=dim*.5f;r=min(min(a.x,min(a.y,a.z))*.94f,r);
  for(int s:{-1,1}){
   for(int k=0;k<3;k++){
    int u=(k+1)%3,h=(u+1)%3;V x,y,z;
    x[k]=s*a[k];y[u]=a[u]-r;z[h]=a[h]-r;
    quad(p+x-y-z,p+x+y-z,p+x+y+z,p+x-y+z,c);
    for(int t:{-1,1}){
     V u0=x+y*t,v0=u0;v0[k]-=s*r;v0[u]+=t*r;
     quad(p+u0-z,p+u0+z,p+v0+z,p+v0-z,c);
    }
   }
   for(int j:{-1,1})for(int k:{-1,1}){
    V a0={s*a.x,j*a.y,k*a.z};tri(p+a0-V(0,j*r,k*r),p+a0-V(s*r,0,k*r),p+a0-V(s*r,j*r,0),c);
   }
  }
 }
 void cylinder(V a,V b,float ra,float rb,int col,int n=10,bool lids=true){
  V dir=unit(b-a);float h=len(b-a);
  if(h<.00001f)return;
  V ex=unit(cross(dir,abs(dir.z)>.9f?V(0,1,0):UP)),ey=cross(dir,ex);
  V tilt=dir*((ra-rb)/h);
  V oa=ex;
  for(int i=1;i<=n;i++){
   float t=TAU*i/n;V ob=ex*cosf(t)+ey*sinf(t);
   V p=a+oa*ra,q=a+ob*ra,r=b+ob*rb,s=b+oa*rb;
   V n0=unit(oa+tilt),n1=unit(ob+tilt);
   smoothQ(p,q,r,s,n0,n1,n1,n0,col);
   if(lids){if(ra>0)tri(a,q,p,col);if(rb>0)tri(b,s,r,col);}
   oa=ob;
  }
 }
 void rod(V a,V b,float r,int c,int n=8){cylinder(a,b,r,r,c,n);}
 void tire(V o,V axis,float radius,float rim,float wide,int c,int n=20){
  axis=unit(axis);V r=unit(cross(axis,abs(axis.z)>.85f?V(0,1,0):UP)),s=cross(axis,r);
  V p=r;V w=axis*wide*.5f;
  for(int i=1;i<=n;i++){
   float u=TAU*i/n;V q=r*cosf(u)+s*sinf(u);
   smoothQ(o+p*radius-w,o+q*radius-w,o+q*radius+w,o+p*radius+w,p,q,q,p,c);
   if(rim>0)smoothQ(o+p*rim-w,o+q*rim-w,o+q*rim+w,o+p*rim+w,-p,-q,-q,-p,c);
   for(int j:{-1,1}){
    V a=o+w*j;quad(a+p*rim,a+q*rim,a+q*radius,a+p*radius,c);
   }p=q;
  }
 }
 void ball(V o,V s,int c,int n=10,int rows=6){
  V inv={1.f/max(.0001f,s.x),1.f/max(.0001f,s.y),1.f/max(.0001f,s.z)};
  for(int j=0;j<rows;j++){
   float u=PI*(float(j)/rows-.5f),w=PI*(float(j+1)/rows-.5f);
   V a={cosf(u),0,sinf(u)},d={cosf(w),0,sinf(w)};
   for(int i=1;i<=n;i++){
    float t=TAU*i/n;V b={cosf(t)*cosf(u),sinf(t)*cosf(u),sinf(u)},e={cosf(t)*cosf(w),sinf(t)*cosf(w),sinf(w)};
    smoothQ(o+vmul(a,s),o+vmul(b,s),o+vmul(e,s),o+vmul(d,s),unit(vmul(a,inv)),unit(vmul(b,inv)),unit(vmul(e,inv)),unit(vmul(d,inv)),c);
    a=b;d=e;
   }
  }
 }
 void ring(V p,float radius,float width,int c,int sides=48){tire(p,{0,1,0},radius+width*.5f,radius-width*.5f,width*.64f,c,sides);}
 void badgeN(V a,float w,int color){
  float h=w*.59f;rod(a+V(-h,0,-h),a+V(-h,0,h),w*.135f,color,5);
  rod(a+V(h,0,-h),a+V(h,0,h),w*.135f,color,5);rod(a+V(-h,0,h),a+V(h,0,-h),w*.135f,color,5);
 }
 void plane(V p,int color,float size){
  V a=p+V(0,1,.26f)*size,b=p+V(0,-.62f,-.125f)*size;
  for(int s:{-1,1}){
   V c=p+V(s*.72f,-.53f,.17f)*size,d=p+V(s*.12f,-.18f,.08f)*size;
   tri(a,d,c,color);tri(a,b,d,s<0?SAND:CREAM);
   tri(c,b,d,s>0?WARM:TANGERINE);
  }
 }
 void wheel(float r,float w,float ang,bool mini){
  Forms g=local(X(ang));V dx={1,0,0};
  g.tire({},dx,r,r*.67f,w*.92f,RUBBER,20);
  g.tire({},dx,r*.84f,r*.72f,w*1.025f,AXLE,20);
  g.tire({},dx,r*.71f,r*.57f,w*1.02f,CHROME,20);
  g.rod(dx*(-w*.64f),dx*(w*.64f),r*.225f,AXLE,10);
  for(int i=0;i<6;i++){float a=i*TAU/6.f;V u={0,cosf(a),sinf(a)};g.rod({},u*r*.66f,r*(mini?.069f:.105f),STEEL,6);}
  for(int sign:{-1,1})g.rod(dx*(sign*w*.59f),dx*(sign*w*.688f),r*.169f,mini?RED:JADE,10);
 }
 void shuttle(float spin,float wheelYaw,bool brake,bool lamps){
  // Open campus loop shuttle with canopy, twin bench seats and a single-sided driver position.
  bevel({0,0,.44f},{1.48f,3.24f,.257f},.068f,TEAL);
  box({0,-.03f,.57f},{1.59f,3.1f,.086f},AXLE);
  for(int s:{-1,1}){
   float x=s*.694f;
   for(int j:{-1,1}){
    auto axle=local(T(x,j*1.094f,.313f)*Z(j==1?-wheelYaw:0));
    axle.wheel(.305f,.205f,spin,false);
    bevel({x,j*1.1f,.67f},{.275f,.815f,.124f},.048f,JADE);
   }
   bevel({s*.806f,-.05f,.411f},{.179f,1.35f,.09f},.024f,STEEL);
   bevel({s*.903f,-.05f,.456f},{.055f,1.316f,.061f},.014f,HONEY);
   rod({s*.7f,1.35f,1.f},{s*.684f,.982f,2.11f},.034f,DEEP,9);
   for(float y:{-.276f,-1.22f})rod({x,y,.54f},{x,y,2.15f},.031f,DEEP,9);
   for(float y:{-.97f,.025f}){
    rod({s*.656f,y-.164f,.79f},{s*.656f,y-.21f,1.212f},.029f,CHROME);
    rod({s*.656f,y-.21f,1.21f},{s*.656f,y+.21f,1.14f},.028f,CHROME);
    rod({s*.656f,y+.21f,1.14f},{s*.656f,y+.21f,.821f},.029f,CHROME);
   }
   rod({x,1.17f,1.45f},{s*.928f,1.052f,1.476f},.017f,AXLE);
   bevel({s*.926f,1.05f,1.51f},{.142f,.071f,.224f},.034f,INK);
   box({s*.925f,1.008f,1.51f},{.117f,.023f,.182f},GLASS);
  }
  for(float y:{.162f,-.808f}){
   bevel({0,y,.734f},{1.293f,.494f,.256f},.045f,JADE);
   bevel({0,y,.87f},{1.296f,.52f,.134f},.054f,CREAM);
   for(int s:{-1,1}){
    auto seat=local(T(s*.33f,y-.265f,1.114f)*X(.123f));
    seat.bevel({0,0,0},{.629f,.151f,.552f},.052f,SAND);
    seat.bevel({0,.032f,.02f},{.584f,.132f,.473f},.048f,CREAM);
    seat.box({0,-.081f,.139f},{.414f,.031f,.026f},HONEY);
    seat.rod({-.192f,-.133f,.168f},{.192f,-.133f,.168f},.022f,CHROME);
   }
  }
  bevel({0,1.255f,.833f},{1.608f,.913f,.526f},.124f,CREAM);
  bevel({0,1.247f,1.063f},{1.526f,.84f,.162f},.059f,JADE);
  bevel({0,1.639f,.697f},{1.476f,.207f,.231f},.067f,JADE);
  bevel({0,1.681f,.469f},{1.62f,.145f,.173f},.049f,DEEP);
  box({0,1.755f,.48f},{1.38f,.015f,.039f},HONEY);
  for(int s:{-1,1}){
   bevel({s*.535f,1.716f,.926f},{.317f,.083f,.113f},.029f,DEEP);
   bevel({s*.535f,1.747f,.937f},{.256f,.048f,.064f},.019f,lamps?HEAD:MOON);
   box({s*.68f,1.719f,.838f},{.071f,.053f,.033f},BULB);
  }
  local(T(0,1.72f,.913f)*Z(PI)).badgeN({},.11f,TEAL);
  bevel({0,-1.356f,.807f},{1.579f,.524f,.489f},.071f,CREAM);
  bevel({0,-1.341f,1.046f},{1.538f,.46f,.151f},.05f,JADE);
  box({0,-1.619f,.828f},{1.384f,.04f,.125f},TEAL);
  for(int j:{-1,1}){
   bevel({j*.569f,-1.646f,.846f},{.314f,.062f,.114f},.024f,brake?TAIL:RED);
   box({j*.574f,-1.681f,.807f},{.249f,.012f,.021f},brake?HEAD:HONEY);
  }
  bevel({0,-1.62f,.491f},{1.635f,.209f,.161f},.056f,AXLE);
  box({0,-1.739f,.524f},{1.41f,.017f,.032f},HONEY);
  box({0,-1.64f,.66f},{.39f,.039f,.126f},INDIGO);
  for(int j=-3;j<=3;j++)box({.046f*j,-1.665f,.665f},{.022f,.01f,.067f},SNOW);
  badgeN({0,-1.664f,.835f},.081f,SNOW);
  // Canopy, trim and destination board.
  bevel({0,-.063f,2.135f},{1.735f,2.91f,.15f},.073f,TEAL);
  bevel({0,-.066f,2.209f},{1.748f,2.936f,.127f},.057f,CREAM);
  for(int j:{-1,1}){
   box({.864f*j,-.06f,2.13f},{.011f,2.755f,.034f},HONEY);
   bevel({0,j*1.408f-.062f,2.022f},{.954f,.108f,.173f},.021f,INK);
   auto panel=local(T(0,j*1.467f-.062f,2.025f)*Z(j==1?PI:0));
   for(int m=0;m<3;m++)panel.badgeN({-.246f+m*.143f,0,0},.076f,MOON);
   panel.rod({.127f,0,.052f},{.127f,0,-.026f},.011f,MOON,5);panel.rod({.217f,0,.052f},{.217f,0,-.026f},.011f,MOON,5);
   panel.rod({.132f,0,-.04f},{.211f,0,-.04f},.011f,MOON,5);
   panel.box({.331f,-.012f,.0f},{.083f,.02f,.077f},AMBER);
  }
  bevel({0,.878f,1.06f},{1.337f,.253f,.195f},.04f,INK);
  box({-.309f,.735f,1.14f},{.366f,.068f,.162f},DEEP);
  box({-.309f,.698f,1.14f},{.31f,.014f,.12f},COOL);
  for(int j=0;j<5;j++)box({-.414f+.039f*j,.687f,1.133f},{.027f,.009f,.025f+j*.009f},j>3?HONEY:PLASMA);
  rod({-.306f,.844f,1.117f},{-.306f,.609f,1.25f},.043f,STEEL);
  auto wheel=local(T(-.306f,.595f,1.265f)*X(-.48f)*Y(-wheelYaw*2));
  wheel.ring({},.167f,.03f,INK,22);wheel.rod({-.164f,0,0},{.164f,0,0},.016f,AXLE);wheel.rod({0,0,0},{0,0,-.16f},.016f,AXLE);
  wheel.rod({0,-.032f,0},{0,.019f,0},.048f,TEAL);wheel.badgeN({0,-.04f,0},.037f,CREAM);
 }
 void scooter(float spin,float steer,bool braking,bool lamps){
  auto front=local(T(0,.604f,0)*Z(-steer));
  front.local(T(0,0,.244f)).wheel(.237f,.131f,spin,true);
  local(T(0,-.61f,.244f)).wheel(.237f,.143f,spin,true);
  for(int j:{-1,1}){
   float x=j*.097f;
   front.rod({x,0,.226f},{x,-.095f,.756f},.036f,STEEL);
   front.rod({x,0,.226f},{x,-.033f,.4f},.044f,INK);
   rod({x,-.606f,.244f},{x,-.208f,.3f},.048f,AXLE);
   rod({x,-.608f,.244f},{x,-.521f,.558f},.027f,CHROME);
   for(int i=0;i<6;i++)rod({x,-.585f+.009f*i,.322f+.031f*i},{x,-.582f+.009f*i,.336f+.031f*i},.041f,HONEY);
   rod({x,-.87f,.55f},{x,-.41f,.405f},.022f,AXLE);
  }
  bevel({0,-.01f,.271f},{.41f,1.022f,.138f},.057f,RUBY);
  bevel({0,.025f,.343f},{.397f,.731f,.06f},.026f,RUBBER);
  for(int i=-2;i<=2;i++)box({.055f*i,.109f,.376f},{.022f,.441f,.01f},STEEL);
  bevel({0,-.33f,.526f},{.432f,.491f,.414f},.098f,RED);
  bevel({0,-.474f,.636f},{.441f,.741f,.258f},.098f,CORAL);
  bevel({0,-.405f,.782f},{.439f,.742f,.129f},.063f,INK);
  bevel({0,-.405f,.806f},{.428f,.708f,.115f},.048f,COCOA);
  for(int j:{-1,1}){
   box({.221f*j,-.454f,.628f},{.016f,.467f,.042f},CREAM);
   box({.219f*j,-.375f,.578f},{.018f,.304f,.016f},HONEY);
   rod({.203f*j,-.701f,.756f},{.162f*j,-.902f,.842f},.018f,CHROME);
  }
  rod({-.16f,-.902f,.842f},{.16f,-.902f,.842f},.02f,CHROME);
  bevel({0,-.853f,.656f},{.291f,.055f,.101f},.023f,braking?TAIL:RUBY);
  bevel({0,-.87f,.465f},{.232f,.036f,.257f},.016f,INK);
  box({0,-.893f,.48f},{.211f,.018f,.111f},CREAM);
  badgeN({0,-.906f,.481f},.07f,TEAL);
  auto leg=local(T(0,.387f,.62f)*X(.114f));
  leg.bevel({},{.41f,.185f,.671f},.084f,RED);
  leg.bevel({0,.089f,.056f},{.258f,.097f,.503f},.042f,CREAM);
  leg.rod({0,0,.259f},{0,-.054f,.576f},.049f,STEEL);
  front.bevel({0,-.062f,.5f},{.204f,.511f,.142f},.065f,RED);
  auto head=front.local(T(0,-.28f,1.14f));
  head.bevel({},{.37f,.251f,.198f},.084f,RED);
  head.rod({0,.098f,.015f},{0,.169f,.015f},.106f,CHROME,20);
  head.rod({0,.171f,.015f},{0,.19f,.015f},.087f,lamps?HEAD:MOON,20);
  head.rod({-.396f,0,0},{.396f,0,0},.023f,AXLE);
  head.box({0,-.134f,.04f},{.212f,.036f,.092f},GLASS);
  head.box({0,-.156f,.049f},{.148f,.01f,.021f},PLASMA);
  for(int j:{-1,1}){
   head.rod({j*.244f,0,0},{j*.399f,0,0},.033f,RUBBER);
   head.rod({.224f*j,0,0},{.299f*j,.041f,.226f},.011f,STEEL);
   head.ball({.315f*j,.028f,.218f},{.081f,.032f,.055f},INK);
   head.ball({.315f*j,.007f,.216f},{.072f,.019f,.049f},GLASS);
   head.ball({.181f*j,.064f,-.041f},{.046f,.036f,.036f},BULB);
  }
 }



 #include "vehicles.hpp"
 #include "digger.hpp"
 void head(int accent,bool helmet,bool blink,float tilt){
  // Local origin at the neck.
  rod({0,0,-.05f},{0,0,.115f},.064f,SKIN,12);
  auto a=local(X(tilt));
  a.ball({0,.015f,.197f},{.143f,.143f,.172f},SKIN,14,9);
  a.ball({0,.042f,.153f},{.125f,.122f,.116f},SKIN,14,8);
  for(int s:{-1,1}){
   a.ball({s*.14f,.002f,.178f},{.027f,.028f,.041f},SKIN);
   a.ball({s*.132f,.015f,.195f},{.024f,.036f,.049f},HAIR);
   a.ball({s*.14f,.008f,.17f},{.015f,.016f,.024f},SNOW,7,5);
   float x=s*.052f;
   a.rod({x-s*.022f,.154f,.218f},{x+s*.022f,.141f,.219f},.0054f,HAIR,6);
   a.ball({x,.151f,.184f},{.014f,.009f,blink?.003f:.019f},DARK,9,6);
   if(!blink)a.ball({x+.003f,.159f,.19f},{.004f,.004f,.004f},CREAM,6,4);
   a.ball({s*.077f,.139f,.152f},{.019f,.005f,.011f},0+PINK,7,4);
  }
  a.ball({0,.163f,.15f},{.012f,.009f,.014f},SKIN);
  a.rod({-.019f,.156f,.12f},{0,.157f,.116f},.003f,COCOA,6);a.rod({0,.157f,.116f},{.019f,.156f,.12f},.003f,COCOA,6);
  a.ball({0,-.036f,.258f},{.162f,.163f,.145f},HAIR,15,9);
  for(int i=0;i<12;i++){
   float t=PI*.39f+PI*1.23f*i/11.f;V p={sinf(t)*.133f,cosf(t)*.153f-.016f,.217f+.024f*cosf(3*t)};
   a.ball(p,{.036f,.04f,.082f},i%4?HAIR:COCOA,7,4);
   a.cylinder(p,p+V(sinf(t)*.013f,-.009f,-.094f),.032f,.006f,HAIR,7);
  }
  for(int j=-3;j<=3;j++){
   float t=j*.32f;
   a.cylinder({sinf(t)*.145f,.141f*cosf(t),.274f},{sinf(t-.148f)*.143f,.158f*cosf(t-.148f),.229f-.023f*(j%2)},.045f,.009f,HAIR,7);
  }
  if(helmet){
   a.ball({0,-.024f,.292f},{.189f,.203f,.164f},CREAM,16,9);
   a.ball({0,-.039f,.301f},{.047f,.203f,.163f},accent,13,7);
   a.tire({0,-.022f,.271f},UP,.192f,.17f,.027f,INK,20);
   a.bevel({0,-.219f,.31f},{.132f,.032f,.039f},.011f,TAIL);
   for(int j:{-1,1})a.rod({.125f*j,-.04f,.24f},{.12f*j,.051f,.085f},.009f,INK);
  }else{
   a.ball({0,-.014f,.312f},{.168f,.179f,.102f},accent,16,8);
   a.tire({0,-.012f,.295f},UP,.171f,.15f,.047f,accent,22);
   a.tire({0,-.012f,.279f},UP,.172f,.166f,.013f,CREAM,22);
   a.ball({0,.139f,.272f},{.159f,.116f,.019f},CREAM,16,5);
   a.ball({0,.148f,.277f},{.157f,.115f,.021f},accent,16,5);
   a.local(T(0,.163f,.333f)*Z(PI)).badgeN({},.044f,CREAM);
   a.box({0,-.187f,.295f},{.081f,.016f,.027f},RUBBER);
   a.ball({0,-.014f,.413f},{.016f,.016f,.011f},CREAM,7,4);
  }
 }
 void pack(float t,float jet,float lift,float force){
  bevel({0,-.187f,.295f},{.338f,.175f,.423f},.063f,INK);
  bevel({0,-.248f,.297f},{.291f,.088f,.364f},.036f,TEAL);
  box({0,-.294f,.313f},{.147f,.012f,.208f},DEEP);
  bevel({0,-.311f,.313f},{.119f,.026f,.151f},.012f,INK);
  badgeN({0,-.328f,.327f},.064f,CREAM);
  box({0,-.329f,.268f},{.082f,.009f,.014f},jet>.1f?PLASMA:HONEY);
  for(int side:{-1,1}){
   float s=float(side);
   V offset={s*(.15f+.114f*jet),-.228f-.028f*jet,.316f+.052f*jet};
   rod({s*.099f,-.207f,.31f},offset,.043f,AXLE);
   auto pod=local(T(offset)*Y(-s*.126f*jet));
   pod.rod({0,0,-.155f},{0,0,.181f},.067f,CHROME,14);
   pod.rod({0,0,-.114f},{0,0,.144f},.074f,CREAM,14);
   pod.rod({0,0,.049f},{0,0,.104f},.075f,TANGERINE,14);
   pod.cylinder({0,0,.15f},{0,0,.212f},.082f,.045f,TEAL,14);
   pod.rod({0,0,.21f},{0,0,.222f},.046f,INK);
   pod.rod({0,0,-.172f},{0,0,-.127f},.073f,INK,14);
   pod.cylinder({0,0,-.157f},{0,0,-.221f},.053f,.078f,AXLE,14);
   pod.rod({0,0,-.228f},{0,0,-.207f},.077f,PLASMA,16);
   if(jet>.01f){
    auto wing=pod.local(T(0,0,.044f)*Y(s*(1.31f-.18f*cosf(t*3))*jet));
    float h=.434f*jet;
    wing.quad({0,-.038f,0},{0,.093f,h},{0,.146f,h*.883f},{0,.13f,-.036f},CREAM);
    wing.rod({0,-.038f,0},{0,.093f,h},.011f,PLASMA);
    wing.rod({0,.093f,h},{0,.146f,h*.883f},.016f,RED);
    float l=jet*(.25f+.13f*lift+.37f*force+.033f*sinf(49*t+s));
    pod.cylinder({0,0,-.233f},{0,-.05f*force,-.233f-l},.063f,.004f,HOTBLUE,12);
    pod.cylinder({0,0,-.227f},{0,-.044f*force,-.237f-.74f*l},.065f,.009f,PLASMA,12);
    pod.cylinder({0,0,-.225f},{0,-.032f*force,-.241f-.39f*l},.069f,.005f,HEAD,10);
    for(int j=0;j<7;j++){
     float dt=pmod(.203f*j+2.4f*t,1.f);float y=-dt*dt*(.11f+.87f*force);
     V a={.063f*sinf(j*47.f)*dt,y,-.22f-dt*(l+.54f)};
     pod.rod(a,a+V(0,.041f*force,.039f*(1-dt)),.008f*(1.04f-dt),j%3?SKYBRIGHT:MOON,4);
    }
   }
  }
 }
 void foot(V pos,float pitch,int side,int accent,float bank=0,float toeOut=0){
  auto g=local(T(pos)*Z(toeOut-side*.028f)*Y(bank)*X(pitch));
  g.bevel({0,.041f,-.014f},{.151f,.283f,.129f},.046f,SNOW);
  g.bevel({0,.054f,-.065f},{.157f,.309f,.05f},.018f,CREAM);
  g.bevel({0,.054f,-.085f},{.155f,.297f,.027f},.011f,INK);
  g.box({0,-.096f,-.023f},{.107f,.013f,.055f},accent);
  g.rod({side*.077f,-.03f,-.038f},{side*.077f,.082f,.005f},.014f,accent,5);
  for(int i=0;i<3;i++)g.rod({-.045f,.05f+i*.025f,.053f-i*.004f},{.045f,.05f+i*.025f,.053f-i*.004f},.007f,STEEL,5);
 }
 static V hinge(V a,V b,float upper,float lower,V pole){
  V d=b-a;float h=clamp(len(d),.075f,upper+lower-.0001f);V f=unit(d);
  float z=(sq(upper)-sq(lower)+sq(h))/(2*h);
  return a+f*z+unit(pole-f*dot(pole,f))*sqrtf(max(.0001f,upper*upper-z*z));
 }
 void hero(float t,float ph,float run,float stride,float jet,float lift,float power,float falling,int riding,float steer,bool fps,int jacket=RED,const BodyMotion&motion={},float wheelie=0,float crank=0,Tool tool=FREE_HANDS,float aim=0){
  const bool seated=riding>=0,cart=riding==0||riding==EXCAVATOR,bike=riding==2,sport=riding==3;
  const float pose=seated?0.f:motion.alpha();
  Performance dance{};if(pose>0){
   dance=Performance::pose(motion.act,motion.age);
   if(motion.priorAct) dance=Performance::blend(Performance::pose(motion.priorAct,motion.priorAge+motion.age),dance,sstep(0.f,.32f,motion.age));
   if(motion.act==4&&pose>.53f){
    float a=(.75f+.25f*sq(cosf(5.f*motion.age)))*sstep(.53f,.98f,pose);
    auto heart=[&](float f){
     float b=f*TAU;
     return V(dance.hand[0].x+.081f+.122f*a*powf(sinf(b),3.f),.12f,
       2.132f+.0077f*a*(13*cosf(b)-5*cosf(2*b)-2*cosf(3*b)-cosf(4*b)));
    };
    for(int i=0;i<32;i++)rod(heart(i/32.f),heart((i+1)/32.f),.014f*a,TAIL,6);
   }
  }
  const float gait=stride*(1-jet)*(1-falling)*(seated?0.f:1.f)*(1-pose);
  const float swing=sinf(ph-.17f),reach=cosf(ph-.19f),bob=.011f*sinf(2.35f*t);
  const float weight=sinf(2*ph-.67f);
  const float walkHip=.898f-.021f*cosf(2*ph-.412f);
  const float runHip=.881f-.061f*weight;
  V hip={-swing*(.036f-.012f*run)*gait,.006f*gait*weight,.915f+bob*.31f};
  hip.z=mix(hip.z,mix(walkHip,runHip,run),gait)+jet*.018f*sinf(t*3.78f)-motion.landing*.49f;
  float hipTwist=mix(-.151f*reach*gait,dance.pelvis,pose);
  float bank=mix(.053f*gait*swing+motion.turning*.11f,dance.bank,pose);
  float twist=mix((.138f+run*.141f)*gait*reach+.019f*sinf(t*1.73f),dance.yaw,pose);
  float lean=mix(-.032f-gait*(.032f+run*.189f)-.136f*jet-.372f*power-.625f*motion.landing,dance.lean,pose);
  hip=lerp(hip,dance.hip,pose);
  FootPath shoes[2];V legs[2],pelvis[2];
  if(seated){
   hipTwist=0;twist=0;bank=0;
   if(cart){hip={-.306f,.114f,1.004f};lean=-.025f;}
   else if(bike){hip={.021f*sinf(crank),-.176f,1.016f+.011f*cosf(crank*2)};lean=-.413f;bank=.052f*sinf(crank);}
   else if(sport){hip={-.354f,-.32f,.578f};lean=.095f;}
   else{hip={0,-.244f-.064f*wheelie,.936f};lean=-.149f-.69f*wheelie;}
  }
  for(int k=0;k<2;k++){
   int j=2*k-1;float sign=float(j);
   auto &shoe=shoes[k];shoe=locomotionFoot(ph,j,run,gait);
   V ankle=shoe.point();
   ankle.z+=motion.ground[k]*(1-jet)*(1-falling);
   ankle+=V(0,-.137f+sign*.148f,.11f+sign*.051f)*falling;
   ankle=lerp(ankle,V(sign*.17f,-.273f-power*.242f+sign*.136f,.162f+sign*.051f+power*.147f+.04f*sinf(t*4.f+sign)),jet);
   shoe.pitch-=.46f*jet+.23f*falling;
   if(cart){ankle={hip.x+.132f*sign,.61f,.714f};shoe.pitch=.1f;}
   else if(sport){ankle={hip.x+sign*.13f,.342f,.33f};shoe.pitch=.31f;}
   else if(bike){ankle={sign*.159f,-.094f+sign*.162f*cosf(crank),.419f+sign*.162f*sinf(crank)};shoe.pitch=-.063f*sign*cosf(crank);}
   else if(seated){ankle={sign*.141f,.079f,.48f};shoe.pitch=0;}
   if(pose>0){
    auto goal=dance.ankle[k];goal.z+=motion.ground[k];
    ankle=lerp(ankle,goal,pose);shoe.pitch=mix(shoe.pitch,dance.pitch[k],pose);
    shoe.roll=pose*dance.roll[k];shoe.yaw=mix(shoe.yaw,dance.twist[k],pose);
   }
   legs[k]=ankle;pelvis[k]=Z(hipTwist).lin({sign*.109f,0,sign*.014f*gait*swing});
   if(!seated){
    float lateral=l2((hip+pelvis[k]-ankle).xy());
    float ceiling=ankle.z+sqrtf(max(.031f,.858f*.858f-lateral))-pelvis[k].z;
    hip.z=min(hip.z,ceiling);
   }
  }
  M torso=T(hip)*Z(twist)*Y(bank)*X(lean);
  Forms a=local(torso);
  if(!fps){
   a.local(Z(hipTwist-twist)).ball({0,0,.025f},{.21f,.142f,.149f},NAVY,14,6);
   a.cylinder({0,0,.056f},{0,.003f,.42f+bob*.35f},.179f,.205f,jacket,14);
   a.ball({0,0,.388f},{.241f,.17f,.174f},jacket,14,7);
   a.tire({0,0,.067f},UP,.185f,.149f,.062f,RUBY,14);
   a.tire({0,0,.085f},UP,.186f,.179f,.012f,CREAM,14);
   a.rod({0,.188f,.109f},{0,.208f,.48f},.01f,CREAM,6);
   a.local(T(.098f,.177f,.398f)*Z(PI)).badgeN({},.047f,CREAM);
   a.ball({0,-.068f,.514f},{.213f,.187f,.114f},RUBY,13,7);
   a.tire({0,-.023f,.532f},UP,.195f,.111f,.045f,jacket,15);
   for(int j:{-1,1}){
    a.rod({j*.15f,.121f,.073f},{j*.164f,.141f,.46f},.023f,INK);
    a.rod({j*.164f,.141f,.46f},{j*.128f,-.068f,.56f},.023f,INK);
    a.box({j*.16f,.153f,.26f},{.054f,.025f,.045f},HONEY);
    a.rod({j*.043f,.194f,.51f},{j*.055f,.226f,.371f},.005f,SNOW);
   }
   a.local(T(0,.025f,.555f+bob*.4f)*Z(mix(-twist*.86f,dance.head,pose))*Y(-bank*.71f)).head(jacket,seated&&riding!=3&&!cart,pmod(t,3.71f)<.126f,-lean*.63f+pose*dance.nod);
   if(!seated&&pose<.965f)a.local(T(0,.068f*pose,0)*S(1.f-sstep(.09f,.97f,pose))).pack(t,jet,lift,power);
  }
  for(int j:{-1,1}){
   int k=(j+1)/2;float sign=float(j),g=sign*reach;
   V root=hip+pelvis[k],ankle=legs[k];
   const auto&shoe=shoes[k];
   V pole=Z(hipTwist+shoe.yaw*.47f).lin({sign*(seated?.285f:.124f),1,0});
   V knee=hinge(root,ankle,.436f,.425f,pole);
   if(!fps||seated){
    cylinder(root,knee,.111f,.088f,NAVY,10);ball(knee,{.091f,.094f,.092f},NAVY);
    cylinder(knee,ankle,.09f,.061f,NAVY,10);
    rod(root+V(sign*.102f,0,-.019f),knee+V(sign*.086f,0,.021f),.011f,STEEL,5);
    cylinder(lerp(knee,ankle,.77f),lerp(knee,ankle,.88f),.077f,.073f,INK,10);
    rod(lerp(knee,ankle,.9f),ankle,.062f,CREAM,8);
    foot(ankle,shoe.pitch,j,jacket,shoe.roll,shoe.yaw);
   }
   V shoulder=torso*V(.207f*sign,0,.421f);
   // Opposite arm is forward at heel strike. Flex the elbow before the arm swings up.
   float drive=sign*cosf(ph-.114f);
   float alpha=-.129f+drive*(.383f+.447f*run)*gait-.115f*run*gait;
   float beta=alpha+.339f+gait*(.09f+run*1.017f)+gait*.092f*drive;
   V hand=shoulder+V(sign*(.071f+.018f*gait),.306f*sinf(alpha)+.296f*sinf(beta),-.306f*cosf(alpha)-.296f*cosf(beta));
   hand.y+=.014f*sinf(2.1f*t+sign)*(1-gait);
   hand=lerp(hand,hip+V(sign*.54f,-.037f,.199f),falling);
   hand=lerp(hand,hip+V(sign*(.403f+.163f*power),-.154f-.174f*power,.011f+.055f*sinf(t*4.f+j)),jet);
   if(cart)hand=V(-.306f,.595f,1.265f)+(X(-.48f)*Y(-steer*2)).lin({sign*.156f,0,.041f});
   else if(bike)hand=V(0,.517f,1.074f)+Z(-steer).lin({sign*.305f,-.116f,0});
   else if(sport)hand=V(-.354f,.128f,.941f)+(X(-.43f)*Y(-steer*2.14f)).lin({sign*.142f,0,.015f});
   else if(seated)hand=V(0,.604f,1.14f)+Z(-steer).lin({sign*.328f,-.28f,0});
   if(pose>0)hand=lerp(hand,dance.hand[k],pose);
   if(fps&&!seated&&tool!=FREE_HANDS)continue;
   if(tool==ROCKET)hand=V(.257f,0,1.49f)+X(aim).lin({sign>0?0.f:-.117f,sign>0?.274f:.474f,-.168f});
   if(tool==PACK)hand=V(.11f*sign,.43f,1.267f)+V(0,0,.36f*sinf(aim));
   if(fps&&!seated){
    if(jet<.05f&&gait<.1f)continue;
    float arm=jet+.46f*gait;
    hand=V(sign*(.264f+.04f*g),.365f-.149f*g*gait,.99f+arm*.435f+.065f*gait*sinf(ph*2.f));
    shoulder={.32f*sign,-.079f,1.07f};
   }
   V fore=hand-shoulder;
   if(len(fore)>.637f)hand=shoulder+unit(fore)*.637f;
   V elbowPole=lerp(V{sign*.25f,-.8f,-.79f},V{sign*.95f,-.42f,-.63f},pose);
   V elbow=hinge(shoulder,hand,.323f,.317f,elbowPole);
   if(!(fps&&bike)){
    ball(shoulder,{.104f,.116f,.113f},jacket);
   cylinder(shoulder,elbow,.107f,.082f,jacket,10);
   cylinder(lerp(shoulder,elbow,.32f),lerp(shoulder,elbow,.44f),.108f,.103f,CREAM,10);
    ball(elbow,{.084f,.089f,.087f},jacket);
   }
   cylinder(elbow,hand,.088f,.055f,jacket,10);
   cylinder(lerp(elbow,hand,.661f),lerp(elbow,hand,.791f),.071f,.069f,CREAM,10);
   cylinder(lerp(elbow,hand,.797f),lerp(elbow,hand,.903f),.068f,.064f,RUBY,10);
   int handPaint=seated||jet>.5f?INK:SKIN;
   float fan=pose*dance.finger[k];
   if(fan>.086f){
    auto palm=local(T(hand)*Y(dance.palm[k])*X(-.16f));
    palm.ball({},{.068f,.041f,.074f},handPaint);
    for(int i=0;i<4;i++){
     float dx=(i-1.5f)*.027f;
     V tip={dx*(1.f+.41f*fan),.023f,.041f+fan*(.105f-.016f*abs(i-1.45f))};
     palm.rod({dx,0,.031f},tip,.0148f,handPaint,7);palm.ball(tip,{.014f,.015f,.017f},handPaint,7,4);
    }
    palm.rod({-.043f*sign,.0f,.006f},{-.099f*sign,.02f,.063f},.024f,handPaint,7);
   }else{
    ball(hand,{.062f,.072f,.074f},handPaint,10,6);
    ball(hand+V(-sign*.045f,.019f,.025f),{.036f,.046f,.036f},seated||jet>.5f?AXLE:SKIN,8,5);
   }
   }
 }
};

