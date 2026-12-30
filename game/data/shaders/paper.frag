#version 430 core
uniform sampler2D letters;
uniform sampler2D plan;
uniform sampler2D transition;
in vec2 tc;
in vec4 ink;
out vec4 frag;
void main(){
 vec4 c=ink;
 if(tc.x>3.5)c.rgb*=texture(transition,tc-vec2(4,0)).rgb;
 else if(tc.x>1.4)c.rgb*=texture(plan,tc-vec2(2,0),-.1).rgb;
 else if(tc.x>-.1)c.a*=texture(letters,tc,-.45).r;
 frag=c;
}
