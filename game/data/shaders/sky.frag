#version 430
#include common.glsl
layout(location=0)out vec4 outcol;
in vec2 texcoord;
uniform mat3 rays;
uniform float mode;
void main(){
 vec3 dir=normalize(rays*vec3(texcoord*2.-1.,1.));
 vec3 c=sky(dir,0.);
 if(mode>1.5 && mode<2.5)c=mix(vec3(.051,.017,.012)*(.74+.28*smoothstep(-.13,.42,dir.z)),c,smoothstep(4.953,5.58,tick));
 outcol=vec4(c,19200.);
}
