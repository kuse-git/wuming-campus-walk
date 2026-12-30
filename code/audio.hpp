#pragma once
#include "play.hpp"
struct Wave {
 vector<float> lr;
 int count=0;
 void load(const string&name){
  int ch=0,hz=0;short*d=nullptr;string f="data/sound/"+name+".ogg";
  int n=stb_vorbis_decode_filename(f.c_str(),&ch,&hz,&d);
  if(n<=0||ch!=2||hz!=48000){say("Sound unavailable "+name);free(d);return;}
  count=n;lr.resize(count*2+2);for(int j=0;j<count*2;j++)lr[j]=d[j]/32768.f;
  lr[n*2]=lr[0];lr[n*2+1]=lr[1];free(d);
 }
};
struct Speaker {
 enum { MUSIC,PARK,ENGINE,TURBINE,WIND,BOUNCE,IGNITION,STEP0,STEP1,STEP2,STEP3,STEP4,STEP5,CLICK,AIR,CHORD,PAPER,HYDRAULIC,ZIP,BRICKS,REPAIR,NCLIPS };
 array<Wave,NCLIPS>wave;
 struct Voice{
  int id=-1;float current=0,gain=0,speed=1,rate=1,pan=0;double pos=0;
  Voice()=default;
  Voice(int i,float v,float s,float p=0,double t=0):id(i),current(v),gain(v),speed(s),rate(s),pan(p),pos(t){}
 };
 array<Voice,32> channel;
 static constexpr int NLOOPS=IGNITION;
 int count=NLOOPS,fp=0,danceTrack=0;SDL_AudioDeviceID dev=0;
 float overall=0,aim=0,fx=.6f;
 void init(bool live){
  int i=0;
  for(auto part:{"journey","grove","cart","jet","wind","bounce","start","shoe0","shoe1","shoe2","shoe3","shoe4","shoe5","soft","loft","note","page","hydraulic","zip","blocks","repair"})wave[i++].load(part);
  for(int j=0;j<NLOOPS;j++)channel[j]=Voice(j,0,1);
  if(!live)return;
  if(SDL_InitSubSystem(SDL_INIT_AUDIO)!=0){say(SDL_GetError());return;}
  SDL_AudioSpec ask={},have={};ask.freq=48000;ask.samples=1024;ask.format=AUDIO_F32SYS;ask.channels=2;ask.callback=pump;ask.userdata=this;
  dev=SDL_OpenAudioDevice(nullptr,0,&ask,&have,0);
  if(dev)SDL_PauseAudioDevice(dev,0);else say(SDL_GetError());
 }
 ~Speaker(){close();}
 void close(){if(dev)SDL_CloseAudioDevice(dev);dev=0;}
 static void SDLCALL pump(void*data,Uint8*buf,int bytes){
  static_cast<Speaker*>(data)->sample(reinterpret_cast<float*>(buf),bytes/8);
 }
 void sample(float*dst,int n){
  fill_n(dst,2*n,0.f);
  for(int i=0;i<int(channel.size());i++){
   auto&a=channel[i];if(a.id<0||!wave[a.id].count)continue;
   const auto&b=wave[a.id];bool lo=i<NLOOPS;
   if(lo&&a.current<.00001f&&a.gain<.00001f){a.current=0;continue;}
   float scale=lo?1:fx;float left=min(1.f,1.f-a.pan)*scale,right=min(1.f,1.f+a.pan)*scale;
   float smooth=lo?(i==0?.000073f:.00037f):.0022f;
   for(int j=0;j<n;j++){
    a.speed+=(a.rate-a.speed)*.000275f;a.current+=(a.gain-a.current)*smooth;
    if(a.pos<0){a.pos+=1.;continue;}
    if(a.pos>=b.count){
     if(lo)a.pos-=b.count;else{a.id=-1;break;}
    }
    int m=int(a.pos);float u=float(a.pos-m);a.pos+=a.speed;
    const float*d=b.lr.data()+m*2;
    dst[j*2]+=left*a.current*mix(d[0],d[2],u);
    dst[j*2+1]+=right*a.current*mix(d[1],d[3],u);
   }
  }
  for(int j=0;j<n;j++){
   overall+=(aim-overall)*.00069f;
   for(int k=0;k<2;k++){float v=dst[2*j+k]*overall;dst[2*j+k]=clamp(v/(1.f+.21f*abs(v)),-.984f,.984f);}
  }
 }
 void cue(int id,float gain,float rate=1.f,float pan=0.f,float delay=0){
  channel[count]=Voice(id,gain,rate,pan,-48000.f*delay);
  if(++count>=int(channel.size()))count=NLOOPS;
 }
 void update(Game&g,bool background=false){
  if(dev)SDL_LockAudioDevice(dev);
  bool real=g.state==PLAY,inside=g.zone>0,title=g.titleWorld();
  float v=sat(g.pace/(g.on>=0?fleet[g.on].vmax:26.f));
  aim=(g.muted||background)?0:g.pref.volume*1.12f;
  float effects=g.pref.fx?1.f:0.f;
  fx=effects;
  float master=real?1.f:.24f;
  bool dancing=real&&g.pref.bgm&&musical(g.body.act)&&wave[BOUNCE].count>0;
  float blend=dancing?g.body.alpha():0.f;
  channel[MUSIC].gain=g.pref.bgm?(title?.696f:real?(g.race>=0?.542f:.414f)*(1.f-blend):.342f):0;
  auto& beat=channel[BOUNCE];beat.gain=.496f*blend;
  if(dancing){
   double loop=wave[BOUNCE].count,goal=fmod(double(g.body.age)*48000.,loop);
   // Preserve continuous playback under callback jitter, resync on pause/seek.
   if(danceTrack!=g.body.act||abs(remainder(beat.pos-goal,loop))>5400.){beat.pos=goal;beat.current=0;}
  }
  danceTrack=dancing?g.body.act:0;
  channel[PARK].gain=effects*(title?.105f:inside?.083f:master*(g.pref.phase<2?.291f:.182f))*(g.flying?.5f:1.f);
  channel[PARK].rate=g.pref.phase<2?1.f:.792f;
  channel[ENGINE].gain=(g.on<0||g.on==2)?0:effects*master*(.072f+.273f*v+.084f*g.rev);
  channel[ENGINE].rate=(g.on==4?.42f:g.on==1?.85f:g.on==3?.726f:.584f)+(g.on==3?.938f:.511f)*v+.076f*g.rev;
  channel[TURBINE].gain=effects*master*(g.flying?.188f+.092f*g.boost+.042f*sat(abs(g.velocity.z)*.1f):0);
  channel[TURBINE].rate=.875f+.38f*g.boost+.05f*sat(abs(g.velocity.z)*.1f);
  channel[WIND].gain=effects*master*.298f*sstep(6.f,34.f,len(g.velocity));
  channel[WIND].rate=.617f+v*.43f;
  if(effects)for(auto c:g.sounds){
   switch(c){
    case PING:cue(CHORD,.58f,1.37f);break;
    case NOTE:cue(CHORD,.417f,1.08f);break;
    case TAKE:cue(CHORD,.42f,1.14f);cue(CHORD,.41f,1.56f,.036f,.099f);break;
    case STEP:{
     auto a=fp++;float r=rand01(a+4);
     cue(STEP0+(a*5)%6,(inside?.249f:.348f)+g.jog*.035f,(inside?.912f:.97f)+.132f*r+.142f*g.jog,(a%2?.151f:-.151f));
     if(g.wet)cue(PAPER,.35f,.54f);
    }break;
    case LAND:cue(STEP4,.484f,.728f);cue(CLICK,.243f,.59f,0,.063f);break;
    case RUSH:cue(AIR,.277f,1.82f);break;
    case DOOR:cue(CLICK,.392f,.73f);cue(PAPER,.317f,.711f);break;
    case VROOM:cue(IGNITION,.614f,g.on==1?1.31f:.967f);break;
    case BUMP:cue(STEP2,.46f,.396f);cue(IGNITION,.24f,1.64f);break;
    case FIRE:cue(AIR,.372f,.93f);break;
    case SNAP:cue(CLICK,.34f,1.54f);cue(CLICK,.27f,1.21f,0,.073f);break;
    case ARRIVE:cue(PAPER,.167f,.74f);cue(CHORD,.367f,1.36f);break;
    case MENU:cue(CLICK,.164f,1.62f);break;
    case SCOOP:cue(HYDRAULIC,.5f,1.67f);break;
    case LAUNCH:cue(ZIP,.325f,1.71f);cue(AIR,.412f,1.32f);break;
    case SPLIT:cue(BRICKS,.77f,.81f);cue(BRICKS,.21f,1.43f,.19f,.095f);break;
    case CRACK:cue(BRICKS,.362f,1.48f);break;
    case REBUILD:cue(REPAIR,.625f,1.14f);break;
   }
  }
  g.sounds.clear();
  if(dev)SDL_UnlockAudioDevice(dev);
 }
};

