// Game members. All workshop state lives in this session only.
 SiteMap& sites()const{return stage->outside.sites;}
 bool digging()const{return on==EXCAVATOR;}
 bool equipped()const{return work.enabled&&on<0&&work.tool!=FREE_HANDS&&!zone&&!body.act;}
 bool cab()const{return digging()&&pref.first;}
 void panel(){
  if(zone||race>=0){notify(zone?"请离开室内后打开拆建工坊":"退出计时挑战后再打开拆建工坊");return;}
  if(state==PAUSE)set(PLAY);
  open(WORKSHOP);selected=digging()?0:equipped()?int(work.tool):0;work.flash=0;
 }
 void stow(){work.tool=FREE_HANDS;work.focus={};work.cycle=0;work.fired=false;}
 void rebuild(bool leave=false,bool announce=true){
  auto&m=sites();
  int count=m.down();
  // Restore original geometry and collision together. Keep a clear view from
  // outside, relocate only occupants standing inside the returning volumes.
  int recover=-1;
  if(!zone&&m.obstructed(player,on>=0?3.f:.54f)){
   for(int id=1;id<SiteMap::count;id++){
    auto&g=m.block[id];if(g.fall<=0)continue;
    if(recover<0||l2(g.box.mid().xy()-player.xy())<l2(m.block[recover+1].box.mid().xy()-player.xy()))recover=id-1;
   }
  }
  bool park=false;
  for(int k=0;k<RIDE_COUNT;k++)if(m.obstructed(rides[k].p,3.5f)){
   park=true;if(k==on&&recover<0)recover=nearestPlace(player.xy());
  }
  if(park&&on>=0&&recover<0)recover=nearestPlace(player.xy());
  const bool dismount=leave&&digging();
  if(dismount&&recover<0)exitRide();
  m.reset();work.resetEffects();
  if(park)resetCars();
  if(recover>=0){
   V safePoint;float a;
   if(accessPoint(recover,safePoint,a))place(safePoint,a);
   else home(false);
  }else if(dismount&&on>=0)home(false);
  if(leave){
   work=Workshop{};rides[EXCAVATOR]=Ride{};rides[EXCAVATOR].p={-22,-14,.02f};
  }
  if(announce){
   work.restore=1.28f;sound(REBUILD);toastLeft=0;
   notify(leave?"已回到漫游模式  ·  校园已复原":count?fmt("校园已复原   ·   %d 组建筑",count):"校园已复原  ·  已清除标记和碎块");
  }
 }
 void workshopChoice(int i){
  bool fromPage=state==WORKSHOP;
  if(fromPage)set(PLAY);
  if(zone||race>=0){notify("拆建工坊只在室外自由漫游时开放");return;}
  if(i==3||i==4){rebuild(i==4);return;}
  if(i<0||i>2)return;
  if(i==0&&(flying||wet||!grounded||player.z>5.42f)){notify("请先在室外平地着陆，再召唤挖掘机");return;}
  if(i&&on>=0){exitRide();if(on>=0)return;}
  if(!fromPage&&i&&work.enabled&&work.tool==Tool(i)){
   stow();notify("工具已收起   ·   N 拆建工坊");sound(MENU);return;
  }
  bool was=work.enabled;work.enabled=true;
  body.reset();cinema=false;stampLeft=hintLeft=0;nav=-1;hasCustom=false;
  if(i==0){
   if(digging()){notify("左键挥铲   ·   Q 转台回正   ·   E 下车");return;}
   call(EXCAVATOR);
   if(!digging()){work.enabled=was;return;}
   work.swivel=0;work.track[0]=work.track[1]=0;
   pitch=-.218f;notify("移动鼠标旋转机械臂   ·   按住左键连续挥铲",2.8f);
  }else{
   stow();work.tool=Tool(i);facing=yaw;pitch=max(-.018f,pitch);sound(SNAP);
   notify(i==1?"火箭筒   ·   左键发射   ·   再按 Y 收起":"C4   ·   靠近模型按左键标记   ·   右键一起触发",2.6f);
  }
 }
 static V ejected(V v){return len(v)<.01f?UP:unit(v);}
 M turntable()const{return vehiclePose(EXCAVATOR)*Z(-work.swivel);}
 SurveyHit bucketTarget()const{
  const M mat=turntable();auto&c=stage->outside;
  SurveyHit pick;float nearest=999;
  // The bucket is a little over one metre wide. Sample both cheeks too,
  // so a narrow post or the corner of a doorway cannot pass through the scoop.
  for(float h:{1.96f,1.23f,2.86f,.74f,.34f})for(float x:{.34f,-.148f,.828f}){
   V origin=mat*V(x,.27f,h),end=mat*V(x,5.94f,h);
   auto m=c.probe(origin,end);
   // Each sample is occlusion tested. A step under one edge of the scoop
   // must not cancel a valid contact higher up on the same pass.
   if(!m.surface)continue;
   float rank=m.dist+(sites().available(m.id)?0.f:9.f);
   if(rank<nearest){nearest=rank;pick=m;}
  }
  if(!pick.surface)pick.point=mat*Linkage(.55f).teeth;
  return pick;
 }
 SurveyHit sight(){
  if(digging())return bucketTarget();
  if(!equipped())return {};
  Camera cam=camera(0).cam;
  float range=work.tool==PACK?6.6f:172.f;
  V start=player+UP*1.43f;
  float advance=max(0.f,dot(start-cam.eye,cam.fw));
  auto&scene=stage->outside;
  SurveyHit hit=scene.probe(cam.eye,cam.eye+cam.fw*(range+advance));
  // A third-person camera cannot act through an intervening facade.
  if(hit.surface&&dot(hit.point-start,cam.fw)<-.28f)return {};
  V from=start+V(rightward(yaw)*.176f);
  if(hit.surface){
   auto near=scene.probe(start,from);
   if(near.surface)hit=near;
   else {
    auto block=scene.probe(from,hit.point);
    if(block.surface&&block.id!=hit.id&&len(hit.point-block.point)>.21f)hit=block;
   }
  }
  hit.dist=len(hit.point-start);
  if(hit.dist>range+.24f)hit.id=0;
  return hit;
 }
 void demolish(SurveyHit h,float power){
  auto&m=sites();auto id=h.id;
  if(!m.available(id)){
   work.emit(h.point,12,2.4f,.17f,min(h.point.z,.11f),0);sound(BUMP);
   return;
  }
  auto&g=m.block[id];g.wear=min(1.f,g.wear+power);g.contact=h.point;g.pulse=.85f;
  m.changed=true;work.shake=max(work.shake,.17f);
  work.emit(h.point+h.normal*.19f,36,5.4f,.41f,.105f,id);
  if(g.wear<.999f){sound(CRACK);return;}
  g.fall=.0001f;m.revision++;work.shake=.38f;
  if(id==3){if(nav==2||nav==11)nav=-1;}
  work.tags.erase(remove_if(work.tags.begin(),work.tags.end(),[id](const ModelTag&tag){return tag.id==id;}),work.tags.end());
  if(find(sounds.begin(),sounds.end(),SPLIT)==sounds.end())sound(SPLIT);
  notify(string(places[id-1].name)+"  ·  已拆除",1.45f);
 }
 void triggerTags(){
  if(work.tags.empty()){notify("先用左键放置 C4 标记",1.32f);return;}
  auto targets=work.tags;work.tags.clear();
  for(auto&v:targets)demolish({v.id,v.p,v.n,0,true},1.f);
  if(targets.size()>1)notify(fmt("已联动拆除 %d 组建筑",int(targets.size())));
 }
 void playTools(const Input&in,float dt){
  if(!work.enabled||zone||state!=PLAY)return;
  if(in.tap(SDL_SCANCODE_BACKSPACE)){work.waitRelease=in.mouseDown||in.held(SDL_SCANCODE_RETURN);return;}
  bool down=in.mouseDown||in.held(SDL_SCANCODE_RETURN);
  bool press=in.click==SDL_BUTTON_LEFT||in.tap(SDL_SCANCODE_RETURN);
  if(!down||press)work.waitRelease=false;
  if(work.waitRelease)return;
  if(equipped())facing=turn(facing,yaw,damp(29.f,dt));
  bool fire=press||down;
  bool secondary=in.click==SDL_BUTTON_RIGHT;
  if(digging()){
   if(secondary)yaw=rides[on].yaw;
   work.swivel=turn(work.swivel,remainderf(yaw-rides[on].yaw,TAU),damp(7.8f,dt));
   work.focus=sight();
   if(fire&&work.cycle<=0){
    work.cycle=.0001f;work.fired=false;sound(SCOOP);
   }
  }else if(equipped()){
   work.focus=sight();
   if(work.tool==PACK&&secondary){triggerTags();return;}
   if((secondary||in.tap(SDL_SCANCODE_Q))&&work.tool==ROCKET){stow();sound(MENU);return;}
   if(work.tool==ROCKET&&fire&&work.cool<=0){
    Camera c=camera(0).cam;
    V origin=playFirst()?c.eye+c.right()*.23f+c.fw*.79f-c.u()*.17f:player+V(rightward(yaw)*.32f,1.46f)+look(yaw,pitch)*.48f;
    auto hit=work.focus;
    if(!hit.surface)hit.point=c.eye+c.fw*169.f;
    if(hit.dist<.92f&&hit.surface)origin=player+UP*1.45f;
    work.shots.push_back({origin,hit.point,origin,hit.id,0,clamp(len(hit.point-origin)*.014f,.14f,1.6f)});
    work.flash=.16f;work.shake=.12f;work.cool=.63f;sound(LAUNCH);
   }
   if(work.tool==PACK&&press){
    auto m=work.focus;
    if(!sites().available(m.id)){notify("靠近可拆模型，让准星变为金色",1.13f);return;}
    if(work.has(m.id)){
     auto&tags=work.tags;tags.erase(remove_if(tags.begin(),tags.end(),[&](auto&v){return v.id==m.id;}),tags.end());
     notify("已撤下标记",.98f);sound(SNAP);
    }else if(work.tags.size()<Workshop::limit){
     work.tags.push_back({m.id,m.point+m.normal*.095f,m.normal});work.flash=.18f;sound(PING);
     notify(fmt("已标记  %d / %d   ·   右键触发",int(work.tags.size()),Workshop::limit),1.38f);
    }else notify("当前标记已满，右键触发");
   }
  }else work.focus={};
 }
 void stepWorks(float dt){
  work.restore=max(0.f,work.restore-dt);
  if(!work.enabled)return;
  for(auto*t:{&work.cool,&work.flash,&work.shake})*t=max(0.f,*t-dt);
  if(digging()&&work.cycle>0){
   work.cycle+=dt/1.34f;
   if(work.cycle>=.60f&&!work.fired){
    work.fired=true;auto hit=bucketTarget();
    if(hit.surface)demolish(hit,.5f);
    else {auto p=turntable()*Linkage(.64f).teeth;work.emit(p,7,1.24f,.12f,.11f,7);if(toastLeft<.1f)notify("向前靠近建筑，再挥铲",1.4f);}
   }
   if(work.cycle>=1.f)work.cycle=0;
  }else work.cycle=0;
  for(auto&v:work.shots){
   v.age+=dt;v.point=lerp(v.from,v.end,sat(v.age/v.duration));
   if(v.age>=v.duration){
    demolish({v.id,v.end,ejected(v.from-v.end),0,true},1.f);
    work.emit(v.end,24,3.84f,.18f,.07f,v.id+42);
   }
  }
  work.shots.erase(remove_if(work.shots.begin(),work.shots.end(),[](auto&s){return s.age>=s.duration;}),work.shots.end());
  int id=0;
  for(auto&g:sites().block){
   ++id;g.pulse=max(0.f,g.pulse-dt*2.7f);if(!g.moving())continue;
   float old=g.fall;g.fall=min(1.f,old+dt/1.61f);
   if(old<.51f&&g.fall>=.51f){
    auto r=g.box.half();auto p=g.box.mid();
    for(int a=0;a<11;a++){
     P2 q=dir(a*2.4f);V origin=p+V(r.x*q.x,r.y*q.y,-p.z+1.26f);
     work.emit(origin,9,3.46f,.76f,.109f,id*41+a);
    }
   }
   if(g.gone()){
    sites().revision++;
    if(!zone&&grounded&&!flying&&player.z>1&&bounds().floor(player.xy(),player.z+.25f).z<player.z-.6f)grounded=false;
   }
  }
  for(auto&p:work.chips){
   p.age+=dt;p.v.z-=dt*13.8f;p.p+=p.v*dt;
   if(p.p.z<p.floor){p.p.z=p.floor;p.v.z=abs(p.v.z)*.33f;p.v.x*=.65f;p.v.y*=.65f;}
  }
  work.chips.erase(remove_if(work.chips.begin(),work.chips.end(),[](auto&v){return v.age>=v.duration;}),work.chips.end());
 }
