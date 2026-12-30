#version 430 core
in vec2 pos;
in vec2 uvIn;
in vec4 colorIn;
uniform vec2 display;
out vec2 tc;
out vec4 ink;
void main(){
 tc=uvIn;ink=colorIn;
 gl_Position=vec4((pos/display*2.-1.)*vec2(1.,-1.),0.,1.);
}
