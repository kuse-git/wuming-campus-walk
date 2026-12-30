#version 430
in vec3 vPos,vNormal;
flat in float vMat;
in vec4 vAux;
in vec3 vBook;
uniform float mode,turn;
uniform vec4 breaking, dent;
uniform sampler2DArray leaves;
#ifndef SHADOW
#include common.glsl
uniform mat4 sunNear, sunFar, sunWide;
uniform sampler2DShadow shadowA, shadowB,shadowC,shadowD;
uniform float castFoot,hasActors;
uniform mat4 motionMat;
uniform sampler2DArray mapset;
uniform sampler2D pigments,lightmap,bindingsMap;
uniform vec4 area;
uniform sampler2D plate,pennant,placards;
uniform vec3 biases;
uniform vec3 pilot;
uniform float lampPower;
uniform sampler2D mirrorTex;
uniform vec2 resolution;
uniform float hasReflection,cutPlane;
layout(location=0)out vec4 outcol;
float shadowTap(sampler2DShadow sh, mat4 matrix,vec3 p,vec3 n,float texel,float facing,int steps){
 vec4 sp=matrix*vec4(p+n*texel*.72+sun*(texel*(.25+.52*(1.-facing))),1.);
 vec3 u=.5*sp.xyz+.5;
 if(max(abs(u.x-.5),abs(u.y-.5))>.497||u.z>=1.||u.z<=0.)return -1.;
 vec2 ss=vec2(1.)/vec2(textureSize(sh,0));
 u.z-=.000002;
 if(steps<1)return texture(sh,u);
 vec2 w=ss*.665;
 float a=texture(sh,u+vec3(-w.x,-w.y,0))+texture(sh,u+vec3(w.x,-w.y,0));
 float b=texture(sh,u+vec3(-w.x,w.y,0))+texture(sh,u+vec3(w.x,w.y,0));
 return (a+b)*.25;
}
float shadow(vec3 p,vec3 n,float facing){
 float a=shadowTap(shadowA,sunNear,p,n,biases.x,facing,1);
 if(a<-.5)a=shadowTap(shadowB,sunFar,p,n,biases.y,facing,1);
 if(a<-.5)a=shadowTap(shadowC,sunWide,p,n,biases.z,facing,0);
 if(hasActors>.5){
  float b=shadowTap(shadowD,motionMat,p,n,castFoot,facing,1);
  if(b>=0.)a=a<0.?b:min(a,b);
 }
 return a<0.?1.:a;
}
vec3 tex(float id,vec2 st){return texture(mapset,vec3(st,id)).rgb;}
vec3 tone(float m){return texelFetch(pigments,ivec2(int(m),0),0).rgb;}
#endif
void main(){
 bool isbook=mode>1.5 && mode<2.5;
 if(isbook && vBook.z<2. && max(abs((vPos.x-216.)/1101.),abs((vPos.y-236.)/603.))>1.)discard;
 vec4 leaf=vec4(0.);
 #ifdef TREE
 if(vAux.w>=-.1){
  leaf=texture(leaves,vec3(vAux.xy,vAux.w));
  if(leaf.a<.365)discard;
 #ifndef SHADOW
 if(mode<.1 && distance(eye,vPos)<min(5.6,distance(eye,pilot)+.2)){
  float d=length(vPos-pilot)*.23;
  if(hash12(floor(gl_FragCoord.xy))>smoothstep(.72,1.52,d)*.35)discard;
 }
 #endif
 }
 #endif
 #ifndef SHADOW
 vec3 p=vPos;
 gl_FragDepth=log2(1.+1./gl_FragCoord.w)*.06961;
 if(cutPlane>0.5 && p.z<.128)discard;
 bool portal=abs(vBook.z-80.)<.05;
 if(portal && p.y<396.87)discard;
 #ifdef ACTOR
 portal=false;
 #endif
 if(mode<.1&&vMat<150.&&eye.y>125.&&eye.y<396.81&&abs(eye.x)<134.&&p.y>=396.83&&p.y<436.7&&abs(p.x)<52.){
  vec3 crosspoint=mix(eye,p,(396.81-eye.y)/(p.y-eye.y));
  bool aperture=abs(crosspoint.x)<2.882 && crosspoint.z>4.984 && crosspoint.z<8.583;
  if(portal!=aperture)discard;
 }
 vec3 V=eye-p;
 float dist=length(V);V/=dist;
 vec3 N=normalize(vNormal);
 if(dot(vNormal,vNormal)<.000001)N=vec3(0,0,1);
 if(dot(N,V)<0.&&(vMat<149.))N=-N;
 vec3 an=abs(N);
 vec2 uv=an.z>max(an.y,an.x)?p.xy:(an.y>an.x?vec2(p.x,-p.z):vec2(p.y,-p.z));
 vec3 R=reflect(-V,N);
 float facing=max(0.,dot(N,sun));
 float vis=shadow(p,N,facing);
 vec3 base;float ao=1.;vec3 emit=vec3(0.);
 float fres=pow(1.-sat(dot(N,V)),4.);
 float skyAmt=.67+.31*N.z;
 float shine=.035;
 vec3 reflection=vec3(0.);
 int m=int(round(vMat));int family=0;
 if(m>=1000){
  vec3 ink=texture(placards,vAux.xy).rgb; base=ink*ink;emit=base*(.21+.68*night);
  shine=.016;
 }else if(m>=150&&m<=159){
  float name=float(m-150);
  vec3 tint=name<.5?vec3(.353,.535,.197):name<1.5?vec3(.261,.486,.243):name<2.5?vec3(.5,.612,.239):name<3.5?vec3(.324,.488,.156):name<4.5?vec3(.574,.692,.217):vec3(1.12,.18,.169);
  base=tint*tint*pow(max(.23,leaf.g*1.637),1.66)*vAux.z;
  if(name>4.5)base=mix(vec3(.066,.157,.021),base,smoothstep(.77,1.04,vAux.z));
  facing=.47+.53*dot(N,sun);
  skyAmt=.78+.24*N.z;shine=.001;
  ao=clamp(vAux.z,.44,1.06);
  base*=1.19+.58*max(dot(-V,sun),0.);
  base*=vec3(.914,1.047,.956);
  float translucent=smoothstep(.29,.984,dot(-V,sun));
  emit+=sunColor*vec3(.176,.232,.035)*translucent*leaf.g*vis;
 }else{
  vec4 meta=texelFetch(pigments,ivec2(m,0),0);
  vec4 extra=texelFetch(pigments,ivec2(m,1),0);
  family=int(round(meta.w));base=meta.xyz;
  if(extra.x>-.5){
   vec3 texval=tex(extra.x,uv*extra.y);
   float gray=lum(texval)*1.82;
   base*=mix(1.,gray,family==9?.76:.63);
   if(family==9||family==10){
    float var=tex(extra.x,uv*.019).g;
    base*=.7+.64*var;
    if(family==9)base*=mix(vec3(.69,.78,.95),vec3(1.09,1.06,.96),sat(tex(extra.x,uv*.0031).r*1.4));
   }
  }
  if(family==2||family==3){
   float room=hash12(floor(uv/vec2(4.12,3.91)));
   float rows=abs(fract(uv.y*.2375)-.5);
   float blinds=smoothstep(.44,.491,rows);
   vec3 bg=sky(normalize(vec3(R.xy,max(.012,R.z+.028))),2.1);
   if(R.z<.024)bg=mix(vec3(.021,.052,.046),bg,smoothstep(-.13,.05,R.z));
   base*=.11+.52*room;
   reflection=bg*(.082+.159*room+.38*fres)*(1.-.43*blinds);
   reflection*=.53+.47*vis;
   shine=.26;
   float on=smoothstep(1.01-room,1.14-room,night*.68+.07)*smoothstep(.1,.49,night);
   emit=on*mix(vec3(1.42,.745,.251),vec3(1.04,1.26,1.63),pow(hash12(floor(uv/vec2(3.66,3.84))+4.88),3.))*(.12+.8*room*room)*(1.-.45*blinds);
   if(family==3)emit*=.69;
  }
  if(family==1||family==4){
   shine=family==4?.38:.19;
   reflection=sky(R,4.)*(.053+fres*.16)*(.57+.43*vis);
   if(family==4){reflection*=vec3(1.,.64,.33);emit=vec3(1.,.45,.14)*(.035+1.64*night);}
  }
  if(family==5)emit=base*(.12+2.1*night)+vec3(1.,.41,.12)*night*.17;
  if(family==6)emit=base*(.09+3.72*night);
  if(family==7)emit=base*(.48+6.*night);
  if(family==13){emit=vec3(1.6,.66,.12)*(.54+1.8*night);shine=.42;}
  if(family==14){
   shine=.032;
   reflection=sky(R,3.4)*(.031+.13*fres)*(.36+.64*vis);
  }
  if(family==12)facing=.18+.82*abs(dot(N,sun));
  if(family==11){
   vec2 a=uv;
   float w1=tex(0.,uv*.067+vec2(tick*.041,.0)).x-.5;
   float w2=tex(0.,uv*.124+vec2(-tick*.033,tick*.02)).x-.5;
   float rip=.0024*sin(4.9*a.x+3.*a.y+tick*1.25)+.004*sin(6.3*a.y+.9*a.x-tick*1.32);
   N=normalize(vec3(w1*.24,w2*.24+rip,1.));R=reflect(-V,N);
   vec3 env=sky(R,1.4);
   if(hasReflection>.5){
    vec2 uv=gl_FragCoord.xy/resolution;
    vec2 coord=clamp(vec2(uv.x,1.-uv.y)+vec2(w1*.178,w2*.20+rip*2.7)*.33,vec2(.002),vec2(.998));
    env=textureLod(mirrorTex,coord,1.).rgb;
   }
   fres=pow(1.-sat(dot(N,V)),3.);
   reflection=env*(.51+.42*fres);
   base*=.41*(1.-fres);
   shine=.63;
  }
  if(family==15){
    ao=.58+N.z*.38;
    base=mix(base,vec3(.043,.098,.063),.37);
    base*=.51+tex(4.,p.xy*.015).r*.56+tex(2.,p.xz*.12).r*.41;
   }
  if(family==18){
   vec2 c=fract(uv*vec2(.42,.28));
   float w=step(.23,c.x)*step(.26,c.y);
   base=mix(vec3(.29,.256,.211),base*.62,w);
   emit=vec3(.96,.72,.38)*night*w*step(.68,hash12(floor(uv*vec2(.42,.28))))*.74;
  }
  if(family==16){emit=vec3(.12,.11,.081);}
 }
 vec3 spec=sunColor*min(3.,pow(sat(dot(R,sun)),family==2?142.:52.)*shine*2.)*vis;
 vec2 aerial=(p.xy-area.xy)/area.zw;
 vec3 bake=textureLod(lightmap,aerial,clamp(log2(.0025*dist),0.,4.)).rgb;
 if(any(greaterThan(abs(aerial-.5),vec2(.5))))bake=vec3(1.,0.,0.);
 float gAO=mix(bake.r,1.,smoothstep(0.,10.1,p.z)); if(mode>.5&&mode<1.5) gAO=1.;
 vec3 lit=skyLight*skyAmt*(.7+.26*vis)*gAO+sunColor*(facing*vis*(.63+.37*gAO)+(.018+.04*N.z)*gAO);
 vec3 C=base*lit*ao+emit+spec+reflection;
 if(family==8)C+=sky(R,4.3)*(.005+.038*fres)*(.36+.64*vis);
 if(night>.03 && m<150 && family!=11 && family!=15){
  float up=1.-smoothstep(0.,9.,max(0.,p.z));
  float sideLight=.35+.65*pow(.5+.5*cos((p.x+p.y)*1.56),6.);
  float lamp=1.819*bake.g;
  float pool=lamp*(family==9?.29:1.);
   C+=base*pow(night,1.31)*vec3(1.74,.93,.37)*(up*sideLight*.75*(1.-an.z)*min(1.,.093+pool*2.)+pool*.79*an.z*up);
   if(family==8) C+=pow(lamp,2.)*fres*night*.092*vec3(1.,.56,.3);
 }
 if((mode>.5 && mode<1.5)||portal){
  if(portal)p-=vec3(0.,408.6,4.88);
  float hall=1.-step(31.,p.x);
  float r=length(p.xy);
  float open=1.-smoothstep(4.5,12.,r);
  float down=pow(sat(.5+.5*N.z),2.);
  vec3 indirect=vec3(.524,.466,.422)*(.67+.32*down);
  if(hall>.5){
   float iy=1.-smoothstep(4.,13.,abs(p.y));
   float ochre=sin((p.z-.92)*1.36)*.135;
   float litSide=1.-smoothstep(5.,13.,r);
   indirect*=.82+litSide*.28+ochre;
   indirect+=vec3(.31,.387,.51)*open*(.187+.65*down+.25*max(0.,dot(N.xy,normalize(-p.xy+.0001))))*(1.+smoothstep(6.,25.,p.z)*.79);
   indirect+=vec3(.167,.164,.145)*(1.-smoothstep(.04,1.61,abs(mod(p.z+.52,4.62)-4.46)));
   indirect+=vec3(.33,.26,.196)*pow(max(0.,cos(p.x*2.34)*cos((p.y+1.)*1.9)),5.)*smoothstep(7.,10.,r);
   if(r>6.&&p.z>5.)indirect*=.49;
  }else{
   indirect=mix(vec3(.17,.191,.237),vec3(.55,.54,.505),smoothstep(49.,65.,p.x));
   indirect*=.58+.39*down+.21*dot(N,vec3(.753,.36,0.));
   indirect+=vis*facing*vec3(1.96,1.38,.73);
  }
  C=base*indirect+reflection*.16;
  if(family==19){
   C=vec3(.108,.127,.139)*(.7+.32*fres+.174*sin(p.x*4.))*smoothstep(3.,18.,r)+vec3(.017,.024,.029);
  }
  if(family==21){
   vec2 seam=abs(fract(p.xy*.833333)-.5);
   float grid=1.-.19*smoothstep(.497,.4999,max(seam.x,seam.y));
   C=mix(base,vec3(.614,.596,.578),.61)*indirect*grid;
   if(hasReflection>.5){
    vec2 xy=gl_FragCoord.xy/resolution;
    vec2 coord=clamp(vec2(xy.x,1.-xy.y),vec2(.002),vec2(.998));
    vec3 floorR=textureLod(mirrorTex,coord,1.6).rgb;
    C=mix(C,floorR,.184+.238*fres);
   }
  }
  if(family==22)C*=.971+.029*sin(p.y*1.84);
  if(family==23){
   vec3 ray=normalize(vec3(.35,.42,.84));
   C=mix(vec3(1.71,1.864,2.),vec3(1.12,1.337,1.66),sat(r*.148));
   C+=4.7*exp(-.641*dot(p.xy-vec2(-.49,1.24),p.xy-vec2(-.49,1.24)));
  }
  if(family==24)C=vec3(4.18,3.72,3.54);
  if(family==25){
   if(an.z>.5)C=mix(C,vec3(.84,.74,.64)*indirect,.93);
   if(an.x>.5)C*=.54;
   if(vAux.w>1.){
    float mask=texture(bindingsMap,vAux.xy).r;
    float t=fract(vAux.y*4.);
    bool lib=t>.85&&t<.971;
    if(lib)C=mix(C,vec3(.91,.839,.7)*indirect,.96);
    C=mix(C,indirect*((lum(base)>.35||lib)?vec3(.021,.025,.029):vec3(1.46,1.12,.62)),mask);
   }
  }
  if(family==7||family==5||family==6||family==13)C+=emit*1.28;
 }
 if(m>=160&&m<208){
   vec4 mdat=texelFetch(pigments,ivec2(m,0),0);
   float glow=mdat.a>=40.?mdat.a-40.:0.;
   float rim=pow(1.-sat(dot(N,V)),2.8);
   vec3 metal=sky(R,4.0)*(.028+.087*rim)*(.45+.55*vis);
   C=base*(lit*.89+vec3(.145,.153,.179)+vec3(.034,.054,.064)*N.z);
   C+=sunColor*(.115*pow(sat(dot(R,sun)),48.)*vis)+rim*vec3(.041,.063,.088);
   if(mdat.a==1.)C+=metal*2.3;
   if(mdat.a==2.)C=base*.45+metal*3.8;
   if(mdat.a>=40.)C=base*(.86+glow);
  }
  if(mode<.1 && night>.01){
  if(abs(p.x)<46. && abs(p.y)<3. && p.z>.4){
   float r=pow(night,1.45);
   float up=pow(.55+.45*cos(p.x*1.026),2.);
   float end=clamp((p.z-4.)/10.,.0,1.);
   C+=base*vec3(1.25,.74,.354)*(.152+.244*up+.207*end)*r;
   if(family==7)C*=1.28;
  }
  if(abs(p.x)<9. && abs(p.y+21.35)<1.4 && p.z>.58){
   if(m==12)C=vec3(.51,.019,.001)*(1.26+night);
   else C+=base*vec3(.434,.294,.164)*night;
  }
  if(abs(p.x)<54. && abs(p.y-401.)<2.64 && p.z>4.){
   vec2 aux=abs(vec2((abs(p.x)-28.)/16.3,(p.z-17.)/12.45));
   C+=base*night*vec3(.76,.445,.243)*(.108+.219*max(0.,1.-aux.x)+.14*smoothstep(27.,35.,p.z))*(1.-abs(N.z));
   if(m==12)C+=night*vec3(.31,.013,.003);
  }
  if(family==8 && p.z<.14)C+=sky(R,4.)*(.066+.21*fres)*night;
 }
 if(isbook){
  vec2 rest=vBook.xy;
  vec2 st=rest*.01;
  vec2 window=(p.xy+vec2(-216.,-236.))*vec2(.00061,.00112);
  float vign=max(.025,exp(-.88*dot(window,window)));
  vec3 cool=vec3(.092,.112,.154)*.74;
  vec3 beam=vec3(1.52,1.12,.597)*(.33+.976*vign);
  float lam=dot(N,sun);
  float soft=exp(-.72*pow(window.x+window.y*.6+.16,2.));
  vec3 irradiance=(.4+.65*soft)*(.79+.198*vign)*(cool*(.73+.25*N.z)+vec3(.177,.137,.125)+beam*(.22*.51+.83*vis*max(0.,lam)));
  float micro=tex(0.,rest*.053).x-.5;
  vec3 halfvec=normalize(V+sun+vec3(micro*.19,0.,-.01));
  float regal=pow(sat(dot(N,halfvec)),44.)*vis;
  vec3 glint=vec3(1.46,1.,.44)*regal;
  if(vBook.z>9.){
   C=base*irradiance;
   if(family==27){
    vec2 f=rest*.69;
    float woven=.97+.033*cos(f.x)*cos(f.y);
    C=base*irradiance*woven*(.656+.29*micro)+glint*.117+vec3(.032,.013,.008)*fres;
   }
   if(family==29){
    float u=rest.x*.00111-rest.y*.00064;
    float streak=.017/(.017+pow(abs(u+.273-.69*tick),2.));
    float local=sat(N.z+.09);
    C=(base*irradiance*(1.47+.62*local)+vec3(.12,.045,.002))*(.77+.32*micro)+glint*3.56;
    C+=vec3(1.19,.706,.27)*streak*(.51+.87*vis);
   }
   if(family==30||family==32){
    float variation=tex(1.,rest*.014).x-.5;
    vec2 mark=vBook.z>13.5?vec2(432.-rest.x,rest.y):rest;
    vec2 paperuv=(mark+vec2(1032.,518.))/vec2(2496.,1508.);
    float ink=family==30?texture(plate,paperuv).r:.0;
    float spine=1.-.57*exp(-.0111*abs(rest.x-216.));
    C=(mix(vec3(.91,.766,.552),vec3(.064,.108,.099),ink)*(.962+.11*variation)*irradiance)*spine;
    if(family==30){
     C*=.95+.05*vis;
     float limit=smoothstep(.92,.999,max(abs((p.x-216.)/1190.),abs((p.y-236.)/696.)));
     C*=1.-.05*limit;
     float d=length(p.xy-vec2(0.,72.))*.00078;
     float band=1.-smoothstep(.002,.041,abs(grow-d+.075));
     C+=vec3(3.69,1.78,.495)*(band*ink);
     if(ink>.024)C*=1.-.49*(1.-smoothstep(.22,.58,grow));
    }
   }
   if(family==28)C=base*irradiance*(.93+.136*sin(p.z*2.71)); 
   if(family==31){
    float grain=tex(5.,vec2(.00031*p.x,.0017*p.y)).r;
    C=pow(max(vec3(.001),base),vec3(.94))*vec3(.99,1.18,1.36)*(.44+.89*grain)*irradiance;
    C+=glint*.062;
    C*=1.-.61*exp(-.008*max(0.,max(abs(p.x-216.)-1285.,abs(p.y-236.)-778.)));
   }
   if(family==34)C+=regal*vec3(.63,.766,.817)+vec3(.042,.071,.125)*fres;
  }else{
   float distfront=length(p.xy-vec2(0.,72.))*.000586;
   vec3 porcelain=vec3(.981,.879,.723);
   if(m==3||m==4||m==5||m==30||m==12)porcelain=vec3(.732,.222,.104);
   if(m==6||m==45||m==46||m==10||m==7)porcelain=vec3(.146,.243,.277);
   if(family==2||family==3)porcelain=vec3(.083,.213,.226);
   if(family==9)porcelain=vec3(.449,.519,.248);
   if(family==11)porcelain=vec3(.079,.36,.42);
   if(family==8)porcelain=vec3(.376,.373,.298);
   if(m>=150||m==24||m==25)porcelain=vec3(.112,.294,.158)*ao;
   C=porcelain*irradiance*(.74+.26*gAO);
   float reveal=smoothstep(.0,.49,grow-vBook.z*.66-.16*distfront);
   float gild=4.*reveal*(1.-reveal);
   C=mix(C,vec3(1.19,.586,.163)*(irradiance+vec3(.391,.184,.026)),gild);
   C+=glint*.05;
  }
 }else if(grow<2.){
  float z=sat((p.z+.5)*.17);
  C=mix(vec3(.77,.625,.404)*lit, C,smoothstep(.45,1.7,grow+z*.18));
 }
 #ifdef ACTOR
 if(vAux.y>2.5 && vAux.y<3.5 && family==3)C=base*lit*ao+reflection+spec+.022*emit;
 if(vAux.y>4.5 && vAux.y<5.5){
  vec2 st=vec2((vBook.x-.15)/3.23,(-vBook.y-.85)/.63);
  if(vAux.z>.8)st=vec2((vBook.x-1.02)/1.47,(-vBook.y-.43)/1.47);
  float shape=0.;
  if(min(st.x,st.y)>.0&&max(st.x,st.y)<1.)shape=texture(pennant,vec2(st.x,(st.y+(vAux.z>.8?0.:1.))*.5)).r;
  C=mix(C+.045*vec3(.55,.013,.008),vec3(.93,.807,.58)*(lit+vec3(.14)),shape);
 }
 if(vAux.y>3.5 && vAux.y<4.5){
  if(family==13) C=vec3(3.37,1.53,.321)*max(.2,vAux.z);
  else if(m==3||m==12)C=C*1.5+vec3(.24,.013,.006);
  else C+=vec3(.206,.133,.049)*(.35+.65*vis)+vec3(.31,.129,.03)*(fres*.7+night*.76)*vAux.z;
 }
 #endif
 if(!isbook){
   if(night>.03 && lampPower>0.){
    vec3 dP=pilot-p;
    C+=base*vec3(1.28,1.05,.76)*(night*lampPower*(.29+.71*abs(dot(N,normalize(dP+.0001))))/(1.+.21*dot(dP,dP)));
   }
   #if !defined(TREE) && !defined(ACTOR)
   if(breaking.w>.001){
    vec3 delta=p-dent.xyz;
    float radius=length(delta);
    if(radius<5.2){
     // Branching seams spread across the impacted panels. Reuse the same
     // procedural field on adjacent surfaces so lettering stays in place.
     vec2 uv=vec2(delta.x+delta.y*.93,delta.z-.12*delta.y);
     float arc=atan(uv.y,uv.x+.0001);
     float jitter=sin(radius*17.+sin(arc*7.))*.37+sin(radius*47.)*.11;
     float seam=abs(sin(arc*4.5+sin(arc*6.)*.54+jitter))*radius;
     float split=1.-smoothstep(.012,.095+dist*.0014,seam);
     float strength=1.-smoothstep(.21,3.1+sin(arc*5.)*.87,radius);
     float flare=sat((dent.w-.5)*1.73)*(1.-smoothstep(.0,.52,breaking.z));
     C=mix(C,vec3(.024,.017,.011),.9*split*strength);
     C+=vec3(1.89,.712,.12)*strength*(split*(.35+flare)+.21*flare);
    }
    if(breaking.z>0.){
     float wave=abs(p.z-breaking.w*(1.05-1.86*breaking.z));
     C+=vec3(.39,.17,.043)*(1.-smoothstep(.0,2.85,wave));
    }
   }
   #endif
   C=atmos(C,-V,dist);
  }
 else if(vBook.z>9. && p.y>810.){
  float edge=smoothstep(817.,1065.,p.y)*smoothstep(4.93,5.638,tick);
  C=mix(C,haze*.897,edge);
 }
 outcol=vec4(C,dist);
 #endif
}
