#version 430
in vec3 glow;
in float dist;
in float diam;
in float lamp;
out vec4 outcol;
void main(){
 vec2 q=gl_PointCoord-.5;
 float d=length(q);
 if(d>.5)discard;
 float i=exp(-12.1*d)*.27+exp(-26.6*d)*.86+exp(-d*d*570.)*4.41;
 if(lamp>1.5)i+=exp(-abs(q.y)*95.-abs(q.x)*4.1)*.82;
 outcol=vec4(glow*i,0.);
 gl_FragDepth=log2(1.+max(.002,dist-.23))*.06961;
}
