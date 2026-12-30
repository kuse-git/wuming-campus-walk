#pragma once
#include "../code/verify.hpp"
#include "front.hpp"
#include "pilot.hpp"
void clipDemo(Campus&a);
void previewBook(Campus&a){
 auto&g=a.game;int j=0;
 g.backToTitle();g.wall=0;g.pref.phase=0;g.pref.first=false;g.pref.mask=0;g.pref.quality=1;
 for(float k:{.13f,1.5f,1.93f,2.41f,2.9f,3.27f,3.55f,3.88f,4.3f,9.f,15.3f,26.5f}){
  g.wall=k;a.paint(.02f);capture(fmt("../tests/bk%02d.jpg",j++),a.w,a.h);
 }
 g.start();
 for(int i=0;i<16;i++){g.enter=i*2.76f/16;g.wall=4.8f+g.enter;a.paint(.02f);capture(fmt("../tests/intro%02d.jpg",i),a.w,a.h);}
 g.skip();
}
void extended(Campus&a){
 Game &g=a.game;
 auto &in=a.in;
 Game basic;basic.init(a.stage);g=basic;
 verify(a);
 for(int j=0;j<3;j++){g=basic;check(runCourse(g,j),"Unreachable gate");}
 say("Continuous movement checks OK");
 g=basic;g.backToTitle();g.wall=5;
 g.pref.mask=3325;g.pref.best[0]=58.1666f;g.pref.best[1]=41.123f;g.pref.first=true;g.pref.suit=2;
 g.pref.sens=.0036f;g.pref.volume=.39f;g.pref.quality=2;
 fs::path output=fs::path("../tests")/L"测试用户文档";fs::create_directories(output);
 auto save=output/L"存档.txt";check(g.pref.save(save),"Save write");Memo memo;memo.load(save);
 check(memo.mask==g.pref.mask&&memo.first&&memo.best[1]==g.pref.best[1]&&memo.suit==2&&memo.quality==2&&memo.sens==g.pref.sens&&memo.volume==g.pref.volume,"Settings reload");
 a.pictureFolder=output;g.set(PLAY);g.shoot=true;a.paint(.018f);check(fs::file_size(fs::u8path(a.lastPhoto))>92000,"Unicode screenshot");
 say("Profile persist and photo Unicode paths OK");
 g=basic;g.start();g.skip();g.wall=5;
 for(int i=0;i<3;++i){
  g.pref.quality=i;
  for(int k=0;k<4;k++){
   g.pref.first=false;g.home(false);g.pref.phase=k==3?2:k==2?1:0;
   if(k==1){g.place({45,148,.08f},0);g.call(0);}
   if(k==2){g.place({558,275,.06f},.68f);g.jet(true);g.player.z=g.camZ=24;g.pitch=-.3f;}
   if(k==3){g.door(2);}
   if(k==0)g.set(PLAY);
   vector<double> times;glFinish();
   for(int t=0;t<65;t++){
    double start=nowS();in.down[SDL_SCANCODE_W]=k!=3;
    g.advance(in,1/60.f);a.paint(1/60.f);a.audio.update(g);
    glFinish();double end=nowS();
    if(t>6)times.push_back((end-start)*1000);
   }
   sort(times.begin(),times.end());
   say(fmt("PERF %d %d %.1f fps, median %.1f ms, p95 %.1f ms  %d tris %d trees %d actors",i,k,1000.*times.size()/accumulate(times.begin(),times.end(),0.),times[times.size()/2],times[size_t(times.size()*.95)],a.gfx.trianglesDrawn,a.gfx.treesDrawn,a.gfx.peopleDrawn));
   capture(fmt("../tests/qa%d_%d.jpg",i,k),a.w,a.h);in.release();
  }
 }
 g=basic;previewBook(a);g=basic;
 SDL_SetWindowSize(a.win,1059,759);a.measure();
 g.wall=5;g.start();g.skip();a.paint(.016f);capture("../tests/resize4.jpg",a.w,a.h);
 SDL_SetWindowSize(a.win,1750,750);a.measure();a.paint(.016f);capture("../tests/resizeWide.jpg",a.w,a.h);
 SDL_SetWindowSize(a.win,1280,720);a.measure();
 g=basic;g.wall=5;frontTest(g,a.gfx);
 g=basic;
 auto&sp=a.audio;
 for(int i=0;i<int(sp.channel.size());i++)sp.channel[i]=i<Speaker::NLOOPS?Speaker::Voice(i,0.f,1.f):Speaker::Voice();
 sp.overall=0;
 ofstream fo("../tests/check.f32",ios::binary);vector<float> chunk(1600);
 for(int f=0;f<60*28;f++){
  if(f==100)g.start();
  if(f==266)in.down[SDL_SCANCODE_W]=true;
  if(f==405)in.down[SDL_SCANCODE_LSHIFT]=true;
  if(f==479){in.release();g.home(false);g.call(0);}
  if(f==526)in.down[SDL_SCANCODE_W]=true;
  if(f==718){in.release();in.down[SDL_SCANCODE_SPACE]=true;}
  if(f==775){in.release();g.exitRide();}
  if(f==840)g.jet(true);
  if(f==890)in.down[SDL_SCANCODE_SPACE]=true;
  if(f==999){in.release();in.down[SDL_SCANCODE_W]=true;in.down[SDL_SCANCODE_LSHIFT]=true;}
  if(f==1245){in.release();in.down[SDL_SCANCODE_LCTRL]=true;}
  if(f==1422){in.release();g.home(false);}
  if(f==1440)g.beginRace(0);
  g.advance(in,1/60.f);sp.update(g);sp.sample(chunk.data(),800);fo.write((char*)chunk.data(),6400);
 }
 fo.close();
 say("EXTENDED QA OK");
}
void suite(Campus&a,string command){
 if(command=="--suite"){extended(a);return;}
 if(command=="--front"){auto g=a.game;previewBook(a);frontTest(g,a.gfx);return;}
 if(command=="--demo"||command=="--rehearse")clipDemo(a);
}
#include "demo.hpp"

