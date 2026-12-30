// In-engine trailer. Shots use the player simulation, the same collision world and the in-game mixer.
// The close tracking shots override only the camera. No user files or desktop frames are read.
void clipDemo(Campus&a){
 constexpr int rate=60;
 constexpr float dt=1.f/float(rate);
 auto&g=a.game;auto&in=a.in;auto&desk=a.desk;
 bool master=a.record;
 MoviePipe film;
 ofstream out(master?"../tests/demo.f32":"../tests/rehearse.f32",ios::binary);
 if(master)film.start(a.w,a.h);
 double now=nowS();int frame=0;
 vector<float> mixdata(1600);
 g.backToTitle();g.wall=g.enter=g.time=0;g.pref.first=false;g.pref.mask=4095;
 g.pref.crowd=true;g.pref.phase=0;g.pref.quality=2;g.pref.bgm=true;
 auto pose=[&](float x,float y,float angle=0.f){
  g.home(false);g.set(PLAY);g.pref.first=false;g.place({x,y,.04f},angle);g.trans=1;g.cinema=true;
 };
 auto key=[&](SDL_Scancode k){in.key(k,true);};
 auto hold=[&](SDL_Scancode k){in.down[k]=true;};
 auto forward=[&](){hold(SDL_SCANCODE_W);};
 auto badge=[&](string k,string label,string k2="",string label2=""){
  using namespace ui;
  float x=33,y=32,h=50,sz=18;
  auto width=[&](string key,string tx){return max(sz*1.48f,desk.width(key,sz*1.48f*.559f,2)+15)+7+desk.width(tx,sz);};
  float wide=width(k,label)+34;
  if(!k2.empty())wide+=width(k2,label2)+25;
  desk.shape({x,y,wide,h},14,dark*.87f);
  float next=x+17+desk.hint(k,label,x+17,y+25,true,sz);
  if(!k2.empty()){
   desk.rect({next+11,y+15,1.5f,20},dim*.45f);
   desk.hint(k2,label2,next+25,y+25,false,sz);
  }
  desk.flush();
 };
 auto freeCam=[&](V eye,V aim,float fov=68.f){
  auto v=g.camera(dt);
  v.cam.eye=eye;v.cam.fw=unit(aim-eye);v.cam.up=UP;v.cam.fov=fov;v.cam.near=.106f;
  v.focus=V(aim.xy(),min(aim.z,16.f));v.fade=1;v.activeLight=0;
  g.drawWorld(a.gfx,v,a.w,a.h);
 };
 auto side=[&](float angle,float length,float height,float subject,float fov=65.f){
  auto eye=g.player-V(dir(angle)*length)+UP*height;
  float path=g.bounds().cast(g.player+UP*subject,eye);
  if(path<.998f)say(fmt("Line of sight %.2f time %.3f",path,frame*dt));
  freeCam(eye,g.player+UP*subject,fov);
 };
 auto shot=[&](string name,float seconds,auto tick,auto render){
  int n=lroundf(seconds*rate);double tm1=0,tm2=0,tm3=0,tm4=0;int samples=0;
  say("SHOT "+to_string(frame)+" "+name);
  for(int j=0;j<n;++j,++frame){
   float s=float(j)*dt,u=float(j)/max(n-1,1);
   in.release();in.mx=in.my=-55;tick(j,s,u);
   double before=nowS();a.logic(dt);tm1+=nowS()-before;before=nowS();
   bool cut=frame%30==0;
   if(master||cut||j==0||j==n-1){
    render(s,u);tm2+=nowS()-before;before=nowS();samples++;
    if(master)film.frame(a.w,a.h);
    else {
     if(cut)capture(fmt("../tests/re%03d.jpg",frame/30),a.w,a.h);
     if(j==n-1)capture("../tests/cut-"+name+".jpg",a.w,a.h);
    }
    glCheck("showcase");
   }else g.camera(dt);
   tm3+=nowS()-before;before=nowS();
   a.audio.update(g);a.audio.sample(mixdata.data(),800);
   out.write((const char*)mixdata.data(),std::streamsize(mixdata.size()*sizeof(float)));
   tm4+=nowS()-before;
   if(cut)say(fmt("t %05.2f %s x %7.2f y %7.2f z %5.2f speed %5.2f veh %d lift %5.2f first %d act %d pair %5.2f elapsed %.2fs",frame*dt,Game::status(g.state).c_str(),g.player.x,g.player.y,g.player.z,g.pace,g.on,g.on==1?g.rides[1].wheelie:0.f,g.pref.first,g.body.act,g.body.groupSide,nowS()-now));
  }
  say(fmt("PROFILE %s per tick in ms | logic %.3f | draw %.3f | read + encode %.3f | sound %.3f",name.c_str(),1000*tm1/n,1000*tm2/samples,1000*tm3/samples,1000*tm4/n));
 };
 auto live=[&](float,float){a.paint(dt);};
 auto still=[&](int,float,float){};
 shot("book",7.5f,[&](int j,float s,float){if(j==256)key(SDL_SCANCODE_RETURN);if(s>7.1f)forward();},live);
 pose(-3,21);
 shot("walk",5.5f,[&](int,float s,float){
  forward();if(s>=2.83f)hold(SDL_SCANCODE_LSHIFT);
 },[&](float s,float u){
  float b=sstep(2.56f,3.78f,s);
  side(-1.97f+.84f*u,3.53f+.391f*b,1.19f-.26f*b,.941f,65.f);
  if(s<2.83f)badge("W","移动");else badge("W","移动","Shift","奔跑");
 });
 pose(13,16);g.pref.crowd=false;g.call(1);g.trans=1;
 shot("scooter",5.5f,[&](int j,float s,float){
  if(s<4.48f)forward();else hold(SDL_SCANCODE_SPACE);
  if(s>=.744f&&s<4.55f)hold(SDL_SCANCODE_Q);
  if(j==46)key(SDL_SCANCODE_Q);
  if(j==206){g.cinema=false;g.pref.crowd=true;g.toastLeft=0;}
 },[&](float s,float u){
  if(s>=206*dt){a.paint(dt);return;}
  side(2.06f-.93f*sstep(.13f,3.43f,s),4.02f+.42f*u,1.09f+.52f*u,1.007f,64);
  if(s<.744f)badge("2","电动踏板车","W","加速");
  else badge("W","加速","Q","按住翘头");
 });
 pose(-8.5f,24);g.pref.crowd=false;g.call(2);g.trans=1;
 shot("bike",3,[&](int,float s,float){
  forward();if(s>1.81f)hold(SDL_SCANCODE_LSHIFT);
 },[&](float s,float u){
  side(-1.366f-.835f*u,4.205f,1.051f+.51f*u,.932f,62);
  badge("3","山地自行车","Shift","冲刺");
 });
 pose(38.5f,182);g.call(3);g.trans=1;
 shot("car",4,[&](int j,float,float){
  forward();if(j==93){key(SDL_SCANCODE_V);g.cinema=false;g.toastLeft=0;}
 },[&](float s,float u){
  if(g.pref.first)a.paint(dt);
  else{side(2.38f-1.39f*u,5.52f,1.49f-.71f*u,.682f,67);badge("4","敞篷跑车","V","第一人称");}
 });
 g.pref.crowd=true;pose(-39,211);g.call(0);g.trans=1;
 shot("shuttle",2,[&](int,float,float){forward();},[&](float,float u){
  side(-1.67f-.53f*u,5.768f,1.98f-.58f*u,1.24f,63);badge("1","校园观光车");
 });
 pose(-3,42);g.cinema=false;g.yaw=0;g.pitch=-.054f;
 shot("menu",1.5f,[&](int j,float,float){if(!j)key(SDL_SCANCODE_Z);},live);
 auto act=[&](int id,float duration){
  shot("action"+to_string(id),duration,[&](int j,float s,float u){
   if(!j)key(id==6?SDL_SCANCODE_0:SDL_Scancode(SDL_SCANCODE_5+id-1));
   g.yaw=.073f*sinf(TAU*u);g.pitch=-.052f-.041f*u;
  },live);
 };
 act(1,3.75f);act(2,3.75f);act(5,1.875f);act(4,1.625f);act(6,1.33f);act(3,1.172f);
 g.body.cancel(true);g.browse=-1;
 shot("map",4,[&](int j,float,float){
  if(!j)key(SDL_SCANCODE_M);if(j==62)key(SDL_SCANCODE_TAB);
  if(j==110)key(SDL_SCANCODE_6);if(j==175)key(SDL_SCANCODE_5);
 },live);
 shot("tower",2.5f,[&](int j,float s,float u){
  if(!j)key(SDL_SCANCODE_RETURN);
  if(s>.15f)g.pitch=.028f+.323f*sstep(.15f,2.5f,s);
 },live);
 pose(13,41);g.cinema=false;
 shot("jet",5.f,[&](int j,float s,float u){
  if(!j)key(SDL_SCANCODE_F);
  forward();if(s<3.41f){hold(SDL_SCANCODE_SPACE);hold(SDL_SCANCODE_LSHIFT);}
  g.pitch=-.09f-.273f*sstep(.4f,3.73f,s);g.yaw=.014f-.44f*sstep(3.51f,5.f,s);
  if(j==162)g.cinema=true;
 },live);
 pose(-850,-57);
 auto flight=[&](string name,V eye1,V eye2,V aim1,V aim2,float fov,float duration){
  shot(name,duration,still,[&](float,float u){freeCam(lerp(eye1,eye2,u),lerp(aim1,aim2,u),fov);});
 };
 flight("west",{-358,-311,291},{-450,-283,227},{-551,131,0},{-611,145,0},63,2.26f);
 flight("sports",{-146,-97,105},{-205,-72,85},{-254,91,1},{-284,109,0},66,2.23f);
 flight("arts",{253,-96,127},{344,-41,95},{264,142,4},{312,142,6},67,2.25f);
 flight("east",{1161,95,177},{1087,103,136},{955,374,1},{936,402,0},70,2.25f);
 g.pref.phase=1;
 flight("stream",{527,279,13},{569,327,8},{608,376,22},{620,394,22},76,3.25f);
 g.pref.phase=3;
 pose(612,390,PI);g.jet(true,false);
 shot("evening",5.25f,[&](int j,float s,float u){
  g.yaw=.044f;g.pitch=-.13f-.131f*u;hold(SDL_SCANCODE_S);if(s<4.24f)hold(SDL_SCANCODE_SPACE);
 },[&](float,float u){
  a.paint(dt);
  if(u>.675f){desk.rect({0,0,desk.W,desk.H},ui::black*sstep(.675f,1.f,u));desk.flush();}
 });
 say(fmt("END %d frames @ 60 fps / %.2f seconds",frame,frame*dt));
 out.close();if(master)film.close();say("CAPTURE DONE");
}

