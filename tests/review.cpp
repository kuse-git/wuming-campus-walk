#define CAMPUS_SURVEY
#include "../code/app.hpp"
#include "demo.hpp"
int main(int argc,char**argv){
 auto pack=make_unique<Campus>();auto&a=*pack;auto&g=a.game;
 try{
  bool full=argc>1&&string(argv[1])=="showcase";
  a.boot(true,full);a.test=true;int w=a.w,h=a.h;
  if(argc>1&&string(argv[1])=="hd"){SDL_SetWindowSize(a.win,1920,1080);a.measure();w=1920;h=1080;}
  fs::create_directories("../tests/views");
  auto shot=[&](const string&n){glFinish();glCheck("review");capture("../tests/views/"+n+".jpg",w,h);};
  auto see=[&](string name,V eye,V aim,float fov=70.f,int phase=0){
   g.home(false);g.skip();g.cinema=true;g.pref.quality=2;g.pref.crowd=true;g.pref.phase=phase;
   g.player={-850,-57,.0f};g.camZ=0;g.time=66;
   auto v=g.camera(.1f);v.cam.eye=eye;v.cam.fw=unit(aim-eye);v.cam.up=UP;v.cam.fov=fov;v.cam.near=.13f;
   v.focus=V(aim.xy(),min(aim.z,12.f));v.fade=1.f;v.activeLight=0;
   g.drawWorld(a.gfx,v,w,h);shot(name);
  };
  if(argc>1&&(string(argv[1])=="workshop"||string(argv[1])=="rough"||string(argv[1])=="showcase")){
   #include "workshop.inl"
   return 0;
  }
  if(argc>1&&string(argv[1])=="plan"){
   SDL_SetWindowSize(a.win,4100,1874);a.measure();w=a.w;h=a.h;
   float angle=2.f*atanf(tanf(57.59763f*.5f*D2R)*min(1.f,1.8f*h/w))/D2R;
   say(fmt("Perspective %dx%d angle %.5f",w,h,angle));
   see("survey",{1130.030f,-891.478f,1167.54f},{347.805f,243.821f,4.082f},angle);
   return 0;
  }
  if(argc>1&&string(argv[1])=="places"){
   fs::create_directories("../tests/visits");
   g=Game{};g.init(a.stage);g.skip();g.pref.quality=2;g.pref.mask=4095;g.time=60;
   g.playKey(SDL_SCANCODE_M);a.paint(.02f);shot("indexmap");g.guidePage();
   for(int k=0;k<DISTRICT_COUNT;++k){g.district(k);a.paint(.02f);shot("region"+to_string(k));}
   int good=0;
   for(int i=0;i<PLACE_COUNT;++i){
    auto&x=places[i];V point;float yaw;
    if(!g.accessPoint(i,point,yaw)){say(fmt("FAIL %3d %s",i,x.name));continue;}
    g.visitPlace(i,false);g.time=62;g.trans=1;
    Input in;
    for(int j=0;j<15;++j)g.advance(in,1.f/60.f);
    g.cinema=true;
    auto v=g.camera(.131f);
    float shift=len(point.xy()-x.entry),drift=len(g.player-point);
    float cast=g.bounds().cast(point+UP*1.45f,V(x.lookAt,2.88f));
    say(fmt("VISIT %3d shift %5.2f drift %4.2f cast %4.2f follow %4.2f z %5.2f (%7.2f,%7.2f) %s",i,shift,drift,cast,g.follow,point.z,point.x,point.y,x.name));
    good+=int(!g.wet&&g.grounded&&drift<.12f&&g.follow>.75f);
    a.paint(.03f);capture(fmt("../tests/visits/p%03d.jpg",i),w,h);
   }
   say(fmt("Standing %d of %d",good,PLACE_COUNT));return 0;
  }
  if(argc<2||string(argv[1])!="only"){
   see("whole",{1130.030f,-891.478f,1167.54f},{347.805f,243.821f,4.082f},57.598f);
   see("west",{-341,-301,299},{-589,154,0},67);
   see("south",{209,-277,257},{-39,220,0},63);
   see("north",{-510,260,271},{-213,434,2});
   see("east",{753,-65,247},{563,345,0},76);
   see("lan",{1202,168,208},{940,389,1},70);
   see("gg",{10,-40,3},{-4,0,7},76);
   see("lib",{26,340,3.2},{-5,400,15},77);
   see("gym",{865,363,59},{1000,469,4},69);
   see("dorm",{-309,307,2.3},{-287,320,5},79);
   see("lobby",{-299,308,1.64},{-290,315,4},64);
   see("eastsign",{399,179,2.43},{426,177,2.2},69);
   see("westcourt",{-571,41,5},{-632,105,11},81);
   see("clock",{574,317,5.4},{611,411,25},70);
   see("arts",{327,-5,85},{301,144,2},73);
   see("gui",{559,99,2.67},{608,111,7},73);
   see("gatecampus",{0,-20,28},{0,128,7},72);
   see("school",{-19,129,3},{-84,157,8},74);
   see("brook",{556,314,9},{620,370,18},83,1);
   see("stream",{447,87,36},{424,222,0},79,0);
   see("field",{-143,-80,86},{-265,85,0},65);
  }
  g=Game{};g.init(a.stage);g.skip();g.time=1.8;g.pref.quality=2;
  auto step=[&](float seconds,SDL_Scancode b=SDL_SCANCODE_UNKNOWN,SDL_Scancode k=SDL_SCANCODE_UNKNOWN,SDL_Scancode j=SDL_SCANCODE_UNKNOWN){
   Input in;in.down[b]=in.down[k]=in.down[j]=true;for(int i=0;i<roundf(seconds*120);++i)g.advance(in,1.f/120);
  };
  auto snap=[&](string name){a.paint(.032f);shot(name);};
  step(.1f);snap("home");
  if(argc>1&&string(argv[1])=="hd"){
   g.home(false);g.pref.first=false;g.place({13,41,.02f},0);g.jet(true,false);
   step(3.05f,SDL_SCANCODE_SPACE,SDL_SCANCODE_W,SDL_SCANCODE_LSHIFT);
   g.pitch=-.293f;g.yaw=.027f;step(.78f,SDL_SCANCODE_W);snap("flight");
   g.cinema=true;snap("jet");g.cinema=false;
   g.pref.phase=3;g.place({612,390,.08f},PI);g.jet(true,false);step(3.88f,SDL_SCANCODE_SPACE,SDL_SCANCODE_W);g.yaw=.08f;g.pitch=-.189f;g.cinema=true;snap("night");
   g.pref.phase=0;g.toPOI(2);step(2.87f,SDL_SCANCODE_W);snap("library");
   g.home(false);g.call(0);g.pref.first=true;step(1.33f,SDL_SCANCODE_W);g.toastLeft=0;snap("driver");
   g.pref.first=false;g.home(false);g.set(TITLE);g.wall=9.f;g.time=5.1f;snap("title");
   g.skip();g.home(false);g.guidePage();g.district(5);snap("directory");g.set(PLAY);
  }
  g.playKey(SDL_SCANCODE_M);snap("map");g.set(PLAY);g.playKey(SDL_SCANCODE_H);snap("help");g.set(PLAY);
  // PLAYTHROUGH
  g.playKey(SDL_SCANCODE_Z);step(.67f);snap("acts");g.set(PLAY);
  auto portrait=[&](string name,float side=-1.21f,float el=1.19f,float target=.93f,float far=3.42f,float fov=65.f){
   auto v=g.camera(.0667f);v.fade=1.f;
   v.cam.eye=g.player-V(dir(side)*far)+UP*el;v.cam.fw=unit(g.player+UP*target-v.cam.eye);v.cam.up=UP;v.cam.fov=fov;
   g.drawWorld(a.gfx,v,w,h);shot(name);
  };
  for(int i=0;i<4;i++){
   g.home(false);g.playKey(SDL_Scancode(SDL_SCANCODE_1+i));step(.91f,SDL_SCANCODE_W);
   portrait("ride"+to_string(i),2.382f,1.144f,i==0?1.24f:1.02f,i==0?4.71f:i==3?4.212f:3.756f);
   snap("chase"+to_string(i));
   g.playKey(SDL_SCANCODE_V);snap("drive"+to_string(i));g.playKey(SDL_SCANCODE_V);
   if(i==1){
    step(.62f,SDL_SCANCODE_W,SDL_SCANCODE_Q);
    portrait("qside",1.51f,1.123f,1.073f,3.853f);snap("qup");
    g.playKey(SDL_SCANCODE_V);snap("qfront");g.playKey(SDL_SCANCODE_V);
   }
  }
  g.home(false);g.place({-3,21,.025f},0);step(1.34f,SDL_SCANCODE_W);
  for(int m=0;m<8;m++){step(.112f,SDL_SCANCODE_W);portrait("w"+to_string(m),-1.31f);}
  step(.57f,SDL_SCANCODE_W,SDL_SCANCODE_LSHIFT);
  for(int m=0;m<8;m++){step(.065f,SDL_SCANCODE_W,SDL_SCANCODE_LSHIFT);portrait("run"+to_string(m),-1.27f);}
  for(int id=1;id<=6;id++){
   g.home(false);g.place({-3,42,.05f},0);g.performAction(id);
   for(int i=0;i<6;i++){
    step(i==0?.375f:id==6?.162f:id==1||id==2?.499f:.245f);
    snap("d"+to_string(id)+"n"+to_string(i));
    if(i==2)portrait("a"+to_string(id),2.348f,1.26f,1.06f,3.86f);
   }
  }
  say("Review complete");return 0;
 }catch(exception&e){say(e.what());return 1;}
}
