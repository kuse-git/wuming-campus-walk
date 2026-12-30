 // Workshop regression suite. Uses the event queue of the hidden test window.
 {
  auto&m=g.sites();
  const float midX=a.desk.cx(),midY=a.desk.cy();
  g.home(false);g.skip();g.pref.first=false;g.pref.crowd=true;
  const int savedMask=g.pref.mask;float savedBest=g.pref.best[0];
  pass(m.total>=85&&!m.changed&&m.down()==0&&g.fleetSize()==4,"fresh campus and four standard vehicles");
  int regions=0,entries=0;
  for(int i=1;i<SiteMap::count;++i)if(m.valid(i)){
   regions|=1<<places[i-1].area;
   auto&b=m.block[i];
   check(b.box.hi.z>.3f&&b.box.hi.z<100&&b.faces>=50,"Model extent "+to_string(i));
   g.visitPlace(i-1,false);g.workshopChoice(1);g.pitch=.18f;
   if(g.sight().id==i)entries++;
  }
  g.rebuild(true,false);g.home(false);g.skip();
  say(fmt("Workshop: %d groups, %d straight entry sights",m.total,entries));
  pass(regions==127&&entries>=80&&!m.valid(0)&&!m.valid(2)&&!m.valid(72),"workshop spans seven districts, roads and bridges fixed");
  for(int k=0;k<=180;k++){
   Linkage q(k/180.f);
   check(q.teeth.z>.063f&&abs(len(q.tip-q.knee)-2.33f)<.001f&&abs(len(q.knee-q.pivot)-2.82f)<.001f,"bucket linkage clearance");
  }
  pass(true,"linkage pin distances, ground clearance and scoop motion");
  g.backToTitle();tick();
  click(a.desk.W-160,52);
  pass(g.state==WORKSHOP&&!g.work.enabled,"click the title workshop shortcut without changing the world");
  tap(SDL_SCANCODE_N);pass(g.state==PLAY&&!g.work.enabled,"dismiss workshop");
  tap(SDL_SCANCODE_N);tap(SDL_SCANCODE_RIGHT);pass(g.state==WORKSHOP&&g.selected==1,"keyboard workshop selection");
  click(midX-295,midY-36);
  pass(g.digging()&&g.work.enabled&&g.fleetSize()==5&&!g.camera(0).crowds,"workshop excavator summon, crowd paused");
  tick(10);pass(!g.work.cycle&&g.work.shots.empty(),"opening a card does not fire");
  float ori=g.rides[4].yaw;
  key(SDL_SCANCODE_A,true);tick(22);key(SDL_SCANCODE_A,false);tick(4);
  pass(abs(g.rides[4].yaw-ori)>.1f&&g.work.track[0]*g.work.track[1]>0&&min(g.work.track[0],g.work.track[1])<1&&max(g.work.track[0],g.work.track[1])>31,"stationary counter-rotating tracks");
  in.dx=430;tick(30);
  pass(abs(g.work.swivel)>.23f,"slew upper carriage with mouse");
  tap(SDL_SCANCODE_V);pass(g.cab()&&g.camera(.016f).cam.eye.z>2.f,"driver eye in cab");
  tap(SDL_SCANCODE_Q);tick(49);pass(abs(g.work.swivel)<.012f,"cab recenter");
  tap(SDL_SCANCODE_V);tap(SDL_SCANCODE_E);pass(g.on<0&&!g.cab(),"safe excavator dismount");
  g.visitPlace(24,false);tap(SDL_SCANCODE_G);check(g.digging(),"excavator field summon");
  V start=g.player;
  key(SDL_SCANCODE_W,true);
  for(int n=0;n<169&&!g.work.focus.id;n++){a.events();a.logic(1/60.f);in.reset();}
  key(SDL_SCANCODE_W,false);key(SDL_SCANCODE_SPACE,true);tick(22);key(SDL_SCANCODE_SPACE,false);tick(5);
  say(fmt("test drive from (%.2f %.2f) moved %.2f, speed %.2f, aim %d, dist %.2f, yaw %.2f, yaw0 %.2f",start.x,start.y,len(start-g.player),g.pace,g.work.focus.id,g.work.focus.dist,g.yaw,g.rides[4].yaw));
  pass(len(start-g.player)>.72f&&g.work.focus.id==25&&g.pace<.01f,"approach a model, brake and line up bucket");
  auto at=g.work.focus;V trace=at.point-at.normal*.6f,front=at.point+at.normal*1.f;
  auto wallHit=[&]{return g.bounds().probe(front,trace).id;};
  pass(wallHit()==25,"bucket touches a solid wall");
  click(midX,midY);tick(55);
  pass(m.block[25].wear==.5f&&m.down()==0&&wallHit()==25&&!g.work.chips.empty(),"first swing chips a panel, collision intact");
  tick(33);in.mouseDown=true;tick(59);in.mouseDown=false;
  pass(m.down()==1&&m.block[25].moving()&&wallHit()==25,"second swing triggers collapse before removing collision");
  tick(106);pass(m.hidden(25)&&!m.hidden(26)&&wallHit()!=25,"one block removed, adjacent block intact");
  tap(SDL_SCANCODE_E);
  g.place(V(m.block[25].box.mid().xy(),.06f),0);
  tap(SDL_SCANCODE_N);click(midX-220,midY+155);
  pass(!m.down()&&!m.changed&&wallHit()==25&&g.work.chips.empty()&&g.work.enabled&&g.state==PLAY,"restore button returns geometry, clears rubble and retains mode");
  auto pos=g.player;
  pass(len(pos.xy()-m.block[25].box.mid().xy())>9.f&&g.bounds().ceiling(pos.xy(),pos.z+.1f)>pos.z+1.84f,"restore relocates a player inside a returning model");
  g.visitPlace(3,false);g.pref.first=true;tap(SDL_SCANCODE_Y);tick(4);
  pass(g.equipped()&&g.work.tool==ROCKET&&g.work.focus.id==4,"first person reticle finds teaching hall");
  click(midX,midY);pass(g.work.shots.size()==1&&!m.down(),"launched object travels before impact");
  tap(SDL_SCANCODE_BACKSPACE);tick(96);
  pass(g.work.shots.empty()&&!m.down()&&g.work.chips.empty(),"restore cancels pending impacts");
  click(midX,midY);tick(21);pass(m.block[4].moving()&&!m.hidden(4),"impact and animated disassembly");
  tick(120);pass(m.hidden(4)&&g.sight().id!=4,"removed hall no longer blocks camera ray");
  tap(SDL_SCANCODE_BACKSPACE);pass(g.sight().id==4&&!m.down(),"Backspace brings the wall back");
  tap(SDL_SCANCODE_V);tick(24);
  pass(!g.playFirst()&&g.sight().id==4,"third person over-shoulder reticle");
  key(SDL_SCANCODE_A,true);tick(15);key(SDL_SCANCODE_A,false);tick();
  pass(abs(remainderf(g.facing-g.yaw,TAU))<.018f,"third person strafe keeps the tool aligned with the reticle");
  key(SDL_SCANCODE_S,true);tick(15);key(SDL_SCANCODE_S,false);tick();
  pass(abs(remainderf(g.facing-g.yaw,TAU))<.018f,"third person reverse motion preserves aim");
  tap(SDL_SCANCODE_Y);pass(!g.equipped(),"stow launcher");
  auto markSite=[&](int k){
   g.visitPlace(k-1,false);tap(SDL_SCANCODE_U);
   g.pitch=.003f;
   g.place(g.player+V(dir(g.yaw)*4.32f),g.yaw);tap(SDL_SCANCODE_U);tick(3);
   check(g.work.focus.id==k,"pack aim "+to_string(k)+" actual "+to_string(g.work.focus.id));
   click(midX,midY);
  };
  markSite(25);pass(g.work.has(25),"place C4 marker in range");
  click(midX,midY);pass(g.work.tags.empty(),"second click removes marker");
  click(midX,midY);markSite(26);
  pass(g.work.tags.size()==2,"two distinct markers survive travel");
  click(midX,midY,3);pass(g.work.tags.empty()&&m.down()==2&&m.block[25].moving()&&m.block[26].moving(),"right click links marked models only");
  tap(SDL_SCANCODE_ESCAPE);float atPause=m.block[26].fall;tick(41);
  pass(g.state==PAUSE&&m.block[26].fall==atPause,"pause freezes disassembly");
  click(midX+305,midY-180);tick(123);
  pass(g.state==PLAY&&!m.down()&&!m.changed&&g.work.chips.empty(),"click restore on pause page during a collapse");
  for(int k=25;k<=31;++k)markSite(k);
  pass(g.work.tags.size()==6&&!g.work.has(31),"C4 six-group limit");
  tap(SDL_SCANCODE_Q);pass(m.down()==6&&g.work.tags.empty()&&g.work.chips.size()<=640,"keyboard trigger and bounded debris");
  tick(121);
  tap(SDL_SCANCODE_M);tap(SDL_SCANCODE_TAB);pass(g.state==GUIDE,"district map remains available");tap(SDL_SCANCODE_ESCAPE);tap(SDL_SCANCODE_ESCAPE);
  tap(SDL_SCANCODE_N);click(midX+210,midY+151);
  pass(!g.work.enabled&&!m.changed&&m.down()==0&&!g.equipped()&&g.camera(0).crowds&&g.fleetSize()==4,"restore and leave workshop");
  g.home(false);g.skip();
  tap(SDL_SCANCODE_G);tap(SDL_SCANCODE_N);click(midX+245,midY+148);
  pass(!g.work.enabled&&g.on<0&&g.state==PLAY,"exit from cab");
  g.beginRace(0);tap(SDL_SCANCODE_N);tap(SDL_SCANCODE_G);tap(SDL_SCANCODE_Y);tap(SDL_SCANCODE_U);
  pass(g.race==0&&!g.work.enabled&&g.state==PLAY,"no workshop inside trials");
  g.abortRace();g.toPOI(11);tap(SDL_SCANCODE_N);tap(SDL_SCANCODE_U);
  pass(g.zone&&!g.work.enabled,"no workshop in library");
  g.home(false);g.skip();
  a.padButton(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,true);
  a.padButton(SDL_CONTROLLER_BUTTON_BACK,true);tick();
  a.padButton(SDL_CONTROLLER_BUTTON_BACK,false);a.padButton(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,false);tick();
  pass(g.state==WORKSHOP,"controller workshop shortcut");
  tap(SDL_SCANCODE_Y);a.padButton(SDL_CONTROLLER_BUTTON_RIGHTSTICK,true);tick();
  pass(g.work.shots.size()==1,"controller uses the selected tool");
  tap(SDL_SCANCODE_BACKSPACE);tick(54);
  pass(g.work.shots.empty()&&!m.down(),"holding a tool during restore cannot undo the reset");
  a.padButton(SDL_CONTROLLER_BUTTON_RIGHTSTICK,false);tick();
  // Fill all districts to exercise the budget, then restore the complete world twice.
  for(int cycle=0;cycle<2;cycle++){
   int before=m.revision;
   for(int id=1;id<SiteMap::count;id++)if(m.valid(id)){
    auto p=m.block[id].box.mid();
    g.demolish({id,p,UP,0,true},1.f);
   }
   pass(g.work.chips.size()<=640&&m.down()==m.total,"whole campus bounded fragments");
   tick(43);pass(m.changed&&g.work.chips.size()<=640,"all model groups in flight");
   tick(73);
   bool removed=true;
   for(int id=1;id<SiteMap::count;id++)if(m.valid(id))removed&=m.hidden(id);
   pass(removed&&m.revision>before,"whole campus hidden and shadows invalidated");
   tap(SDL_SCANCODE_BACKSPACE);tick(5);
   bool clear=!m.changed&&!m.down()&&g.work.chips.empty();
   for(auto&b:m.block)clear&=b.wear==0&&!b.fall&&!b.pulse;
   pass(clear,"all "+to_string(m.total)+" model groups restored without stale damage");
  }
  g.backToTitle();
  pass(!g.work.enabled&&m.down()==0&&g.pref.mask==savedMask&&g.pref.best[0]==savedBest,"workshop never replaces collection or time records");
  g.skip();
 }
