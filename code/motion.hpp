#pragma once
#include "base.hpp"
// Distance is in metres; phase is one full left-right stride, not a timer.
constexpr float WALK_SPEED=1.76f, INSIDE_SPEED=1.56f, RUN_SPEED=6.54f;
constexpr float DANCE_BPM=128.f;
constexpr int NACTS=6;
static const char* actName[NACTS]={"广西科目三","得吃庆祝舞","招手问好","双手比心","机械舞","跃起欢呼"};
static const char* actDesc[NACTS]={"花手与交叉滑步","弹步和双人应援","腾出一只手打招呼","把手举到头顶","定格与电流波","蓄力后跳起来"};
inline bool musical(int act){return act==1||act==2||act==5;}
inline float cycleMeters(float jog){return mix(1.57f,3.49f,jog);}
struct FootPath{
 float x=0,y=0,z=0,pitch=0,roll=0,yaw=0,progress=0,load=0;
 V point()const{return{x,y,z};}
};
inline float soleClearance(float a,float b=0){
 return .1005f*cosf(a)+max(.094f*sinf(a),-.203f*sinf(a))+.074f*abs(sinf(b));
}
inline float bezier(float a,float b,float c,float d,float u){
 float v=1-u;return v*v*v*a+3*v*v*u*b+3*v*u*u*c+u*u*u*d;
}
inline FootPath locomotionFoot(float ph,int side,float jog,float gait){
 // During stance the ankle moves backwards by exactly the distance travelled.
 // In swing the knee folds, the heel recovers, and the shoe rolls through for contact.
 float u=pmod(ph/TAU+(side>0?.5f:0),1.f);
 float stance=mix(.572f,.292f,jog),q=sat(u/stance),v=sat((u-stance)/(1.f-stance));
 float stride=cycleMeters(jog),span=stride*stance*.5f;
 float step=span-stride*u;
 float heel=mix(.202f,.081f,jog),toe=mix(-.419f,-.68f,jog);
 float angle=heel*(1-sstep(0,.195f,q))+toe*sstep(.686f,1.f,q);
 float swingHeight=0;
 if(u>=stance){
  float lift=sq(sinf(v*PI));
  // Match horizontal velocity through toe-off. The sole clears the contact surface.
  float k=stride*(1-stance)/3;
  step=bezier(-span,-span-k*.57f,span+k*.29f,span,v)-.07f*jog*sinf(2.f*PI*v);
  angle=mix(toe,heel,sstep(.19f,.87f,v))-(.12f+.38f*jog)*sq(sinf(v*PI));
  swingHeight=lift*(.091f+.28f*jog)*(.97f+.4f*cosf(v*PI));
 }
 FootPath out;
 out.y=gait*step;
 out.x=side*mix(.138f,.109f+.033f*sinf(v*PI),gait);
 out.pitch=angle*gait;out.yaw=-side*(.074f+.047f*gait*sinf(v*PI));
 out.z=soleClearance(out.pitch)+swingHeight*gait;
 out.load=1.f-sstep(stance-.05f,stance+.05f,u);
 out.progress=u;
 return out;
}
struct BodyMotion{
 float ground[2]={},landing=0,air=0,turning=0;
 int act=0;float age=0,weight=0,stageYaw=0;bool stopping=false;
 float groupSide=0,approachLength=0,priorAge=0;int priorAct=0;
 void reset(){*this=BodyMotion{};}
 void begin(int id,float yaw){
  priorAct=weight>.16f?act:0;priorAge=age;
  if(!priorAct){weight=0;stageYaw=yaw+PI;}
  act=id;age=0;stopping=false;groupSide=approachLength=0;ground[0]=ground[1]=landing=air=turning=0;
 }
 void cancel(bool instant=false){
  if(!act)return;
  if(instant){priorAct=act=0;weight=age=groupSide=approachLength=0;}
  stopping=true;
 }
 void update(float dt){
  if(!act)return;
  age+=dt;if(age>=.32f)priorAct=0;
  if((act==3&&age>3.18f)||(act==4&&age>3.86f)||(act==6&&age>2.38f))stopping=true;
  weight=approach(weight,stopping?0.f:1.f,dt*(stopping?5.45f:3.72f));
  if(stopping&&weight<=0)cancel(true);
 }
 float alpha()const{return sstep(0.f,1.f,weight);}
};
struct Performance{
 V hip,hand[2],ankle[2];
 float head=0,nod=0,yaw=0,lean=0,bank=0,pelvis=0;
 float pitch[2]{},roll[2]{},twist[2]{},palm[2]{},finger[2]{};
 static Performance blend(const Performance&a,const Performance&b,float k){
  Performance p;p.hip=lerp(a.hip,b.hip,k);
  p.head=turn(a.head,b.head,k);p.nod=turn(a.nod,b.nod,k);p.yaw=turn(a.yaw,b.yaw,k);
  p.lean=turn(a.lean,b.lean,k);p.bank=turn(a.bank,b.bank,k);p.pelvis=turn(a.pelvis,b.pelvis,k);
  for(int i=0;i<2;i++){
   p.hand[i]=lerp(a.hand[i],b.hand[i],k);p.ankle[i]=lerp(a.ankle[i],b.ankle[i],k);
   p.pitch[i]=turn(a.pitch[i],b.pitch[i],k);p.roll[i]=turn(a.roll[i],b.roll[i],k);
   p.twist[i]=turn(a.twist[i],b.twist[i],k);p.palm[i]=turn(a.palm[i],b.palm[i],k);
   p.finger[i]=mix(a.finger[i],b.finger[i],k);
  }
  return p;
 }
 // All routines are authored as body-space motion, blended before two-bone solving.
 static Performance pose(int id,float t,float offset=0){
  Performance p;
  const float beat=t*DANCE_BPM/60.f+offset;
  float a=beat*PI,lr=sinf(a),bounce=sq(sinf(a)),sway=cosf(a),b=beat*TAU;
  float switchSide=sinf(beat*PI*.5f),bar=pmod(beat,8);
  p.hip={0,0,.895f};p.lean=-.04f;
  for(int i=0;i<2;i++){
   float s=i?1.f:-1.f;
   p.ankle[i]={.15f*s,0,.102f};
   p.hand[i]={.29f*s,.08f,.86f};
   p.twist[i]=-s*.085f;
  }
  if(id==1){
   // Guangxi shuffle: cross step, heel-toe pivot, alternating hip accents, then wrist flourishes.
   const float change=sstep(.4f,.9f,cosf(.5f*a)),emphasis=sstep(3.66f,4.31f,bar)*(1-sstep(7.25f,8.f,bar));
   const float lead=sinf(a-.23f),pivot=sinf(a+.48f);
   p.hip={.124f*lead,.019f*switchSide,.825f+.055f*bounce+.021f*cosf(2*b)};
   p.yaw=-.292f*pivot;p.pelvis=.298f*lr;p.lean=-.114f-.074f*sinf(b);p.bank=-.151f*lead;
   p.nod=.083f*sinf(b-.55f);p.head=.184f*sway;
   for(int i=0;i<2;i++){
    float s=i?1.f:-1.f,free=sat(-s*lr),tw=sinf(a+.51f);
    float cross=free*free*(.155f+.088f*change);
    p.ankle[i]={s*(.171f-cross)+.044f*lead,.042f*s*tw+.232f*free,.103f+.102f*free};
    p.roll[i]=-.246f*pivot*(.52f+.48f*free);
    p.pitch[i]=-.196f*free;
    p.twist[i]=-.34f*pivot-.14f*s;
    float fl=b*1.04f+s*PI*.5f;
    V hands={-.254f*lead+s*.087f+.119f*cosf(fl),.418f+.095f*sinf(fl),1.26f+.148f*cosf(a*.5f)+s*.092f*sinf(fl)};
    V sweep={s*(.496f+.116f*bounce)-.125f*lr,.211f+.176f*lr*s,1.34f+.319f*switchSide*s};
    p.hand[i]=lerp(hands,sweep,emphasis);
    p.palm[i]=mix(fl,1.27f*s,emphasis);p.finger[i]=.84f;
   }
  }else if(id==2){
   // Call and response. Heel digs, toe taps and a short, double-time overhead celebration.
   float accent=sstep(.02f,.89f,cosf(a*.5f));
   float hop=sq(sat(-cosf(b)))*.059f;
   float pump=sstep(3.25f,4,bar)*(1-sstep(7.31f,8.f,bar));
   p.hip={.125f*sway,-.037f,.824f+.065f*bounce+hop};
   p.lean=-.12f+.154f*accent;p.bank=.176f*sway;p.pelvis=-.18f*lr;
   p.yaw=.372f*lr;p.nod=.133f*sinf(b);p.head=-p.yaw*.51f;
   for(int i=0;i<2;i++){
    float s=i?1.f:-1.f,up=sat(-s*sway),scoop=sat(s*lr);
    p.ankle[i]={s*(.165f+.148f*up),up*(.25f+.075f*switchSide),.102f+.204f*up*up+hop};
    p.pitch[i]=.32f*up;p.twist[i]=-s*(.15f+.42f*up);
    V hands={s*(.387f+.189f*scoop),.302f+.165f*scoop,1.28f+.359f*s*sway+.112f*sinf(b)};
    V punch={s*(.245f+.23f*bounce),.303f-.186f*up,1.537f+.341f*up+.05f*cosf(b)};
    p.hand[i]=lerp(hands,punch,pump);
    p.palm[i]=s*(.65f+.91f*sway);p.finger[i]=sstep(.48f,.78f,up);
   }
  }else if(id==3){
   float v=t*TAU*1.84f;
   p.hip.x=-.057f;p.bank=.061f;p.lean=-.024f;p.head=-.13f;p.nod=.05f*cosf(v*.5f);
   p.hand[1]={.398f+.155f*sinf(v),.241f+.051f*cosf(v),1.733f+.035f*cosf(2*v)};
   p.palm[1]=-.661f*sinf(v);p.finger[1]=1;
   p.hand[0]={-.215f,.106f,1.01f};
  }else if(id==4){
   float swerve=sinf(t*3.35f);p.hip.x=.049f*swerve;p.bank=.116f*swerve;p.lean=-.036f;p.nod=.095f;
   for(int i=0;i<2;i++){
    float s=i?1.f:-1.f;p.hand[i]={s*.081f+.136f*swerve,.152f,1.879f-.028f*sinf(t*6.7f)};
    p.palm[i]=-s*1.16f;p.finger[i]=.52f;
   }
  }else if(id==5){
   float r=floorf(beat*2.f),u=sstep(.59f,.956f,pmod(beat*2,1.f));
   float q=(r+u)*PI*.5f;
   p.hip={.078f*cosf(q*.5f),.021f,.813f+.071f*abs(sinf(q*.5f))};
   p.yaw=.293f*sinf(q*.5f);p.bank=.114f*cosf(q*.5f);p.head=.355f*cosf(q);p.nod=.166f*sinf(q);
   for(int i=0;i<2;i++){
    float s=i?1.f:-1.f;
    p.hand[i]={s*(.495f+.114f*sinf(q+s*PI*.5f)),.29f,1.266f+.297f*s*cosf(q)+.095f*lr};
    p.palm[i]=s*PI*.5f+.116f*sinf(b);p.finger[i]=1.f;
    p.ankle[i].x=.225f*s;p.twist[i]=-.319f*s+.196f*sway;
   }
  }else if(id==6){
   float jump=sat((t-.42f)/.72f);float height=jump*(1-jump)*1.89f;
   float gather=sstep(0,.31f,t)*(1-sstep(.31f,.47f,t))+.62f*sstep(1.08f,1.22f,t)*(1-sstep(1.22f,1.58f,t));
   float up=sstep(.28f,.62f,t)*(1-sstep(1.76f,2.36f,t));
   p.hip.z=.91f-.247f*gather+height;p.lean=-.31f*gather+.063f*up;p.nod=-.144f*up;
   for(int i=0;i<2;i++){
    float s=i?1.f:-1.f;
    p.ankle[i]={s*(.151f+.163f*height),-.58f*height,.103f+height*(1.31f+s*.19f)};
    p.pitch[i]=-.91f*height;
    p.hand[i]={s*(.306f+.218f*up),.12f-.44f*gather,.932f+.83f*up+height-.23f*gather};
    p.palm[i]=s*.52f;p.finger[i]=up;
   }
  }
  for(int i=0;i<2;i++)p.ankle[i].z=max(p.ankle[i].z,soleClearance(p.pitch[i],p.roll[i]));
  return p;
 }
};
