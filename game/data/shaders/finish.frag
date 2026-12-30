#version 430
in vec2 texcoord;
out vec4 outcol;
uniform sampler2D img;
uniform vec2 size;
uniform vec3 sun;
uniform mat3 rays;
uniform float brightness,night,quality,fly,clockTime,vignette,fade;
float luma(vec3 c){return dot(c,vec3(.299,.587,.114));}
vec3 tonemap(vec3 x){
 x=max(x*brightness,vec3(.0));
 return clamp((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14),0.,1.);
}
float hash(vec2 p){return fract(52.982*sin(dot(p,vec2(7.043,13.573))));}
vec3 rgb(vec2 uv){return textureLod(img,uv,0.).rgb;}
void main(){
 vec2 uv=texcoord,stepx=1./size,p=uv*2.-1.;
 vec4 mid=texture(img,uv);
 vec3 c=mid.rgb;
 vec2 wd=vec2(stepx.x,0.),ht=vec2(0.,stepx.y);
 vec4 n=textureLod(img,uv+ht,0.),s=textureLod(img,uv-ht,0.),e=textureLod(img,uv+wd,0.),w=textureLod(img,uv-wd,0.);
 float l=luma(c),lo=min(min(luma(n.rgb),luma(s.rgb)),min(luma(w.rgb),luma(e.rgb))),hi=max(max(luma(n.rgb),luma(s.rgb)),max(luma(w.rgb),luma(e.rgb)));
 // Luma-guided edge resolve; avoid softening low-contrast textures.
 vec2 d=vec2(luma(n.rgb)-luma(s.rgb),luma(w.rgb)-luma(e.rgb));
 vec2 dir=stepx*clamp(d/(min(abs(d.x),abs(d.y))+.044+lo*.024),vec2(-2.),vec2(2.));
 vec3 sm=(rgb(uv+dir*.34)+rgb(uv-dir*.34))*.5;
 float span=max(l,hi)-min(l,lo);
 vec3 nearmean=(n.rgb+s.rgb+w.rgb+e.rgb)*.25;
 c=mix(c,mix(sm,nearmean,.27),.69*smoothstep(.021+.04*l,.115+.27*l,span));
 if(quality>0.1&&mid.a<360.&&mid.a>.04){
  vec3 P=normalize(rays*vec3(p,1.))*mid.a;
  vec3 N=normalize(cross(dFdx(P),dFdy(P))+1.e-7);
  float r=clamp(size.y*.41/max(2.,mid.a),3.,24.);
  vec2 of=vec2(.42,.91);float oc=0.;
  for(int k=0;k<7;k++){
   of=mat2(-.736,.677,-.677,-.736)*of;
   vec2 u=uv+of*(1.42+r*(float(k)+.48)*.135)*stepx;
   vec4 tap=textureLod(img,u,0.);
   vec3 delta=normalize(rays*vec3(u*2.-1.,1.))*tap.a-P;
   float dist=length(delta);float z=max(0.,dot(N,delta)/(dist+.001)-.12);
   oc+=z*max(0.,1.-dist/(.14+mid.a*r/size.y*1.98));
  }
  c*=clamp(1.-oc*.163,.57,1.);
 }
 vec3 glow=textureLod(img,uv,3.2).rgb;
 vec3 glow2=textureLod(img,uv,5.5).rgb;
 c+=max(vec3(0.),glow-.76)*(.139+night*.20)+max(vec3(0.),glow2-.54)*(.085+.25*night);
 vec3 ray=normalize(rays*vec3(p,1.));
 float facing=max(0.,dot(ray,sun));
 c+=(.032+smoothstep(600.,1800.,mid.a)*.14)*pow(facing,16.)*vec3(1.25,.82,.46)*(1.-night);
 float rad=dot(p,p);
 if(fly>0.001){
  float g=pow(abs(p.x)*.68+abs(p.y)*.27,3.);
  vec3 smear=rgb(uv-.009*p)+rgb(uv-.018*p)+rgb(uv-.026*p);
  c=mix(c,smear/3.,fly*g*.52);
  float seed=hash(vec2(floor(atan(p.y,p.x)*318.),1.));
  float k=pow(max(0.,sin(length(p)*(.7+5.*seed)-clockTime*9.)),4.)*smoothstep(.65,1.43,length(p));
  c+=vec3(.22,.37,.48)*k*step(.93,seed)*fly*.49;
 }
 vec3 a=tonemap(c*max(.65,1.0-.098*rad*vignette));
 a=mix(vec3(luma(a)),a,1.075);
 a=pow(clamp(a,0.,1.),vec3(.454545));
 a*=mix(vec3(.988,1.013,1.055),vec3(1.038,1.003,.958),luma(a));
 a=mix(a,a*a*(3.-2.*a),.077);
 a+=vec3(.009,.021,.033)*(1.-a)*(1.-a);
 a+=(hash(gl_FragCoord.xy)-.5)*.0038;
 outcol=vec4(mix(vec3(.028,.073,.1),a,fade),1.);
}

