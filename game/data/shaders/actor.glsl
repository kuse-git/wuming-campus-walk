in vec4 row0,row1,row2,rig;
uniform float clockTime;
void spin(inout vec3 p,inout vec3 n,vec2 pivot,float ang){
 mat2 a=mat2(cos(ang),sin(ang),-sin(ang),cos(ang));
 p.yz=pivot+a*(p.yz-pivot); n.yz=a*n.yz;
}
void bank(inout vec3 p,inout vec3 n,float pivot,float ang){
 mat2 a=mat2(cos(ang),sin(ang),-sin(ang),cos(ang));
 p.xz=vec2(pivot,0.)+a*(p.xz-vec2(pivot,0.));n.xz=a*n.xz;
}
void animateActor(inout vec3 p,inout vec3 n,float part){
 float si=sign(part);
 float b=abs(part);
 float ph=rig.x;
 int k=int(rig.w+.1);
 if(k==4){ // goose
  if(b>100.5){
   float s=abs(p.x);
   float v=rig.y*(.394*sin(ph)+.043*sin(2.*ph))+.12;
   float tail=rig.y*(.28*sin(ph-.87)-.155);
   if(s>.42)bank(p,n,.413*si,si*tail);
   bank(p,n,.09*si,si*v);
  }
 }
 else if(k==5){ // fabric
  float t=p.x*.283;
  float v=sin(5.2*t-3.82*clockTime+ph)+.27*sin(13.*t-6.*clockTime+ph*2.0+p.z*1.2);
  float h=sin(t*3.48-3.14*clockTime+ph);
  p.y+=t*(.39+.48*v);
  p.z+=t*(.148*h+.204*t-.248);
  p.x-=t*t*(.25+v*.094);
  n=normalize(vec3(.39*t*cos(5.2*t-3.82*clockTime+ph),-1.,-.07*h));
 }else if(k<3 && b<8.5){
  bool run=k==1,ride=k==2;
  float cyc=fract(ph/6.2831853+(si>0.?.5:0.));
  float u=fract(ph/3.14159265);
  float stance=run?.327:.551;
  float move=clamp(cyc/stance,0.,1.);
  float swing=clamp((cyc-stance)/(1.-stance),0.,1.);
  float swing0=sin(swing*3.1415926);
  float stride=run?.395:.31;
  float y=stride*(1.-2.*move+2.*smoothstep(0.,1.,swing));
  float z=.087+(run?.347:.129)*swing0*swing0;
  float foot=.061*cos(cyc*6.283)-.56*swing0;
  float hipy=ride?-.183:0.;
  float hipz=run?.805-.064*cos((u-.28)*6.28318):.862-.025*cos((u+.03)*6.28318);
  if(run){
   y+=swing0*(.04-.305*cos(swing*3.14))-.052;
   foot-=.61*swing0;
  }
  if(ride){
   y=-.189+.166*cos(cyc*6.283);z=.398+.155*sin(cyc*6.283);
   hipz=.949+.007*sin(2.*ph);foot=-.086+.117*sin(ph); 
  }
  vec2 shift=vec2(hipy,hipz-.907);
  if(b>.5&&b<3.5){
   const float a=.402;const float c=.416;
   float h=length(vec2(y-hipy,z-hipz));
   float phi=atan(y-hipy,hipz-z);
   float beta=acos(clamp((a*a+h*h-c*c)/(2.*a*h),-1.,1.));
   float gamma=acos(clamp((c*c+h*h-a*a)/(2.*c*h),-1.,1.));
   float A=phi+beta,B=phi-gamma;
   if(b>2.5)spin(p,n,vec2(0.,.089),foot-B);
   if(b>1.5)spin(p,n,vec2(0.,.505),B-A);
   spin(p,n,vec2(0.,.907),A);
  }else{
   float lean=ride?-.291:(run?-.178:-.034);
   if(b>3.5){
    float arm=-(run?.70:.371)*cos(cyc*6.283-.144)-(run?.56:.14);
    float bend=run?1.52:.352-.128*cos(cyc*6.283);
    if(ride){arm=.761;bend=.976;}
    if(b>4.5)spin(p,n,vec2(.006,1.086),bend);
    spin(p,n,vec2(0.,1.361),arm);
   }
   spin(p,n,vec2(0.,.907),lean);
   p.x+=run?.026*sin(ph):.013*sin(ph);
  }
  p.yz+=shift;
 }
 mat3 frame=transpose(mat3(row0.xyz,row1.xyz,row2.xyz));
 p=frame*p+vec3(row0.w,row1.w,row2.w);
 n=normalize(frame*n);
}

