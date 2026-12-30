#pragma once
#include "play.hpp"
#include <SDL_syswm.h>
#include <imm.h>

// No text fields in this game. Keep IME handling local to this single SDL window.
// No global hotkeys or hooks. Only bound game buttons are sampled, in the foreground.
struct GameButtons {
 struct Binding { SDL_Scancode key; int vk; };
 static constexpr Binding keys[]={
  {SDL_SCANCODE_W,'W'},{SDL_SCANCODE_A,'A'},{SDL_SCANCODE_S,'S'},{SDL_SCANCODE_D,'D'},
  {SDL_SCANCODE_UP,VK_UP},{SDL_SCANCODE_LEFT,VK_LEFT},{SDL_SCANCODE_DOWN,VK_DOWN},{SDL_SCANCODE_RIGHT,VK_RIGHT},
  {SDL_SCANCODE_LSHIFT,VK_LSHIFT},{SDL_SCANCODE_RSHIFT,VK_RSHIFT},
  {SDL_SCANCODE_LCTRL,VK_LCONTROL},{SDL_SCANCODE_RCTRL,VK_RCONTROL},{SDL_SCANCODE_SPACE,VK_SPACE},
  {SDL_SCANCODE_1,'1'},{SDL_SCANCODE_2,'2'},{SDL_SCANCODE_KP_1,VK_NUMPAD1},{SDL_SCANCODE_KP_2,VK_NUMPAD2},
  {SDL_SCANCODE_N,'N'},{SDL_SCANCODE_Y,'Y'},{SDL_SCANCODE_U,'U'},{SDL_SCANCODE_BACKSPACE,VK_BACK},
  {SDL_SCANCODE_Q,'Q'},{SDL_SCANCODE_Z,'Z'},
  {SDL_SCANCODE_3,'3'},{SDL_SCANCODE_KP_3,VK_NUMPAD3},
  {SDL_SCANCODE_4,'4'},{SDL_SCANCODE_KP_4,VK_NUMPAD4},
  {SDL_SCANCODE_5,'5'},{SDL_SCANCODE_KP_5,VK_NUMPAD5},
  {SDL_SCANCODE_6,'6'},{SDL_SCANCODE_KP_6,VK_NUMPAD6},
  {SDL_SCANCODE_7,'7'},{SDL_SCANCODE_KP_7,VK_NUMPAD7},
  {SDL_SCANCODE_8,'8'},{SDL_SCANCODE_KP_8,VK_NUMPAD8},
  {SDL_SCANCODE_9,'9'},{SDL_SCANCODE_KP_9,VK_NUMPAD9},
  {SDL_SCANCODE_0,'0'},{SDL_SCANCODE_KP_0,VK_NUMPAD0},
  {SDL_SCANCODE_E,'E'},{SDL_SCANCODE_F,'F'},{SDL_SCANCODE_V,'V'},{SDL_SCANCODE_C,'C'},{SDL_SCANCODE_J,'J'},
  {SDL_SCANCODE_B,'B'},{SDL_SCANCODE_X,'X'},{SDL_SCANCODE_T,'T'},{SDL_SCANCODE_M,'M'},{SDL_SCANCODE_H,'H'},
  {SDL_SCANCODE_G,'G'},{SDL_SCANCODE_L,'L'},{SDL_SCANCODE_R,'R'},{SDL_SCANCODE_P,'P'},{SDL_SCANCODE_K,'K'},
  {SDL_SCANCODE_F1,VK_F1},{SDL_SCANCODE_F3,VK_F3},{SDL_SCANCODE_F11,VK_F11},{SDL_SCANCODE_F12,VK_F12},
  {SDL_SCANCODE_TAB,VK_TAB},{SDL_SCANCODE_ESCAPE,VK_ESCAPE},{SDL_SCANCODE_HOME,VK_HOME},
  {SDL_SCANCODE_RETURN,VK_RETURN},{SDL_SCANCODE_KP_ENTER,0}
 };
 enum { Keyboard=1, Pad=2 };
 array<uint8_t,SDL_NUM_SCANCODES> mask{};
 HWND handle=nullptr;HIMC previous=nullptr;
 SDL_Window* window=nullptr;
 bool resumed=false;
 Uint32 nextInputCheck=0;
 void attach(SDL_Window* w){
  window=w;SDL_SysWMinfo info{};SDL_VERSION(&info.version);
  SDL_EventState(SDL_SYSWMEVENT,SDL_ENABLE);
  if(SDL_GetWindowWMInfo(w,&info)&&info.subsystem==SDL_SYSWM_WINDOWS)handle=info.info.win.window;
  gameMode();
 }
 void gameMode(){
  nextInputCheck=SDL_GetTicks()+250;
  if(SDL_IsTextInputActive())SDL_StopTextInput();
  if(handle){
   HIMC old=ImmAssociateContext(handle,nullptr);
   if(old&&!previous)previous=old;
  }
 }
 void close(){
  if(handle&&previous&&IsWindow(handle))ImmAssociateContext(handle,previous);
  handle=nullptr;previous=nullptr;window=nullptr;
 }
 bool focused()const{
  if(!window)return false;
  if(handle)return GetForegroundWindow()==handle&&GetFocus()==handle&&!IsIconic(handle);
  return SDL_GetKeyboardFocus()==window;
 }
 bool gameOnly()const{
  if(!handle||SDL_IsTextInputActive())return false;
  auto input=ImmGetContext(handle);
  if(input)ImmReleaseContext(handle,input);
  return input==nullptr;
 }
 static bool bound(SDL_Scancode c){
  for(auto item:keys)if(item.key==c)return true;
  return false;
 }
 void source(Input&in,SDL_Scancode c,int device,bool down,bool edge=true){
  if(c<=SDL_SCANCODE_UNKNOWN||c>=SDL_NUM_SCANCODES)return;
  auto&m=mask[c];uint8_t bits=uint8_t(device);
  if(down)m|=bits;else m&=~bits;
  if(edge)in.key(c,m!=0);else in.down[c]=m!=0;
 }
 // SDL 2 can ignore keys with no physical scan code (e.g. some virtual keyboards).
 // Recover ONLY those and IME-translated game controls, from our own window's messages.
 // Ordinary hardware keypresses continue through SDL and must not be counted twice.
 void supplementalKey(Input&in,UINT message,WPARAM vk,LPARAM bits){
  bool down=message==WM_KEYDOWN||message==WM_IME_KEYDOWN;
  if(!down&&message!=WM_KEYUP&&message!=WM_IME_KEYUP)return;
  unsigned scan=unsigned((bits>>16)&255);
  bool extended=(bits&0x01000000)!=0;
  if(vk==VK_PROCESSKEY){
   if(!scan)return;
   vk=MapVirtualKeyW(scan|(extended?0xe000:0),MAPVK_VSC_TO_VK_EX);
  }else if(scan&&(message==WM_KEYDOWN||message==WM_KEYUP))return;
  if(!vk||(down&&(bits&0x20000000)))return;
  if(vk==VK_SHIFT)vk=VK_LSHIFT;
  if(vk==VK_CONTROL)vk=extended?VK_RCONTROL:VK_LCONTROL;
  for(auto item:keys)if(item.vk==int(vk)){
   auto key=(vk==VK_RETURN&&extended)?SDL_SCANCODE_KP_ENTER:item.key;
   source(in,key,Keyboard,down,(bits&0x40000000)==0);
   break;
  }
 }
 void nativeEvent(Input&in,const SDL_SysWMmsg*event){
  if(!event||event->subsystem!=SDL_SYSWM_WINDOWS||!handle)return;
  const auto&m=event->msg.win;
  if(m.hwnd!=handle)return;
  if(m.msg==WM_INPUTLANGCHANGE){gameMode();return;}
  if(m.msg!=WM_KEYDOWN&&m.msg!=WM_KEYUP&&m.msg!=WM_IME_KEYDOWN&&m.msg!=WM_IME_KEYUP)return;
  if(focused())supplementalKey(in,m.msg,m.wParam,m.lParam);
 }
 void onKeyboard(Input&in,const SDL_KeyboardEvent& ev){
  auto code=ev.keysym.scancode;
  if(code==SDL_SCANCODE_UNKNOWN)code=SDL_GetScancodeFromKey(ev.keysym.sym);
  if(!bound(code))return;
  if(ev.type==SDL_KEYDOWN&&(ev.keysym.mod&KMOD_ALT))return;
  // Auto-repeat can restore a lost hold, but must never toggle a menu or vehicle.
  source(in,code,Keyboard,ev.type==SDL_KEYDOWN,!ev.repeat);
 }
 void clear(Input&in){mask.fill(0);in.release();resumed=true;}
 void clearPad(Input&in){
  for(auto item:keys)source(in,item.key,Pad,false,false);
  in.pad={};in.aim={};in.accel=in.slow=0;
 }
 // Reconcile against SDL's pumped state plus the foreground window's Windows state.
 // Preserve quick down/up edges already observed in this frame.
 template<class Sample> void sync(Input&in,Sample held){
  for(auto item:keys){
   bool next=held(item);
   if(bool(mask[item.key]&Keyboard)!=next)source(in,item.key,Keyboard,next,!resumed);
  }
  resumed=false;
 }
 // Some input methods reattach a context without a keymap event.
 void checkMode(Uint32 ticks){
  if(SDL_IsTextInputActive())gameMode();
  else if(handle&&SDL_TICKS_PASSED(ticks,nextInputCheck)){
   nextInputCheck=ticks+250;
   if(!gameOnly())gameMode();
  }
 }
 void refresh(Input&in){
  if(!focused())return;
  checkMode(SDL_GetTicks());
  int n=0;auto state=SDL_GetKeyboardState(&n);
  bool alt=(GetKeyState(VK_MENU)&0x8000)!=0;
  bool keypadEnter=state&&n>int(SDL_SCANCODE_KP_ENTER)&&state[SDL_SCANCODE_KP_ENTER];
  sync(in,[&](Binding item){
   if(alt)return false;
   bool sdl=state&&int(item.key)<n&&state[item.key];
   if(item.key==SDL_SCANCODE_RETURN&&keypadEnter)return sdl;
   // GetKeyState is local to this window's message queue. The live check covers
   // input-method consumed keydowns; read only the high bit of the bound controls.
   bool local=item.vk&&(GetKeyState(item.vk)&0x8000);
   bool live=handle&&item.vk&&(GetAsyncKeyState(item.vk)&0x8000);
   return sdl||local||live;
  });
 }
};

