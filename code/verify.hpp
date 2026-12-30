#pragma once
#include "app.hpp"
// Deterministic checks exercise the same SDL event pump, game physics and renderer as the desktop game.
// No profile is read or saved. No keyboard, mouse or audio events are sent to the desktop.
static void verify(Campus&a){
 Game&g=a.game;Input&in=a.in;
 auto pass=[](bool test,string what){check(test,"Verification: "+what);say("ok  "+what);};
 auto key=[&](SDL_Scancode k,bool on){
  SDL_Event e={};e.type=on?SDL_KEYDOWN:SDL_KEYUP;e.key.windowID=SDL_GetWindowID(a.win);e.key.keysym.scancode=k;e.key.keysym.sym=SDL_GetKeyFromScancode(k);e.key.state=on?SDL_PRESSED:SDL_RELEASED;SDL_PushEvent(&e);
 };
 auto tick=[&](int n=1){
  for(int j=0;j<n;j++){
   a.events();a.logic(1/60.f);a.audio.update(g);
   if(j==n-1)a.paint(1/60.f);
   in.reset();
  }
 };
 auto tap=[&](SDL_Scancode k){key(k,true);key(k,false);tick();};
 auto click=[&](float x,float y,int which=1){
  SDL_Event e={};e.type=SDL_MOUSEBUTTONDOWN;e.button.windowID=SDL_GetWindowID(a.win);e.button.x=int(x*a.lw/a.desk.W);e.button.y=int(y*a.lh/a.desk.H);e.button.button=which;e.button.state=SDL_PRESSED;
  SDL_PushEvent(&e);e.type=SDL_MOUSEBUTTONUP;e.button.state=SDL_RELEASED;SDL_PushEvent(&e);tick();
 };
 tick(3);
 pass(!g.quit&&g.state==TITLE&&a.stage.outside.tri.size()>300000&&a.gfx.trianglesDrawn>9000,"campus / cover");
 pass(a.desk.glyphs[0].size()>300&&a.desk.glyphs[3].size()>=6,"Chinese interface");
 // Exercise the IME only on this test process's own hidden window.
 auto&buttons=a.buttons;
 say(fmt("Keyboard locale %d, SDL text %d",int(LOWORD(ULONG_PTR(GetKeyboardLayout(0)))),int(SDL_IsTextInputActive())));
 pass(buttons.gameOnly(),"game window excludes text composition");
 for(auto what:{0,int(SDL_WINDOWEVENT_FOCUS_GAINED),int(SDL_WINDOWEVENT_RESTORED)}){
  SDL_StartTextInput();
  bool started=SDL_IsTextInputActive()==SDL_TRUE;
  SDL_Event e={};e.type=what?SDL_WINDOWEVENT:SDL_KEYMAPCHANGED;
  e.window.windowID=SDL_GetWindowID(a.win);e.window.event=Uint8(what);
  a.event(e);
  pass(started&&buttons.gameOnly(),what==0?"input language switch":what==SDL_WINDOWEVENT_FOCUS_GAINED?"regain game focus":"window restored");
 }
 if(auto temp=ImmCreateContext()){
  auto old=buttons.previous;
  ImmAssociateContext(buttons.handle,temp);
  auto ime=ImmGetContext(buttons.handle);
  bool attached=ime==temp;
  if(ime)ImmReleaseContext(buttons.handle,ime);
  buttons.checkMode(buttons.nextInputCheck);
  bool detached=buttons.gameOnly();
  ImmAssociateContext(buttons.handle,nullptr);
  buttons.previous=old;ImmDestroyContext(temp);
  pass(attached&&detached,"recover from a silently reattached private IME context");
 }
 a.events();
 for(auto &w:a.audio.wave)check(w.count>2000,"Audio missing");
 tick();vector<float> mix(96000);a.audio.sample(mix.data(),48000);
 float pk=0;for(float q:mix)pk=max(pk,abs(q));
 pass(pk>.002f&&pk<1.f,"all audio decoded / offline mixer");
 tap(SDL_SCANCODE_H);pass(g.state==HELP,"open controls");tap(SDL_SCANCODE_ESCAPE);
 tap(SDL_SCANCODE_RETURN);pass(g.state==OPENING,"book intro");
 tick(50);tap(SDL_SCANCODE_SPACE);pass(g.state==PLAY&&!g.flying,"skip intro");
 auto start=g.player;
 key(SDL_SCANCODE_W,true);tick(84);key(SDL_SCANCODE_W,false);tick();
 pass(g.player.y-start.y>2&&g.grounded&&g.on<0,"walk and stop");
 bool current=g.pref.first;tap(SDL_SCANCODE_V);pass(current!=g.pref.first,"first-person camera");
 SDL_Event move={};move.type=SDL_MOUSEMOTION;move.motion.windowID=SDL_GetWindowID(a.win);move.motion.xrel=100;move.motion.yrel=-9;SDL_PushEvent(&move);tick();
 pass(abs(g.yaw)>.1f,"mouse look");
 tap(SDL_SCANCODE_V);tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_SPACE);tick(15);
 pass(!g.grounded&&g.player.z>.62f,"jump");tick(60);pass(g.grounded&&g.player.z<.22f,"land");
 tap(SDL_SCANCODE_SPACE);tick(5);tap(SDL_SCANCODE_SPACE);pass(g.flying,"double tap flight");tap(SDL_SCANCODE_F);tick(92);
 tap(SDL_SCANCODE_HOME);int r=g.nearestCar();tap(SDL_SCANCODE_E);pass(r>=0&&g.on==r,"enter nearby vehicle");tap(SDL_SCANCODE_E);pass(g.on<0,"exit vehicle");
 for(int j=0;j<2;j++){
  tap(SDL_SCANCODE_HOME);tap(j==0?SDL_SCANCODE_1:SDL_SCANCODE_2);
  pass(g.on==j,"summon vehicle "+to_string(j+1));
  V p=g.player;key(SDL_SCANCODE_W,true);tick(104);key(SDL_SCANCODE_D,true);tick(23);
  pass(g.pace>9&&len(g.player-p)>11&&g.facing>.12f,"accelerate and steer");
  key(SDL_SCANCODE_D,false);key(SDL_SCANCODE_W,false);key(SDL_SCANCODE_SPACE,true);tick(68);key(SDL_SCANCODE_SPACE,false);tick();
  pass(g.pace<.2f,"brake");tap(SDL_SCANCODE_C);
  key(SDL_SCANCODE_S,true);tick(30);key(SDL_SCANCODE_S,false);tick();
  pass(g.rides[j].vel<-.5f&&g.pref.first,"reverse / dashboard");tap(SDL_SCANCODE_C);tap(SDL_SCANCODE_E);
  pass(g.on==-1,"safe dismount");
 }
 tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_F);key(SDL_SCANCODE_SPACE,true);key(SDL_SCANCODE_LSHIFT,true);tick(200);
 pass(g.player.z>53&&g.flying,"jetpack climb");
 key(SDL_SCANCODE_SPACE,false);key(SDL_SCANCODE_W,true);tick(121);
 pass(g.pace>35&&g.charge<95&&g.flying,"jetpack boost");
 key(SDL_SCANCODE_LSHIFT,false);key(SDL_SCANCODE_W,false);tick(110);
 pass(g.pace<.2f&&g.flying,"hands-off hover");tap(SDL_SCANCODE_V);tap(SDL_SCANCODE_V);
 key(SDL_SCANCODE_LCTRL,true);tick(445);key(SDL_SCANCODE_LCTRL,false);tick();
 pass(g.grounded&&!g.flying,"jetpack landing");
 g.place({0,429,.12f},0);g.player.z=g.camZ=72;g.jet(true,false);key(SDL_SCANCODE_LCTRL,true);tick(260);key(SDL_SCANCODE_LCTRL,false);tick();
 float roof=g.bounds().floor({0,429}).z;
 pass(roof>20&&abs(g.player.z-roof)<.27f&&g.grounded&&!g.flying,"land on the library roof");
 tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_M);pass(g.state==MAP,"campus map");
 click(a.desk.W*.5f-77,a.desk.H*.5f-46);
 pass(g.selected==2,"click landmark");
 tap(SDL_SCANCODE_RETURN);
 pass(!g.zone&&g.nav==2&&len(g.player-g.poi[2].arrive)<.1f,"fast travel");
 key(SDL_SCANCODE_W,true);tick(800);key(SDL_SCANCODE_W,false);tick(4);
 pass(g.got(2)&&g.portal()==1&&g.player.z>4.4f,"climb library stairs and pick up first bird");
 tap(SDL_SCANCODE_E);pass(g.zone==1,"enter atrium");
 g.yaw=face(P2(6,-5.4f)-g.player.xy());key(SDL_SCANCODE_W,true);tick(285);key(SDL_SCANCODE_W,false);tick(5);
 tap(SDL_SCANCODE_E);pass(g.zone==2,"enter reading room");
 key(SDL_SCANCODE_W,true);tick(339);key(SDL_SCANCODE_W,false);tick(5);pass(g.got(11),"find indoor collectible");
 key(SDL_SCANCODE_S,true);tick(343);key(SDL_SCANCODE_S,false);tick(6);tap(SDL_SCANCODE_E);pass(g.zone==1,"return to atrium");
 g.yaw=face(P2(0,-11)-g.player.xy());key(SDL_SCANCODE_W,true);tick(290);key(SDL_SCANCODE_W,false);tick(5);
 tap(SDL_SCANCODE_E);pass(g.zone==0,"return to campus");
 for(int i=0;i<12;i++){
  g.toPOI(i);auto dip=g.poi[i].p-g.player;g.yaw=face(dip.xy());key(SDL_SCANCODE_W,true);tick(int((len(dip)/(g.zone?INSIDE_SPEED:WALK_SPEED)+.39f)*60));key(SDL_SCANCODE_W,false);tick();
  pass(g.got(i),"walk to bird "+to_string(i+1));
 }
 pass(g.nStamp()==12,"collection complete");
 tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_T);tap(SDL_SCANCODE_DOWN);tap(SDL_SCANCODE_RETURN);
 pass(g.race==1&&g.on==0,"start timed course");tick(188);key(SDL_SCANCODE_W,true);tick(179);key(SDL_SCANCODE_W,false);tick();
 pass(g.gate>=1,"drive through checkpoint");tap(SDL_SCANCODE_R);pass(g.clock>4.6f&&len(g.player-g.safe)<1.f,"race recovery");tap(SDL_SCANCODE_T);
 pass(g.race<0&&g.state==PLAY,"exit course");tap(SDL_SCANCODE_HOME);
 for(int i=0;i<4;i++){tap(SDL_SCANCODE_L);tick(3);}
 pass(g.pref.phase==0,"four lighting presets");
 tap(SDL_SCANCODE_M);click(315,286,3);
 pass(g.hasCustom&&g.state==PLAY,"map custom waypoint");tap(SDL_SCANCODE_HOME);
 tap(SDL_SCANCODE_ESCAPE);pass(g.state==PAUSE,"pause");
 tap(SDL_SCANCODE_UP);pass(g.selected==6,"menu wrap");
 tap(SDL_SCANCODE_UP);tap(SDL_SCANCODE_UP);tap(SDL_SCANCODE_RETURN);pass(g.state==SETTINGS,"settings");
 tap(SDL_SCANCODE_RIGHT);pass(g.pref.quality==2,"detail preset");
 tap(SDL_SCANCODE_ESCAPE);tap(SDL_SCANCODE_ESCAPE);pass(g.state==PLAY,"unpause");
 tap(SDL_SCANCODE_HOME);float before=g.player.y;tap(SDL_SCANCODE_W);tick(18);
 pass(g.player.y-before>.1f,"W down and up between display frames");
 tap(SDL_SCANCODE_HOME);before=g.player.y;tap(SDL_SCANCODE_UP);tick(18);
 pass(g.player.y-before>.1f,"quick arrow tap");
 tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_KP_1);pass(g.on==0,"numpad vehicle 1");
 tap(SDL_SCANCODE_HOME);tap(SDL_SCANCODE_KP_2);pass(g.on==1,"numpad vehicle 2");tap(SDL_SCANCODE_HOME);
 {
  // No SDL keyboard events. Use the same per-frame reconciliation as the desktop loop.
  GameButtons sim;Input state;
  sim.supplementalKey(state,WM_KEYDOWN,'W',1);sim.supplementalKey(state,WM_KEYUP,'W',LPARAM(0xc0000001));
  pass(state.tap(SDL_SCANCODE_W)&&!state.held(SDL_SCANCODE_W),"tap without an accompanying scan code");
  state.reset();sim.supplementalKey(state,WM_KEYDOWN,'F',0x00210001);
  pass(!state.tap(SDL_SCANCODE_F),"normal Windows key is handled only by SDL");
  sim.supplementalKey(state,WM_KEYDOWN,VK_PROCESSKEY,0x00210001);
  pass(state.tap(SDL_SCANCODE_F),"translated IME action with a physical scan code");
  state.reset();sim.supplementalKey(state,WM_KEYDOWN,VK_PROCESSKEY,0x40210001);
  pass(state.held(SDL_SCANCODE_F)&&!state.tap(SDL_SCANCODE_F),"translated auto-repeat does not toggle the jetpack");
  sim.supplementalKey(state,WM_KEYUP,VK_PROCESSKEY,LPARAM(0xc0210001));
  pass(!state.held(SDL_SCANCODE_F),"release after translation");
  auto sample=[&](SDL_Scancode code){
   state.reset();sim.sync(state,[&](GameButtons::Binding b){return b.key==code;});
   a.desk.handle(g,state);g.advance(state,1.f/60);
  };
  before=g.player.y;
  for(int i=0;i<86;i++)sample(SDL_SCANCODE_W);
  pass(state.held(SDL_SCANCODE_W)&&!state.tap(SDL_SCANCODE_W)&&g.player.y-before>2.f,"walk on button state alone");
  for(int i=0;i<50;i++)sample(SDL_SCANCODE_UNKNOWN);
  before=g.player.y;
  for(int i=0;i<20;i++)sample(SDL_SCANCODE_UNKNOWN);
  pass(!state.held(SDL_SCANCODE_W)&&abs(g.player.y-before)<.02f,"release without an SDL keyup");
  for(int i=0;i<16;i++)sample(SDL_SCANCODE_F);
  pass(g.flying,"held jetpack key toggles only once");
  sim.clear(state);sample(SDL_SCANCODE_F);
  pass(g.flying&&!state.tap(SDL_SCANCODE_F),"a held key does not retrigger on focus return");
  sample(SDL_SCANCODE_UNKNOWN);sample(SDL_SCANCODE_F);
  pass(!g.flying,"fresh control press after focus return");
  sim.source(state,SDL_SCANCODE_W,GameButtons::Keyboard,true);
  sim.source(state,SDL_SCANCODE_W,GameButtons::Pad,true);
  sim.clearPad(state);pass(state.held(SDL_SCANCODE_W),"disconnecting a pad preserves keyboard movement");
  sim.clear(state);pass(!state.held(SDL_SCANCODE_W)&&!state.tap(SDL_SCANCODE_F),"clear input when switching away");
 }
 tap(SDL_SCANCODE_HOME);
 #include "verify_expansion.inl"
 #include "verify_workshop.inl"
 a.paint(.01667f);glFinish();glCheck("verify");
 say("VERIFIED  native controls, gameplay, rendering and sound");
}
