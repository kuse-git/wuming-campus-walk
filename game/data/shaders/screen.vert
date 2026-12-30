#version 430
out vec2 texcoord;
void main(){
 vec2 a=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));
 texcoord=a;
 gl_Position=vec4(a*2.-1.,.9999999,1.);
}
