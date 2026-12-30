#version 430
uniform mat4 vp;
uniform vec4 breaking, dent;
uniform float grow, tick,mode,turn;
out vec3 vBook;
in vec3 pos;
in vec3 normal;
#ifdef TREE
in vec4 data;
in vec4 base;
in vec4 info;
#else
in vec2 data;
#endif
out vec3 vPos;
out vec3 vNormal;
out vec4 vAux;
flat out float vMat;
float saturate(float x){return clamp(x,0.,1.);}
#ifdef ACTOR
#include actor.glsl
#endif
void main(){
 vec3 p=pos;
 vec3 n=normal;
 #ifdef TREE
 float ca=cos(info.z),sa=sin(info.z);
 mat2 rot=mat2(ca,sa,-sa,ca);
 p.xy=rot*p.xy*info.y;
 n.xy=rot*n.xy;
 if(data.x>=0.){
  p.x+=.008*sin(tick*1.7+base.x*.54+base.y*.33+p.z)*smoothstep(.1,.86,p.z);
  vMat=150.+info.x;
 }else {vMat=26.;}
 p=base.xyz+p*base.w;
 vAux=vec4(data.yz,data.w*(.74+.44*info.w),data.x);
 float b=.12+length(base.xy-vec2(0.,205.))*.00069;
 #else
 float b=data.y;
 vMat=data.x;
 vAux=vec4(0.,0.,1.,-2.);
 if(data.y>=512. && data.x>=1000.){
  float which=floor(data.x)-1000.;
  vec2 st=vec2(fract(data.x),fract(data.y))*4.;
  vMat=1000.+which; b=.52;
  vAux=vec4((vec2(mod(which,8.),floor(which/8.))+mix(vec2(.004,.014),vec2(.996,.986),st))/vec2(8.,32.),1.,-3.);
 }
 if(data.y>=200. && data.y<240.){
  float which=floor(data.y)-200.;
  vMat=floor(data.x);
  vAux=vec4((vec2(mod(which,8.),floor(which/8.))+vec2(fract(data.x)/.21875,1.-2.*fract(data.y)))/vec2(8.,4.),1.,2.);
  b=0.;
 }
 #endif
 #ifdef ACTOR
 animateActor(p,n,b);
 vAux.x=data.y;vAux.y=abs(rig.w);vAux.z=rig.z;
 vBook=vec3(pos.xz,0.);
 #else
 vBook=vec3(p.xy,b);
 if(mode>1.5 && mode<2.5){
  if(b>10.9 && b<15.){
   float sheet=b-11.;
   float x=p.x-216.;
   float t=clamp((turn-.092*sheet)/.7235,.0,1.);
   float s=t*t*(3.-2.*t);
   float k=sheet<.5?0.:sin(s*3.14159265)*.572*x/1248.;
   float a=s*3.14159265-k*(.96-.14*(p.y-236.)/750.);
   float co=cos(a),si=sin(a);
   float arc=abs(k)<.00001?1.:sin(k)/k;
   p.xz=mat2(co,si,-si,co)*vec2(x*arc,p.z)+vec2(216.,0.);
   n.xz=mat2(cos(a-k),sin(a-k),-sin(a-k),cos(a-k))*n.xz;
  }
  if(b<2.0){
   float radial=length(p.xy-vec2(.0,75.))*.00055;
   float t=smoothstep(.0,.37,grow-b*.66-.16*radial);
   #ifdef TREE
   t=smoothstep(.13,.53,grow-b*.715);
   #endif
   p.z=min(p.z,0.)+max(0.,p.z)*(.00004+mix(1.64,1.,smoothstep(5.04,5.626,tick))*t);
   p.z-=(1.-smoothstep(.005,.106,t))*1.2;
  }
 }else if(grow<2.0){
  float t=smoothstep(-.03,.38,grow-b);
  p.z=min(p.z,0.)+max(0.,p.z)*(.001+.999*t);
 }
 #endif
 #if !defined(TREE) && !defined(ACTOR)
 // The original vertices stay on the GPU. The same animation is used for the
 // scene, its reflection and the shadow pass. Every face keeps one motion seed.
 if(breaking.w>0.001 && mode<0.5){
  float seed=fract(sin(float(gl_VertexID/4)*.038731)*43671.47);
  float chipped=clamp(dent.w,0.,1.)*(1.-smoothstep(1.4,6.2,distance(dent.xyz,p)));
  float v=breaking.z;
  float delay=clamp(length(p.xy-dent.xy)*.00225,0.,.15);
  float t=clamp((v-delay)/(.82-delay+.12*seed),0.,1.);
  float tilt=sin(t*3.14159265);
  vec2 outward=normalize(p.xy-breaking.xy+vec2(.01));
  float angle=seed*6.2831853;
  vec2 shift=vec2(cos(angle),sin(angle));
  p.xy+=(outward*(.16+seed*1.07)+shift*(seed*.91))*tilt;
  p.xy+=shift*chipped*.22*tilt;
  p.z-=max(0.,p.z+1.4)*min(1.,t*t*1.22);
  p.z+=tilt*(seed*seed*1.33-.92);
  vAux.z*=1.-chipped*.56*tilt;
 }
 #endif
 vNormal=n;
 vPos=p;
 gl_Position=vp*vec4(p,1.);
}
