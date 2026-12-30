// In-engine captures only. Never uses or saves the desktop player's profile.
g.start();g.skip();g.pref.first=false;g.pref.quality=2;g.pref.phase=0;g.time=54;g.trans=1;g.pref.mask=4095;
auto step=[&](float t, bool hold=false){
 Input in;in.mouseDown=hold;
 int n=max(1,int(ceilf(t*60)));
 for(int i=0;i<n;i++){g.advance(in,t/n);g.camera(t/n);}
};
auto snap=[&](string name){
 g.trans=1;g.toastLeft=g.stampLeft=0;a.paint(.071f);shot(name);
};
auto orbit=[&](string name,V off,V aim,float fov=60){
 bool save=g.cinema;g.cinema=true;g.trans=1;
 FrameState f=g.camera(.01666f);
 f.cam.eye=g.player+off;f.cam.fw=unit(g.player+aim-f.cam.eye);f.cam.up=UP;f.cam.fov=fov;f.cam.near=.06f;
 g.drawWorld(a.gfx,f,w,h);shot(name);g.cinema=save;
};
auto checkModels=[&]{
 int n=0;
 for(int id=1;id<SiteMap::count;++id){
  auto&b=g.sites().block[id];
  if(!b.faces){say(fmt("STATIC %d %s",id,places[id-1].name));continue;}
  auto mid=b.box.mid(),half=b.box.half();
  g.visitPlace(id-1,false);g.workshopChoice(1);g.pitch=.18f;g.trans=1;
  auto hit=g.sight();
  say(fmt("MODEL %3d %6d at(%6.1f %6.1f) size(%5.1f %5.1f %5.1f) entry(%6.2f %6.2f) hits %3d at %5.2f  %s",id,b.faces,mid.x,mid.y,half.x*2,half.y*2,b.box.hi.z,g.player.x,g.player.y,hit.id,hit.dist,places[id-1].name));
  n+=hit.id==id;
 }
 say(fmt("Front views %d of %d",n,g.sites().total));
 g.rebuild(true,false);g.home(false);g.skip();
};
auto nearModel=[&](int id,float d){
 g.visitPlace(id-1,false);g.workshopChoice(1);g.pitch=.066f;
 auto v=g.sight();
 if(v.id!=id){say(fmt("Front view obstruction %d at %d",v.id,id));return;}
 auto p=g.player+V(dir(g.yaw)*(v.dist-d));
 g.place(p,g.yaw);
};
if(string(argv[1])!="workshop"){
 #include "workshop_reel.inl"
}else{
 checkModels();
 g.backToTitle();snap("work-title");g.start();g.skip();g.panel();snap("work-panel");
 g.workshopChoice(0);step(.2f);
 say(fmt("Home excavator %d at %.2f %.2f",g.on,g.player.x,g.player.y));
 snap("work-drive");
 orbit("work-detail",{-6.72f,6.1f,3.11f},{0,.6f,1.94f},52);
 orbit("work-side",{7.6f,4.48f,2.59f},{0,1,1.98f},52);
 g.pref.first=true;snap("work-cab");g.pref.first=false;
 g.home(false);g.visitPlace(3,false);g.workshopChoice(1);
 g.pitch=.23f;step(.69f);snap("work-shoulder");
 orbit("work-hand",{-2.62f,1.77f,1.67f},{0,0,1.08f},55);
 g.pref.first=true;step(.1f);snap("work-rocket");
 auto h0=g.sight();say(fmt("Rocket %d dist %.2f",h0.id,h0.dist));
 step(.07f,true);snap("work-firing");step(.814f);snap("work-break");step(1.52f);snap("work-rubble");
 g.rebuild();step(1.4f);snap("work-repair");
 g.pref.first=false;
 nearModel(4,4.5f);
 g.workshopChoice(2);step(.18f);
 Input one;one.click=1;g.advance(one,.015f);
 say(fmt("Pack %d tags %d pos %.2f %.2f",g.work.focus.id,int(g.work.tags.size()),g.player.x,g.player.y));
 snap("work-pack");g.pref.first=true;step(.15f);snap("work-pack-fp");g.pref.first=false;
 g.rebuild(true,false);
 // Drive up to a visible facade using an ordinary summon and steering.
 for(int key:{4,5,16,18,25,27,34,38,62,69,84,102}){
  g.resetCars();g.visitPlace(key-1,false);
  g.workshopChoice(0);
  Input drive;drive.key(SDL_SCANCODE_W,true);
  for(int f=0;f<205;++f){
   if(g.bucketTarget().id==key)break;
   g.advance(drive,1.f/60);
  }
  auto t=g.bucketTarget();
  say(fmt("DRV %2d car %d origin(%.2f %.2f) yaw %.2f hit %d %.2f",key,g.on,g.player.x,g.player.y,g.yaw,t.id,t.dist));
 }
 g.resetCars();
 g.visitPlace(24,false);
 g.workshopChoice(0);Input drive;drive.key(SDL_SCANCODE_W,true);
 for(int f=0;f<190&&g.bucketTarget().id!=25;f++)g.advance(drive,.01666f);
 g.rides[4].vel=0;step(.62f);
 auto hh=g.bucketTarget();say(fmt("Dig %d at %.2f %.2f facing %.3f hit %d dist %.2f",g.on,g.player.x,g.player.y,g.yaw,hh.id,hh.dist));
 snap("work-dig");step(.51f,true);snap("work-swing");orbit("work-swing-side",{-8,-.28f,3.18f},{0,1.64f,1.73f},54);
 step(.605f,true);snap("work-chip");step(1.92f,true);snap("work-demo");step(1.83f);snap("work-after");
 g.rebuild(true,false);g.home(false);g.skip();
 g.work.enabled=true;
 for(int i=1;i<SiteMap::count;i++)if(g.sites().valid(i)){
  g.sites().block[i].wear=g.sites().block[i].fall=1;
 }
 g.sites().changed=true;g.sites().revision++;
 for(int k=0;k<7;k++){
  float x[]={-9,-255,-592,311,616,662,958};
  float y[]={279,334,142,313,418,176,369};
  g.place({x[k],y[k],.1f},0);g.trans=1;
  orbit("work-survey"+to_string(k),{117,-317,348},{0,0,-12},75);
 }
 g.mapPage();snap("work-map");g.guidePage();snap("work-guide");
 g.set(PLAY);g.rebuild(true,false);g.home(false);g.skip();
 say("Workshop review complete");
}
