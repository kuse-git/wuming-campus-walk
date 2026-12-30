#pragma once
#include "desk.hpp"
#include "audio.hpp"
#include "controls.hpp"

struct Campus {
 SDL_Window*win=nullptr;
 SDL_GLContext context=nullptr;
 SDL_GameController*controller=nullptr;
 SDL_Scancode gamepadKey[SDL_CONTROLLER_BUTTON_MAX]={};
 SDL_Cursor*normal=nullptr,*hand=nullptr;
 Stage stage;Renderer gfx;Game game;ui::Desk desk;Speaker audio;Input in;GameButtons buttons;
 fs::path savePath,pictureFolder;
 bool test=false,locked=false,lost=false,hidden=false,vsync=false,under=false,ignored=false,record=false;
 int w=1280,h=720,lw=1280,lh=720;
 float fps=60,frameTime=1/60.f;
 string lastPhoto;
 ~Campus(){stop();}
 void stop(){
  buttons.close();audio.close();if(controller)SDL_GameControllerClose(controller);controller=nullptr;
  if(hand)SDL_FreeCursor(hand);hand=nullptr;
  if(context)SDL_GL_DeleteContext(context);context=nullptr;
  if(win)SDL_DestroyWindow(win);win=nullptr;
  SDL_Quit();
 }
 void note(float t,string str){
  glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,w,h);glClearColor(.03f,.137f,.16f,1);glClear(GL_COLOR_BUFFER_BIT);
  desk.loading(t,str);SDL_GL_SwapWindow(win);SDL_PumpEvents();
 }
 void measure(){
  SDL_GetWindowSize(win,&lw,&lh);SDL_GL_GetDrawableSize(win,&w,&h);
  lw=max(1,lw);lh=max(1,lh);w=max(8,w);h=max(8,h);
  desk.size(w,h);game.uiW=desk.W;game.uiH=desk.H;
 }
 void gamePaths(){
  if(test){
   savePath=fs::path("verify-save.tmp");pictureFolder=fs::path(".");
   logf3.open("test.log");return;
  }
  char*dir=SDL_GetPrefPath("NNNU","WumingWalk");fs::path p=dir?fs::u8path(dir):fs::current_path();
  SDL_free(dir);
  logf3.open(p/"session.log");savePath=p/"progress.txt";
  game.pref.load(savePath);
  wchar_t pics[MAX_PATH]={};
  if(SUCCEEDED(SHGetFolderPathW(nullptr,CSIDL_MYPICTURES,nullptr,SHGFP_TYPE_CURRENT,pics)))pictureFolder=fs::path(pics)/L"南师漫游";
  else pictureFolder=p/L"照片";
 }
 void openController(int device){
  if(!test&&!controller&&SDL_IsGameController(device))controller=SDL_GameControllerOpen(device);
 }
 void boot(bool automated,bool demo=false){
  test=automated;record=demo;
  SDL_SetMainReady();
  SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS,"permonitorv2");
  SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS,"0");
  SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_MODE_WARP,"0");
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"0");
  SDL_SetHint(SDL_HINT_RENDER_VSYNC,"1");
  char*base=SDL_GetBasePath();if(base){fs::current_path(fs::u8path(base));SDL_free(base);}
  gamePaths();
  check(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)==0,SDL_GetError());
  double start=nowS();
  if(!test)SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
  int width=demo?1920:1280,height=demo?1080:720;
  if(!test){
   SDL_Rect area={0,0,1600,960};SDL_GetDisplayUsableBounds(0,&area);
   float s=min({area.w*.91f/1280,area.h*.893f/720,1.5f});
   int t=max(40,int(s*80));width=t*16;height=t*9;
  }
  win=SDL_CreateWindow("南师漫游   ·   南宁师范大学  武鸣校区   v1.2.0",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,width,height,
   SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI|(test?SDL_WINDOW_HIDDEN:SDL_WINDOW_SHOWN));
  check(win!=nullptr,string("OpenGL 4.3 window. ")+SDL_GetError());
  SDL_SetWindowMinimumSize(win,800,450);
  buttons.attach(win);
  int a,b,n;auto icon=stbi_load("data/icon.png",&a,&b,&n,4);
  if(icon){auto surf=SDL_CreateRGBSurfaceWithFormatFrom(icon,a,b,32,a*4,SDL_PIXELFORMAT_RGBA32);
   if(surf){SDL_SetWindowIcon(win,surf);SDL_FreeSurface(surf);}stbi_image_free(icon);}
  context=SDL_GL_CreateContext(win);check(context!=nullptr,string("OpenGL 4.3. ")+SDL_GetError());
  vsync=SDL_GL_SetSwapInterval(test?0:1)==0&&!test;
  say((const char*)glGetString(GL_RENDERER));say((const char*)glGetString(GL_VERSION));
  initGL();measure();glPixelStorei(GL_PACK_ALIGNMENT,1);glPixelStorei(GL_UNPACK_ALIGNMENT,1);
  desk.init();note(.088f,"正在翻开校园手记");
  stage.load();game.init(stage);game.trans=1;
  note(.54f,"正在铺设校道和树影");
  gfx.init(stage);note(.83f,"正在准备背包和车辆");
  audio.init(!test);
  if(!test){
   for(int i=0;i<SDL_NumJoysticks();i++)openController(i);
   normal=SDL_GetDefaultCursor();hand=SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
  }
  note(1.f,"准备出发");frameTime=1/60.f;
  buttons.gameMode();
  say(fmt("Ready 1.2.0 %.3f s %d x %d audio %d keyboard %s",nowS()-start,w,h,int(audio.dev),buttons.gameOnly()?"game":"fallback"));
 }
 void toggleFull(){
  game.requestFull=false;if(test)return;
  bool on=!game.full;
  if(SDL_SetWindowFullscreen(win,on?SDL_WINDOW_FULLSCREEN_DESKTOP:0)==0){
   game.full=on;measure();ignored=true;buttons.gameMode();
  }else say(SDL_GetError());
 }
 void lock(){
  if(test)return;
  bool want=game.state==PLAY&&!lost&&!hidden;
  if(want!=locked){
   if(SDL_SetRelativeMouseMode(want?SDL_TRUE:SDL_FALSE)!=0)say(SDL_GetError());
   SDL_SetWindowGrab(win,want?SDL_TRUE:SDL_FALSE);
   SDL_ShowCursor(want?SDL_DISABLE:SDL_ENABLE);locked=want;ignored=true;in.dx=in.dy=0;
   SDL_GetRelativeMouseState(nullptr,nullptr);
   if(!want&&!lost&&!hidden)SDL_WarpMouseInWindow(win,lw/2,lh/2);
  }
  if(!want&&hand&&normal&&desk.hover!=under){
   under=desk.hover;SDL_SetCursor(under?hand:normal);
  }
 }
 void padButton(int btn,bool press){
  if(btn>=SDL_CONTROLLER_BUTTON_MAX||btn<0)return;
  bool p=game.state==PLAY,alt=p&&in.held(SDL_SCANCODE_LSHIFT);
  SDL_Scancode k=SDL_SCANCODE_UNKNOWN;
  if(press){
   switch(btn){
    case SDL_CONTROLLER_BUTTON_A:k=p?SDL_SCANCODE_SPACE:SDL_SCANCODE_RETURN;break;
    case SDL_CONTROLLER_BUTTON_B:k=p?SDL_SCANCODE_LCTRL:SDL_SCANCODE_ESCAPE;break;
    case SDL_CONTROLLER_BUTTON_X:k=p?SDL_SCANCODE_E:SDL_SCANCODE_G;break;
    case SDL_CONTROLLER_BUTTON_Y:k=SDL_SCANCODE_F;break;
    case SDL_CONTROLLER_BUTTON_START:k=SDL_SCANCODE_ESCAPE;break;
    case SDL_CONTROLLER_BUTTON_BACK:k=alt?SDL_SCANCODE_N:SDL_SCANCODE_M;break;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:k=SDL_SCANCODE_LSHIFT;break;
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:k=SDL_SCANCODE_V;break;
    case SDL_CONTROLLER_BUTTON_LEFTSTICK:k=p&&(game.on==1||game.digging()||game.equipped())?SDL_SCANCODE_Q:SDL_SCANCODE_TAB;break;
    case SDL_CONTROLLER_BUTTON_RIGHTSTICK:k=p&&(game.digging()||game.equipped())?SDL_SCANCODE_RETURN:SDL_SCANCODE_R;break;
    case SDL_CONTROLLER_BUTTON_DPAD_UP:k=alt?SDL_SCANCODE_Z:p?SDL_SCANCODE_T:SDL_SCANCODE_UP;break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN:k=alt&&game.work.enabled?SDL_SCANCODE_BACKSPACE:p?SDL_SCANCODE_L:SDL_SCANCODE_DOWN;break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT:k=alt?SDL_SCANCODE_3:p?SDL_SCANCODE_1:SDL_SCANCODE_LEFT;break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:k=alt?SDL_SCANCODE_4:p?SDL_SCANCODE_2:SDL_SCANCODE_RIGHT;break;
   }
   gamepadKey[btn]=k;
  }else k=gamepadKey[btn];
  buttons.source(in,k,GameButtons::Pad,press);
 }
 void controllerState(){
  if(!controller||lost||hidden)return;
  auto val=[&](SDL_GameControllerAxis s){float a=SDL_GameControllerGetAxis(controller,s)/32767.f;return copysignf(sat((abs(a)-.185f)/.815f),a);};
  in.pad={val(SDL_CONTROLLER_AXIS_LEFTX),-val(SDL_CONTROLLER_AXIS_LEFTY)};
  in.aim={val(SDL_CONTROLLER_AXIS_RIGHTX),val(SDL_CONTROLLER_AXIS_RIGHTY)};
  in.accel=val(SDL_CONTROLLER_AXIS_TRIGGERRIGHT);in.slow=val(SDL_CONTROLLER_AXIS_TRIGGERLEFT);
 }
 void pause(){
  buttons.clear(in);
  if(game.state==PLAY)game.set(PAUSE);
  if(game.state==OPENING){game.skip();game.set(PAUSE);}
 }
 void event(SDL_Event&e){
  switch(e.type){
   case SDL_QUIT:game.quit=true;break;
   case SDL_WINDOWEVENT:
    switch(e.window.event){
     case SDL_WINDOWEVENT_CLOSE:game.quit=true;break;
     case SDL_WINDOWEVENT_SIZE_CHANGED:measure();break;
     case SDL_WINDOWEVENT_MINIMIZED:if(!test){hidden=true;pause();}break;
     case SDL_WINDOWEVENT_FOCUS_LOST:if(!test){lost=true;pause();}break;
     case SDL_WINDOWEVENT_FOCUS_GAINED:
      if(lost)buttons.resumed=true;
      lost=false;ignored=true;buttons.gameMode();break;
     case SDL_WINDOWEVENT_RESTORED:hidden=false;measure();buttons.gameMode();break;
    }break;
   case SDL_SYSWMEVENT:buttons.nativeEvent(in,e.syswm.msg);break;
   case SDL_KEYMAPCHANGED:
   case SDL_TEXTEDITING:
   case SDL_TEXTINPUT:
    buttons.gameMode();break;
   case SDL_KEYDOWN:
   case SDL_KEYUP:
    if(e.key.windowID!=0&&e.key.windowID!=SDL_GetWindowID(win))break;
    if(e.key.keysym.scancode==SDL_SCANCODE_RETURN&&(e.key.keysym.mod&KMOD_ALT)){
     if(e.type==SDL_KEYDOWN&&!e.key.repeat)game.requestFull=true;
     if(e.type==SDL_KEYUP)buttons.onKeyboard(in,e.key);
    }else buttons.onKeyboard(in,e.key);
    break;
   case SDL_MOUSEBUTTONDOWN:case SDL_MOUSEBUTTONUP:
    in.mx=e.button.x*desk.W/lw;in.my=e.button.y*desk.H/lh;
    if(e.type==SDL_MOUSEBUTTONDOWN)in.click=int(e.button.button);
    if(e.button.button==SDL_BUTTON_LEFT)in.mouseDown=e.type==SDL_MOUSEBUTTONDOWN;
    break;
   case SDL_MOUSEWHEEL:in.wheel+=e.wheel.y*(e.wheel.direction==SDL_MOUSEWHEEL_FLIPPED?-1:1);break;
   case SDL_MOUSEMOTION:
    in.mx=e.motion.x*desk.W/lw;in.my=e.motion.y*desk.H/lh;
    if(locked||test){
     if(!ignored||abs(e.motion.xrel)+abs(e.motion.yrel)<200){in.dx+=e.motion.xrel;in.dy+=e.motion.yrel;}
     ignored=false;
    }
    break;
   case SDL_CONTROLLERDEVICEADDED:openController(e.cdevice.which);break;
   case SDL_CONTROLLERDEVICEREMOVED:
    if(controller&&SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller))==e.cdevice.which){
     SDL_GameControllerClose(controller);controller=nullptr;buttons.clearPad(in);
    }break;
   case SDL_CONTROLLERBUTTONDOWN:case SDL_CONTROLLERBUTTONUP:
    padButton(e.cbutton.button,e.type==SDL_CONTROLLERBUTTONDOWN);break;
  }
 }



 static void writePNG(void*ctx,void*data,int size){static_cast<ofstream*>(ctx)->write((const char*)data,size);}
 void photo(){
  game.shoot=false;bool ok=false;
  try{
   auto buf=pixels(w,h);SYSTEMTIME s;GetLocalTime(&s);string name=fmt("NNNU_%04d%02d%02d_%02d%02d%02d_%03d.png",s.wYear,s.wMonth,s.wDay,s.wHour,s.wMinute,s.wSecond,s.wMilliseconds);
   error_code ec;fs::create_directories(pictureFolder,ec);
   auto f=pictureFolder/fs::u8path(name);
   ofstream output(f,ios::binary);
   if(output){ok=stbi_write_png_to_func(writePNG,&output,w,h,3,buf.data(),w*3);output.close();ok=ok&&output.good();}
   if(ok){lastPhoto=f.u8string();say("Capture saved "+name);}
  }catch(exception&e){say(e.what());}
  if(ok){game.notify("已保存到图片文件夹  ·  南师漫游");game.sound(SNAP);}
  else game.notify("照片写入失败，请检查图片目录权限");
 }
 void save(){
  if(!game.dirty||test)return;
  auto tmp=savePath;tmp+=L".tmp";
  bool ok=game.pref.save(tmp)&&MoveFileExW(tmp.c_str(),savePath.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
  if(!ok){say("Unable to save progress");game.notify("存档未写入，请检查本地用户目录权限");}
  game.dirty=false;
 }
 void events(){
  SDL_Event e;while(SDL_PollEvent(&e))event(e);
  if(!test){
   if((lost||hidden)&&buttons.focused()){
    lost=false;hidden=false;measure();ignored=true;buttons.resumed=true;buttons.gameMode();
   }
   if(!lost&&!hidden)buttons.refresh(in);
  }
  controllerState();
 }
 void logic(float dt){
  desk.handle(game,in);
  if(game.requestFull)toggleFull();
  game.advance(in,dt);
 }
 void paint(float dt){
  auto cam=game.camera(dt);
  float t=game.enter/2.76f;
  if(game.state==OPENING&&t>.457f&&t<.69f){
   auto outdoor=cam;outdoor.book=false;outdoor.grow=3;outdoor.time=game.time;outdoor.focus=game.player+UP;
   outdoor.exposure=1;game.drawWorld(gfx,outdoor,w,h);desk.holdReal(w,h);
   auto book=cam;book.book=true;book.grow=1.58f;book.turn=1;book.keepShadow=true;
   book.time=4.68f+1.17f*sstep(0,.73f,t);book.exposure=.878f;
   game.drawWorld(gfx,book,w,h);desk.blendFromBook(sstep(.457f,.69f,t));
  }else game.drawWorld(gfx,cam,w,h);
  if(game.shoot)photo();
  desk.running(game,gfx.fs.cam,in,fps);
  glCheck("interface");
 }
 void frame(float dt,bool swap=true){
  logic(dt);paint(dt);audio.update(game,lost||hidden);save();
  in.reset();lock();
  if(swap)SDL_GL_SwapWindow(win);
 }
 void run(){
  double start=nowS(),prev=start;int count=0;
  while(!game.quit){
   double now=nowS();const float dt=clamp(float(now-prev),.0002f,.1f);prev=now;
   events();if(game.quit)break;
   if(lost||hidden){
    lock();audio.update(game,true);buttons.clear(in);SDL_Delay(47);continue;
   }
   frameTime=mix(frameTime,dt,damp(2.8f,dt));fps=1.f/max(.001f,frameTime);
   frame(dt);count++;
   if(count==20)say(fmt("First frames ready %.2f s",nowS()-start));
   float cap=(game.state==PLAY||game.state==OPENING)?120.f:game.state==TITLE?58.f:31.f;
   double left=(1./cap)-(nowS()-now);
   if(left>.00105f)SDL_Delay(Uint32(1000*left-.62));
  }
  save();
  if(locked){SDL_SetRelativeMouseMode(SDL_FALSE);SDL_ShowCursor(SDL_ENABLE);SDL_SetWindowGrab(win,SDL_FALSE);}
 }
};

