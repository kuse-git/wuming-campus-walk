// Part of the same hidden SDL self-test. Check both gameplay and the keybindings.
 {
  g.pref.first=false;g.pref.crowd=true;g.pref.bgm=true;
  auto w=SDL_SCANCODE_W,q=SDL_SCANCODE_Q;
  for(int id=0;id<PLACE_COUNT;++id){
   V pos;float ang=0;bool space=g.accessPoint(id,pos,ang);
   check(space,"No safe outdoor entry: "+string(places[id].name));
   g.visitPlace(id,false);
   Input idle;
   for(int i=0;i<15;++i)g.advance(idle,1.f/60.f);
   check(g.state==PLAY&&g.grounded&&!g.wet&&len(g.player-pos)<.14f&&g.camera(.035f).cam.eye.z>g.player.z+.32f&&g.follow>.86f,"Bad arrival: "+string(places[id].name));
   check(g.player.z<1.1f&&len(g.player.xy()-places[id].entry)<26.f,"Arrival anchor drift");
  }
  pass(PLACE_COUNT==108&&DISTRICT_COUNT==7,"108 safe outdoor entries / seven map districts");
  tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_M);tap(SDL_SCANCODE_TAB);
  pass(g.state==GUIDE&&g.selected>=0&&g.selected<PLACE_COUNT,"district directory");
  tap(SDL_SCANCODE_6);pass(places[g.selected].area==5,"map number selects district");
  tap(SDL_SCANCODE_DOWN);tap(SDL_SCANCODE_G);
  pass(g.state==PLAY&&g.hasCustom&&g.customTitle=="超市","track selected building by name");
  tap(SDL_SCANCODE_M);click(a.desk.W*.5f-91,a.desk.H*.5f-282);
  pass(g.state==GUIDE,"click directory toggle");
  tap(SDL_SCANCODE_RIGHT);tap(SDL_SCANCODE_RETURN);
  pass(g.state==PLAY&&!g.hasCustom&&len(g.player.xy()-P2{992,400})<12.f,"jump to Lan sports hall");
  tap(SDL_SCANCODE_M);tap(SDL_SCANCODE_TAB);tap(SDL_SCANCODE_ESCAPE);
  pass(g.state==MAP,"escape from district view");tap(SDL_SCANCODE_M);tap(SDL_SCANCODE_HOME);
  auto pad=[&](int button,bool down){a.padButton(button,down);tick();};
  auto padTap=[&](int b){pad(b,true);pad(b,false);};
  pad(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,true);padTap(SDL_CONTROLLER_BUTTON_DPAD_UP);
  pad(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,false);pass(g.state==ACTIONS,"pad action shortcut");padTap(SDL_CONTROLLER_BUTTON_B);
  pad(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,true);padTap(SDL_CONTROLLER_BUTTON_DPAD_LEFT);
  pass(g.on==2,"pad bicycle");padTap(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);pass(g.on==3,"pad roadster");
  pad(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,false);padTap(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
  pad(SDL_CONTROLLER_BUTTON_LEFTSTICK,true);pass(g.on==1&&a.in.held(SDL_SCANCODE_Q),"pad wheelie hold");pad(SDL_CONTROLLER_BUTTON_LEFTSTICK,false);
  tap(SDL_SCANCODE_HOME);
  for(float blend:{0.f,1.f}){
   float reach=cycleMeters(blend);float off=blend==0?.572f:.292f;
   float err=0,lowest=100,top=0;
   for(int s:{-1,1}){
    float origin=locomotionFoot(s<0?0:PI,s,blend,1).y;
    for(int i=0;i<=360;i++){
     float u=i/360.f;auto f=locomotionFoot(TAU*u+(s<0?0:PI),s,blend,1);
     if(u<off)err=max(err,abs(f.y+reach*u-origin));
     lowest=min(lowest,f.z-soleClearance(f.pitch));top=max(top,f.z);
    }
   }
   pass(err<.0001f&&lowest>-.0005f&&top>(blend>0?.39f:.20f),blend>0?"sprint stance, toe clearance and recovery":"walking stance, toe clearance and recovery");
  }
  tap(SDL_SCANCODE_HOME);
  key(w,true);tick(107);
  pass(abs(g.pace-WALK_SPEED)<.04f&&g.move>.97f&&g.jog<.01f,"walk speed and gait blend");
  key(SDL_SCANCODE_LSHIFT,true);tick(73);
  pass(abs(g.pace-RUN_SPEED)<.07f&&g.jog>.97f,"sprint blend");
  key(SDL_SCANCODE_LSHIFT,false);key(w,false);tick(65);
  pass(g.move<.02f&&g.jog<.02f,"return to idle without skating");
  tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_2);
  key(q,true);tick(24);pass(g.rides[1].wheelie==0,"stationary scooter cannot tip");
  key(w,true);tick(73);
  auto&r=g.rides[1];V rear(0,-.61f,.244f),front(0,.604f,.244f);
  M flat=T(r.p)*Z(-r.yaw)*X(r.slope)*Y(r.roll),raised=g.vehiclePose(1);
  pass(r.wheelie>.51f&&r.wheelie<.756f&&(raised*front).z-(flat*front).z>.568f,"scooter wheelie lifts the front wheel");
  pass(len(raised*rear-flat*rear)<.0002f,"wheelie keeps rear axle on pivot");
  tap(SDL_SCANCODE_V);pass(g.playFirst()&&g.camera(.01667f).cam.eye.z>g.player.z+1.27f,"first-person during wheelie");tap(SDL_SCANCODE_V);
  key(q,false);tick(36);pass(r.wheelie<.018f,"release Q to settle");
  key(q,true);tick(28);pass(r.wheelie>.49f,"repeat wheelie");
  key(SDL_SCANCODE_SPACE,true);key(w,false);tick(26);
  pass(r.wheelie<.016f,"braking lowers the front wheel");
  key(q,false);key(SDL_SCANCODE_SPACE,false);tap(SDL_SCANCODE_E);
  pass(g.on<0&&!g.occupied(g.player.xy(),g.player.z,.304f),"dismount into free space");
  for(int j:{2,3}){
   tap(SDL_SCANCODE_HOME);tap(j==2?SDL_SCANCODE_3:SDL_SCANCODE_4);
   pass(g.on==j,"summon new vehicle "+to_string(j+1));
   auto start=g.player;
   key(w,true);tick(72);key(SDL_SCANCODE_A,true);tick(19);key(SDL_SCANCODE_A,false);key(w,false);tick();
   pass(len(start-g.player)>4&&g.facing<-.104f&&g.pace>(j==2?5:14)&&abs(g.rides[j].spin)>.01f,"new vehicle drive and steering");
   if(j==2)pass(abs(g.rides[j].crank)>.025f&&a.audio.channel[Speaker::ENGINE].gain==0,"pedals turn without motor noise");
   tap(q);tick(10);pass(g.rides[j].wheelie==0,"stunt is scooter-specific");
   tap(SDL_SCANCODE_V);pass(g.playFirst()&&g.camera(.033f).cam.eye.z>g.player.z+1.0f,"new vehicle cockpit");tap(SDL_SCANCODE_V);
   key(SDL_SCANCODE_SPACE,true);tick(67);key(SDL_SCANCODE_SPACE,false);tick();
   pass(g.pace<.01f,"new vehicle brake");
   tap(SDL_SCANCODE_E);pass(g.on<0,"new vehicle exit");
   tap(j==2?SDL_SCANCODE_KP_3:SDL_SCANCODE_KP_4);pass(g.on==j,"new vehicle keypad");
  }
  tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_Z);
  pass(g.state==ACTIONS,"action picker");
  tap(SDL_SCANCODE_RIGHT);tap(SDL_SCANCODE_DOWN);pass(g.selected==4,"navigate 3 by 2 picker");
  tap(SDL_SCANCODE_RETURN);tick(33);
  pass(g.state==PLAY&&g.body.act==5&&g.body.alpha()>.99f,"play selected gesture");
  pass(a.audio.channel[Speaker::BOUNCE].gain>.4f&&a.audio.channel[Speaker::MUSIC].gain<.002f,"dance beat replaces ambient music");
  tap(SDL_SCANCODE_B);pass(a.audio.channel[Speaker::BOUNCE].gain==0,"B turns dance music off");tap(SDL_SCANCODE_B);
  tap(SDL_SCANCODE_9);tick(25);pass(g.body.act==0&&a.audio.channel[Speaker::MUSIC].gain>0,"toggle dance and restore music");
  tap(SDL_SCANCODE_Z);tap(SDL_SCANCODE_ESCAPE);pass(g.state==PLAY&&g.body.act==0,"dismiss picker");
  tap(SDL_SCANCODE_Z);click(a.desk.W*.5f+244,a.desk.H*.5f-83);tick(27);
  pass(g.body.act==3,"click to wave");tick(197);pass(!g.body.act,"one-shot gesture finishes");
  SDL_Scancode acts[]={SDL_SCANCODE_5,SDL_SCANCODE_6,SDL_SCANCODE_7,SDL_SCANCODE_8,SDL_SCANCODE_9,SDL_SCANCODE_0};
  for(int j=0;j<NACTS;++j){
   tap(acts[j]);tick(32);
   pass(g.body.act==j+1&&!g.body.stopping&&g.body.weight>.99f,"gesture key "+to_string((j+5)%10));
   if(j==1)pass(abs(g.body.groupSide)>1.f,"duet when space is available");
  }
  key(w,true);tick(20);key(w,false);tick(25);pass(!g.body.act&&g.on<0,"moving cancels gesture");
  g.pref.crowd=false;tap(SDL_SCANCODE_V);tap(SDL_SCANCODE_KP_6);tick(35);
  pass(g.body.act==2&&g.body.groupSide==0&&g.pref.first&&!g.playFirst(),"solo and temporary third-person");
  tap(SDL_SCANCODE_KP_6);tick(20);pass(g.playFirst(),"restore saved perspective");
  g.pref.crowd=true;tap(SDL_SCANCODE_V);tap(SDL_SCANCODE_F);tap(SDL_SCANCODE_Z);tap(SDL_SCANCODE_5);
  pass(g.state==PLAY&&g.flying&&!g.body.act,"disable gesture while flying");
  tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_4);tap(SDL_SCANCODE_6);pass(g.on==3&&!g.body.act,"disable gesture while driving");
  for(auto k:{SDL_SCANCODE_2,SDL_SCANCODE_3,SDL_SCANCODE_4,SDL_SCANCODE_1}){tap(k);pass(g.on==numberKey(k),"switch vehicle with fleet parked");}
  tap(SDL_SCANCODE_HOME);
 }
