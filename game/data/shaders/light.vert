#version 430
in vec3 pos;
in vec2 kind;
uniform mat4 vp;
uniform vec3 eye;
uniform float night, focal;
out vec3 glow;
out float dist;
out float diam;
out float lamp;
void main(){
 vec4 p=vp*vec4(pos,1.);
 dist=p.w;
 gl_Position=p;
 float radius=kind.x;
 float f=clamp(focal/max(p.w,.1),.01,200.);
 float px=radius*f;
 lamp=kind.y;
 float cloth=clamp(3.3/max(p.w,.1),0.,1.);
 vec3 tint=kind.y>1.5?vec3(.5,.84,1.):mix(vec3(1.,.476,.155),vec3(1.,.748,.404),.54*fract(pos.x*.217+pos.y*.17));
 float brightness=radius*clamp(.18+px*.164,.18,1.)*(1.-cloth)*night;
 glow=tint*brightness*(kind.y>1.5?2.65:1.52);
 diam=clamp(9.+px*4.6,6.,72.);
 gl_PointSize=diam;
 if(p.w<.12||p.w>3200.)gl_Position=vec4(0,0,3,1);
}
