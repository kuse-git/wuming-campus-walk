const float PI=3.14159265;
uniform vec3 eye,sun,sunColor,skyLight,haze;
uniform float skyRotation,night,gold,skyMix,skyGain,tick,grow,fadeDist;
uniform sampler2D skya,skyb;
float sat(float a){return clamp(a,0.,1.);}
vec3 sat(vec3 a){return clamp(a,vec3(0.),vec3(1.));}
float hash12(vec2 p){
 vec3 p3=fract(vec3(p.xyx)*.1031);
 p3+=dot(p3,p3.yzx+33.33);
 return fract((p3.x+p3.y)*p3.z);
}
float lum(vec3 c){return dot(c,vec3(.2126,.7152,.0722));}
vec3 sky(vec3 d,float lod){
 vec2 st=vec2(.6+(atan(d.x,d.y)-skyRotation)*.15915494, .999-asin(clamp(d.z,-.99,.99999))*.63662);
 st.y=clamp(st.y,.0002,.995);
 vec3 A=textureLod(skya,st,lod).rgb;
 vec3 B=textureLod(skyb,st,lod).rgb;
 vec3 c=mix(A,B,skyMix)*skyGain;
 float nd=sat(dot(d,sun));
 float h=max(0.,d.z);
 vec3 nightc=vec3(.006,.021,.063)+vec3(.069,.100,.175)*exp(-h*7.);
 vec3 tint=mix(vec3(.9,1.047,1.17),mix(vec3(1.18,.63,.45),vec3(.78,.77,1.05),smoothstep(.07,.51,h)),gold);
 c*=tint;
 c+=vec3(.97,.63,.31)*gold*(.75*pow(nd,7.)+.51*exp(-7.*h));
 c=mix(c,c*.34+nightc,night);
 c=mix(haze*.94,c,smoothstep(-.021,.092,d.z));
 c+=sunColor*(pow(nd,220.)*.21+pow(nd,1300.)*.41+2.7*smoothstep(.99990,.999968,nd));
 return min(c,vec3(13.5));
}
vec3 atmos(vec3 c,vec3 ray,float dist){
 float elev=smoothstep(40.,1180.,eye.z);
 float f=sat(1.-exp(-pow(max(0.,dist-15.-eye.z*.38)/(fadeDist*(1.+elev*2.91)),1.32)*(.52+.48*max(-.48,ray.z))));
 f=max(f,smoothstep(922.,5460.,dist)*.73);
 f=max(f,smoothstep(4210.,9211.,dist));
 vec3 fog=haze*mix(vec3(.78,.88,1.0),vec3(.88,.84,.8),gold)+(sunColor*.39+vec3(.18,.065,.04)*gold)*(pow(max(dot(ray,sun),0.),6.)+.26);
 return mix(c,fog,min(.95,f*.91));
}
