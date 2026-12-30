#pragma once
#include "play.hpp"
namespace ui {
struct Tint{
 float r=0,g=0,b=0,a=0;
 Tint()=default;
 Tint(uint32_t v,float opacity=1):r((v>>16&255)/255.f),g((v>>8&255)/255.f),b((v&255)/255.f),a(opacity){}
 Tint operator*(float op)const{auto t=*this;t.a*=op;return t;}
};
const Tint ivory=0xfff8e8,white=0xffffff,ice=0xcddee1,dim=0x91afbb,foam=0x67e7cf,ocean=0x124854,dark=0x081b24,deep=0x0b2530,black=0x030d14,sun=0xffc556,pale=0xffdf9b,poppy=0xff6d59,blue=0x066d86,forest=0x0c645e;
struct Pt{P2 p,uv;Tint color;};
struct Glyph{int tag,unicode;float x,y,w,h,advance,left,top,em;};
struct Box {
 float x,y,w,h;
 bool hit(P2 m)const{return m.x>=x&&m.x<=x+w&&m.y>=y&&m.y<=y+h;}
 float cx()const{return x+.5f*w;}float cy()const{return y+.5f*h;}
};
static int decode(const char*&s){
 unsigned u=(unsigned char)*s++;
 if(u<128)return u;
 int n=u<224?1:u<240?2:3;u&=(1<<(6-n))-1;
 while(n--&&*s)u=(u<<6)|(*s++&63);return int(u);
}
struct Paper{
 GLuint font=0,plan=0,vao=0,vbo=0,page=0;int screenW=0,screenH=0;
 Program program;
 unordered_map<int,Glyph> glyphs[4];vector<Pt> v;
 float W=1280,H=720,iw=1,ih=1,scale=1;
 void init(){
  font=imageTex("data/letters.png",true);
  plan=imageTex("data/map.png");
  ifstream info("data/letters.info");
  int w,h;check(bool(info>>w>>h),"Bad letter atlas");iw=1.f/w;ih=1.f/h;
  Glyph g;
  while(info>>g.tag>>g.unicode>>g.x>>g.y>>g.w>>g.h>>g.advance>>g.left>>g.top>>g.em)
   glyphs[g.tag][g.unicode]=g;
  program.create("paper.vert","paper.frag");program.use();program.tex("letters",0);program.tex("plan",1);program.tex("transition",2);
  vao=newVAO();vbo=newBuffer(GL_ARRAY_BUFFER,2048,nullptr,GL_STREAM_DRAW);
  attrib(0,2,sizeof(Pt),0);attrib(1,2,sizeof(Pt),8);attrib(2,4,sizeof(Pt),16);v.reserve(38000);
 }
 void size(int w,int h){scale=max(.1f,min(w/1280.f,h/720.f));W=w/scale;H=h/scale;}
 void holdReal(int w,int h){
  if(!page||w!=screenW||h!=screenH){
   if(page)glDeleteTextures(1,&page);
   page=texture2D(w,h,GL_RGB8,GL_RGB,GL_UNSIGNED_BYTE,nullptr);screenW=w;screenH=h;
  }
  btex(2,page);glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,w,h);
 }
 void blendFromBook(float t){
  image({0,0,W,H},{4,1},{5,0},white*t);flush();
 }
 void flush(){
  if(v.empty())return;
  glDisable(GL_CULL_FACE);glDisable(GL_DEPTH_TEST);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);program.use();
  btex(0,font);btex(1,plan);btex(2,page);program.set("display",P2(W,H));glBindVertexArray(vao);glBindBuffer(GL_ARRAY_BUFFER,vbo);
  glBufferData(GL_ARRAY_BUFFER,v.size()*sizeof(Pt),v.data(),GL_STREAM_DRAW);
  glDrawArrays(GL_TRIANGLES,0,int(v.size()));glDisable(GL_BLEND);v.clear();
 }
 static constexpr P2 solid={-1,-1};
 void pt(P2 a,Tint c,P2 uv=solid){v.push_back({a,uv,c});}
 void tri(P2 a,P2 b,P2 d,Tint c){pt(a,c);pt(b,c);pt(d,c);}
 void quad(P2 a,P2 b,P2 d,P2 e,Tint c){tri(a,b,d,c);tri(d,e,a,c);}
 void rect(Box b,Tint c){
  quad({b.x,b.y},{b.x+b.w,b.y},{b.x+b.w,b.y+b.h},{b.x,b.y+b.h},c);
 }
 void gradient(Box b,Tint a,Tint c,bool horiz=false){
  P2 p={b.x,b.y},q={b.x+b.w,b.y},r={b.x+b.w,b.y+b.h},s={b.x,b.y+b.h};
  pt(p,a);pt(q,horiz?c:a);pt(r,c);pt(r,c);pt(s,horiz?a:c);pt(p,a);
 }
 void image(Box b,P2 a,P2 c,Tint color){
  Pt p={{b.x,b.y},a,color},q={{b.x+b.w,b.y},{c.x,a.y},color},r={{b.x+b.w,b.y+b.h},c,color},s={{b.x,b.y+b.h},{a.x,c.y},color};
  v.insert(v.end(),{p,q,r,r,s,p});
 }
 void line(P2 a,P2 b,float r,Tint c){
  if(l2(b-a)<.0001f)return;P2 d=unit(b-a),o=P2{d.y,-d.x}*(r*.5f);
  quad(a-o,a+o,b+o,b-o,c);
  P2 f=unit(o)*.61f;
  for(int j:{-1,1}){
   P2 e=o*float(j),g=e+f*float(j);
   pt(a+e,c);pt(b+e,c);pt(a+g,c*0);pt(b+e,c);pt(a+g,c*0);pt(b+g,c*0);
  }
 }
 void shape(Box b,float rad,Tint fill,float edge=0){
  float w=b.w,h=b.h,x=b.x,y=b.y;
  if(w<=0||h<=0)return;
  rad=min({rad,w*.5f,h*.5f});
  if(rad<=.1f&&edge<=0){rect(b,fill);return;}
  int n=min(28,max(4,int(1.5f+sqrtf(rad)*2.11f)));
  P2 center={b.cx(),b.cy()},prev,pr,inner,i2;
  for(int j=0;j<=4*(n+1);j++){
   int k=(j/(n+1))%4;
   float angle=(k+j%(n+1)/float(n))*PI*.5f;
   P2 corner={x+((k==0||k==3)?w-rad:rad),y+(k<=1?h-rad:rad)};
   P2 d={cosf(angle),sinf(angle)},a=corner+d*rad,q=a+d*.7f;
   P2 inside=a-d*edge,o=inside-d*.73f;
   if(j){
    if(edge<=0)tri(center,prev,a,fill);
    else{
     quad(inner,prev,a,inside,fill);pt(inner,fill);pt(inside,fill);pt(o,fill*0);pt(o,fill*0);pt(i2,fill*0);pt(inner,fill);
    }
    pt(prev,fill);pt(a,fill);pt(q,fill*0);pt(q,fill*0);pt(pr,fill*0);pt(prev,fill);
   }
   prev=a;pr=q;inner=inside;i2=o;
  }
 }
 void circle(P2 p,float r,Tint c,float edge=0){shape({p.x-r,p.y-r,2*r,2*r},r,c,edge);}
 void arc(P2 p,float r,float a,float b,float thick,Tint c,int sides=28){
  for(int i=0;i<sides;i++){float t=mix(a,b,float(i)/sides),u=mix(a,b,float(i+1)/sides);
   auto rad=[](float d){return P2(sinf(d),-cosf(d));};quad(p+rad(t)*r,p+rad(u)*r,p+rad(u)*(r-thick),p+rad(t)*(r-thick),c);
  }
 }
 const Glyph&letter(int family,int code)const{
  auto i=glyphs[family].find(code);
  if(i!=glyphs[family].end())return i->second;
  if(family)return letter(0,code);
  return glyphs[0].at(63);
 }
 float width(const string&s,float size,int family=0,float track=0)const{
  const char*p=s.c_str();float w=0;
  while(*p){auto&g=letter(family,decode(p));w+=size/g.em*g.advance+track;}
  return max(0.f,w-track);
 }
 void text(string s,float x,float y,float size,Tint c,int family=0,float align=0,float track=0){
  if(c.a<=0||s.empty())return;
  if(align)x-=width(s,size,family,track)*align;
  float baseline=y+size*(family==2?.35f:family==3?.329f:.376f);
  if(scale<=1.3f)baseline=roundf(baseline*scale)/scale;
  const char*p=s.c_str();
  while(*p){
   int code=decode(p);auto&g=letter(family,code);float m=size/g.em;
   if(code!=32&&code!=12288)
    image({x+g.left*m,baseline+g.top*m,g.w*m,g.h*m},{g.x*iw,g.y*ih},{(g.x+g.w)*iw,(g.y+g.h)*ih},c);
   x+=g.advance*m+track;
  }
 }
 void shadow(string s,float x,float y,float sz,Tint c,int font=0,float align=0,float track=0){
  text(s,x+.96f,y+1.53f,sz,black*(.54f*c.a),font,align,track);text(s,x,y,sz,c,font,align,track);
 }
 static P2 uvMap(P2 p){return{2.f+(p.x+1040)/2400.f,(750-p.y)/900.f};}
 void mini(P2 middle,P2 pos,float r,float unitToPx,Tint c){
  auto dot=[&](float a){P2 d={sinf(a)*r,cosf(a)*r};pt(middle+d,c,uvMap(pos+P2{d.x,-d.y}/unitToPx));};
  for(int i=0;i<84;i++){pt(middle,c,uvMap(pos));dot(TAU*i/84.f);dot(TAU*(i+1)/84.f);}
 }



 void goose(P2 p,float r,Tint c,Tint c2){
  auto v=[&](float x,float y){return p+P2{x,y}*r;};
  tri(v(-1,-.33f),v(1,-.74f),v(-.22f,.083f),c);
  tri(v(1,-.74f),v(-.31f,.087f),v(-.275f,.72f),c2);
  tri(v(-.235f,.214f),v(-.28f,.757f),v(.083f,.424f),c2);
  tri(v(1,-.74f),v(.191f,.727f),v(-.221f,.14f),c);
 }
 void checkmark(P2 p,float r,Tint c){
  line(p+P2(-.63f,0)*r,p+P2(-.19f,.42f)*r,r*.238f,c);line(p+P2(-.267f,.438f)*r,p+P2(.625f,-.484f)*r,r*.238f,c);
 }
 void pointer(P2 p,float angle,float r,Tint c,Tint base){
  P2 v={sinf(angle),-cosf(angle)},u={v.y,-v.x};
  const auto a=p+v*r,b=p-v*r*.62f+u*r*.69f,d=p-v*r*.62f-u*r*.69f,e=p-v*r*.31f;
  tri(p+(a-p)*1.34f,p+(b-p)*1.29f,p+(d-p)*1.29f,base);
  tri(a,b,e,c);tri(a,d,e,c);
 }
 void arrow(P2 p,float px,Tint c,bool left=false){
  float k=px*(left?-1:1);line(p+P2(-k*.46f,0),p+P2(k*.465f,0),px*.098f,c);
  for(int j:{-1,1})line(p+P2(.48f*k,0),p+P2(.136f*k,j*.349f*px),px*.098f,c);
 }
 void icon(int id,P2 p,float r,Tint c){
  auto at=[&](float x,float y){return p+P2(x,y)*r;};
  auto l=[&](float a,float b,float d,float e){line(at(a,b),at(d,e),r*.149f,c);};
  if(id==0){pointer(p,.68f,r*.97f,c,c*.07f);return;}
  if(id==1){
   l(-.58f,-.77f,.58f,-.77f);for(int s:{-1,1}){
    float j=float(s);l(.49f*j,-.77f,j*.38f,.04f);l(j*.38f,.04f,0,.32f);
    l(.52f*j,-.57f,.838f*j,-.57f);l(.838f*j,-.57f,.781f*j,-.14f);l(.781f*j,-.14f,.413f*j,.022f);
   }
   l(0,.29f,0,.723f);l(-.391f,.754f,.391f,.754f);
  }else if(id==2){
   for(int j:{-1,1}){l(0,.71f,j*.44f,.525f);l(.42f*j,.525f,.81f*j,.567f);l(.81f*j,.567f,.81f*j,-.641f);l(.81f*j,-.641f,.41f*j,-.721f);l(j*.41f,-.721f,0,-.55f);}l(0,-.553f,0,.712f);
  }else if(id==3){
   for(int i=0;i<3;i++){float y=-.595f+i*.595f;float x=i==1?.325f:-.298f;
    l(-.86f,y,x-.207f,y);l(x+.207f,y,.856f,y);circle(at(x,y),r*.199f,c,r*.117f);}
  }else if(id==4){
   l(-.18f,.774f,-.734f,.774f);l(-.734f,.774f,-.734f,-.775f);l(-.734f,-.775f,-.18f,-.775f);
   l(-.288f,0,.81f,0);l(.42f,-.389f,.814f,.018f);l(.42f,.389f,.814f,-.018f);
  }else if(id==5){
   circle(at(0,-.221f),r*.593f,c,r*.15f);circle(at(0,-.221f),r*.204f,c);
   for(int j:{-1,1})l(.475f*j,.104f,0,.92f);
  }else if(id==6){
   circle(p,r*.44f,c,.129f*r);
   for(int j=0;j<8;j++){P2 d={sinf(j*PI/4),cosf(j*PI/4)};line(p+d*(.641f*r),p+d*(.936f*r),.144f*r,c);}
  }else if(id==7){
   arc(p,r*.704f,.127f*PI,1.721f*PI,.15f*r,c);l(-.789f,-.409f,-.692f,-.938f);l(-.792f,-.413f,-.288f,-.369f);
  }else if(id==8){
   l(-.77f,-.258f,-.512f,-.258f);l(-.512f,-.258f,.03f,-.714f);l(.03f,-.714f,.03f,.72f);l(.03f,.72f,-.512f,.258f);
   l(-.512f,.258f,-.77f,.258f);l(-.77f,.258f,-.77f,-.258f);arc(p,r*.472f,.87f,2.26f,r*.144f,c);arc(p,r*.84f,.76f,2.38f,r*.135f,c);
  }else if(id==9){
   l(-.791f,-.44f,-.791f,.721f);l(-.791f,.713f,-.25f,.491f);l(-.25f,.491f,.316f,.715f);l(.315f,.717f,.839f,.484f);
   l(.839f,.483f,.839f,-.712f);l(.841f,-.71f,.315f,-.477f);l(.315f,-.477f,-.25f,-.702f);l(-.253f,-.705f,-.799f,-.44f);l(-.25f,.47f,-.25f,-.69f);l(.315f,.7f,.315f,-.47f);
  }else if(id==10){
   l(-.72f,-.47f,.72f,-.47f);l(-.72f,.47f,.72f,.47f);l(-.72f,-.47f,-.72f,.47f);l(.72f,-.47f,.72f,.47f);
   circle(p,r*.294f,c,.11f*r);l(-.32f,-.754f,.188f,-.754f);
  }else if(id==11){
   l(-.56f,-.74f,.56f,-.74f);l(-.56f,-.74f,-.777f,.1f);l(.56f,-.74f,.77f,.1f);shape({p.x-r*.856f,p.y-r*.015f,r*1.712f,r*.532f},r*.1f,c,.14f*r);
   for(int j:{-1,1}){circle(at(.59f*j,.294f),r*.086f,c);l(.583f*j,.58f,.583f*j,.867f);}
  }else if(id==12){
   circle(at(0,-.678f),.223f*r,c);l(0,-.432f,-.165f,.143f);l(-.21f,-.167f,-.572f,.164f);l(-.378f,-.159f,.083f,-.278f);l(.069f,-.278f,.312f,.057f);l(.30f,.057f,.611f,-.039f);
   l(-.164f,.106f,-.52f,.634f);l(-.518f,.634f,-.932f,.511f);l(-.14f,.08f,.367f,.32f);l(.367f,.31f,.537f,.881f);
  }else if(id==13){goose(p,r,c,c*.6f);}
 }
 float key(string s,float x,float y,float height=24,bool hot=false){
  float sz=height*.559f,w=max(height,width(s,sz,2)+15);
  shape({x,y-height*.5f,w,height},height*.25f,hot?sun:ivory*.98f);
  text(s,x+w*.5f,y-.2f,sz,dark,2,.5f,.24f);return w;
 }
 float hint(string shortcut,string caption,float x,float y,bool hot=false,float sz=15){
  float adv=key(shortcut,x,y,sz*1.48f,hot)+7;
  text(caption,x+adv,y,sz,hot?pale:ivory,0);return adv+width(caption,sz);
 }
 void panel(Box b,float radius=18){
  shape({b.x,b.y+5,b.w,b.h},radius,black*.23f);
  shape(b,radius,deep*.978f);shape(b,radius,white*.104f,1);
 }
 void badge(P2 p,float radius,bool visited,bool highlight,bool isPlayer=false){
  float r=radius;circle({p.x,p.y+1.7f},r+2,black*.17f);
  circle(p,r+2,ivory);circle(p,r,highlight?sun:visited?forest:deep);
  if(!visited)goose(p,r*.657f,highlight?dark:sun,highlight?forest:pale);
  else checkmark(p,r*.9f,highlight?dark:ivory);
 }
};
}

