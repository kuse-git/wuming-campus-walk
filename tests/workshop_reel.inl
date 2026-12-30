// 60 fps in-engine replay, also available as a low-cost contact sheet ("rough").
// The live mixer is sampled directly. No desktop, keyboard or microphone capture.
{
 using namespace ui;
 MoviePipe clip;
 constexpr float dt=1.f/60.f;
 int frame=0;
 auto&desk=a.desk;auto&in=a.in;float cx=desk.cx(),cy=desk.cy();
 if(full)clip.start(w,h,true);
 ofstream bus(full?"../tests/workshop.f32":"../tests/rough.f32",ios::binary);
 vector<float> sample(1600);
 auto sequence=[&](string name,float seconds,auto input,auto paint){
  say(fmt("Take %s %.3f",name.c_str(),frame*dt));
  for(int i=0,count=int(seconds*60+.5f);i<count;i++,frame++){
   float t=dt*i,u=i/float(count-1);
   in.release();in.mx=-55;in.my=-55;input(i,t,u);a.logic(dt);
   if(full||frame%30==0||i==count-1||i==0){
    paint(t,u);
    glCheck("Workshop trailer");
    if(frame%30==0)shot(fmt("r%03d",frame/30));
    if(i==count/2&&full)shot("reel-"+name);
    if(full)clip.frame(w,h);
   }else g.camera(dt);
   a.audio.update(g);a.audio.sample(sample.data(),800);
   bus.write((const char*)sample.data(),sample.size()*sizeof(float));
  }
  say(fmt("End %s: seat %d, marked %d, down %d",name.c_str(),g.on,int(g.work.tags.size()),g.sites().down()));
 };
 auto still=[](int,float,float){};
 auto live=[&](float,float){a.paint(dt);};
 auto cinema=[&](V eye,V aim,float fov){
  bool before=g.cinema;g.cinema=true;
  auto f=g.camera(dt);f.cam.eye=eye;f.cam.fw=unit(aim-eye);f.cam.up=UP;f.cam.fov=fov;f.cam.near=.091f;
  f.fade=1;f.activeLight=0;f.focus=V(aim.xy(),min(aim.z,14.f));
  g.drawWorld(a.gfx,f,w,h);g.cinema=before;
 };
 auto label=[&](string button,string text,float u){
  float opacity=sstep(.0f,.09f,u)*(1-sstep(.86f,1.f,u));
  if(opacity<=.01f)return;
  float x=43,y=desk.H-78+(1-opacity)*13;
  float bw=max(39.f,desk.width(button,17.f,1)+24);
  float rw=bw+desk.width(text,20,1)+59;
  desk.shape({x,y-30,rw,60},15,dark*(opacity*.92f));
  desk.shape({x+13,y-17,bw,34},8,sun*opacity);
  desk.text(button,x+13+bw*.5f,y-.6f,17.f,dark*opacity,1,.5f);
  desk.text(text,x+29+bw,y-.3f,20.f,ivory*opacity,1);
  desk.flush();
 };
 auto ground=[&](V p,float heading){
  g.place(p,heading);g.pref.phase=0;g.pref.first=false;g.hintLeft=g.toastLeft=0;g.trans=1;g.cinema=false;g.set(PLAY);
 };
 auto select=[&](int id){
  g.workshopChoice(id);
  g.toastLeft=0;g.trans=1;
 };
 auto cursor=[&](float x,float y,float f){
  desk.circle({x,y},12.f+4*f,black*.66f);
  desk.circle({x,y},10.f+4*f,ivory,2.35f);
  desk.circle({x,y},4.f+2*f,sun);
  desk.flush();
 };
 g.backToTitle();g.pref.mask=0;g.pref.bgm=true;g.pref.volume=.80f;
 g.time=g.wall=g.enter=0;
 sequence("cover",1.3f,still,live);
 g.start();
 sequence("opening",2.8f,still,live);
 g.panel();
 sequence("menu",2.1f,[&](int i,float t,float u){in.mx=cx-296*sstep(.03f,.52f,u);in.my=cy-44;},[&](float t,float u){
  a.paint(dt);cursor(in.mx,in.my,sstep(.84f,1.f,u));
 });
 g.set(PLAY);ground({-3,22,.04f},0);
 select(0);
 check(g.digging(),"reel summon");
 g.pref.phase=0;g.hintLeft=0;
 sequence("digger",2.9f,[&](int,float t,float u){
   g.yaw=.38f*sinf(u*PI);
   if(t>.59f&&t<1.92f)in.down[SDL_SCANCODE_W]=true;
   if(t>=1.92f)in.down[SDL_SCANCODE_SPACE]=true;
 },[&](float,float u){
  V p=g.player;
  float a=-.943f-.95f*u;
  cinema(p+V(dir(a)*(9.41f-.52f*u),3.02f+.77f*u),p+V(0,.64f,1.874f),52);
  label("G","履带挖掘机",u);
 });
 g.pref.first=true;g.pitch=-.17f;
 sequence("cockpit",1.53f,[&](int,float t,float u){
   g.yaw=.25f*sinf(u*PI);
   in.down[SDL_SCANCODE_W]=true;
 },live);
 g.pref.first=false;g.resetCars();g.visitPlace(24,false);select(0);g.work.swivel=0;
 sequence("approach",1.37f,[&](int,float t,float u){
  if(t<.48f)in.down[SDL_SCANCODE_W]=true;else in.down[SDL_SCANCODE_SPACE]=true;
  if(u>.68f)in.mouseDown=true;
 },live);
 check(g.work.focus.id==25,"reel scoop target");
 sequence("scoop",1.43f,[&](int,float,float){in.mouseDown=true;},[&](float t,float u){
  cinema(g.player+V(-7.87f,.57f-.96f*u,2.67f+.79f*u),g.player+V(0,1.87f,1.79f),59.71f);
  label("左键","按住连续挥铲",u);
 });
 sequence("strike",2.34f,still,[&](float t,float u){
  g.zoom=8.21f+.45f*u;g.pitch=-.255f-.16f*u;a.paint(dt);
 });
 check(g.sites().hidden(25),"reel double strike");
 ground({-81,119,.03f},0);g.pref.first=true;select(1);g.pitch=.29f;
 sequence("launcher",1.6f,[&](int i,float t,float u){
   g.pitch=.29f-.11f*sstep(0,.64f,u);
   if(i==63)in.click=1;
 },live);
 check(g.sites().block[4].fall>0,"reel launcher hit");
 g.stow();g.pref.first=false;
 sequence("facade",1.91f,still,[&](float t,float u){
  cinema({-23-9*u,97+6*u,38+6*u},{-74,196,7.f},62);
  label("Y","火箭筒",u);
 });
 auto packAt=[&](int id,bool first){
  g.pref.first=first;g.visitPlace(id-1,false);g.place(g.player+V(dir(g.yaw)*4.32f),g.yaw);select(2);
  g.pitch=.086f;g.follow=3.74f;
 };
 for(int n=0;n<2;n++){
  packAt(26+n,n==0);
  sequence(n?"second":"first",1.64f,[&](int i,float t,float u){
   g.pitch=.086f-.095f*sstep(.01f,.49f,u);
   if(i==51)in.click=1;
  },live);
  check(g.work.has(26+n),"reel C4 tag");
 }
 sequence("pair",3.36f,[&](int i,float,float){if(i==48)in.click=3;},[&](float,float u){
  cinema({-214.f-8.f*u,456.f+12.f*u,53.f+14.f*u},{-290.f,520.f,10.f-6.f*u},64);
  label("右键","C4 标记一起触发",u);
 });
 check(g.sites().down()==4,"reel linked groups");
 // Use a clear aerial proof of the two affected districts, with the actual
 // on-screen reset control between the before and after views.
 V eye={-416,430,137},focus={-254,465,3};
 ground({-289,484,.1f},0);g.trans=1;
 sequence("before",1.37f,still,[&](float,float u){
   cinema(eye+V(-9,0,7)*(1.f-u),focus,64);
   label("N","拆建工坊",u);
 });
 g.panel();
 sequence("restore",1.67f,[&](int i,float t,float u){
  in.mx=cx-222*sstep(.12f,.7f,u);in.my=cy+152*sstep(.12f,.7f,u);
  if(i==99)in.click=1;
 },[&](float,float u){
   auto f=g.camera(dt);
   f.cam.eye=eye;f.cam.fw=unit(focus-eye);f.cam.up=UP;f.cam.fov=64;f.cam.near=.1f;
   g.drawWorld(a.gfx,f,w,h);desk.running(g,a.gfx.fs.cam,in,60);cursor(in.mx,in.my,sstep(.76f,.97f,u));
 });
 check(g.state==PLAY&&!g.sites().changed,"reel reset button");
 sequence("restored",2.86f,still,[&](float,float u){
  cinema(eye+V(16,2,-10)*u,focus,64);
  label("Backspace","一键复原全校",u);
  if(u<.36f){desk.rect({0,0,desk.W,desk.H},ivory*(.66f*(1-sstep(.0f,.36f,u))));desk.flush();}
 });
 g.rebuild(true,false);g.pref.phase=1;g.home(false);g.trans=1;
 sequence("outro",3.19f,still,[&](float,float u){
  cinema({-63+39*u,9+19*u,104+20*u},{0,382,3},67);
  desk.gradient({0,0,desk.W,desk.H},dark*.06f,dark*.53f);
  float alpha=sstep(.03f,.27f,u);
  desk.shadow("南师漫游",cx,cy-26,97,ivory*alpha,3,.5f,1);
  desk.text("武鸣校区    /    拆建工坊    /    1.2.0",cx,cy+68,21.1f,sun*alpha,1,.5f,1.41f);
  desk.rect({0,0,desk.W,desk.H},black*sstep(.79f,1.f,u));desk.flush();
 });
 if(full)clip.close();
 bus.close();
 say(fmt("Workshop reel complete %d frames, %.2f s",frame,frame*dt));
}
