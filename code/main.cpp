#include "app.hpp"
#include "verify.hpp"
#if defined(STUDIO)
#include "../tests/suite.hpp"
#endif
int main(int argc,char **argv){
 string cmd=argc>1?argv[1]:"";
 bool automated=cmd=="--verify";
#if defined(STUDIO)
 automated|=cmd=="--suite"||cmd=="--demo"||cmd=="--front"||cmd=="--rehearse";
#endif
 auto app=make_unique<Campus>();
 try {
  app->boot(automated,cmd=="--demo");
  if(cmd=="--verify"){verify(*app);return 0;}
#if defined(STUDIO)
  if(automated){suite(*app,cmd);return 0;}
#endif
  app->run();return 0;
 }catch(exception&e){
  say(string("Fatal: ")+e.what());
  if(!automated){
   SDL_SetRelativeMouseMode(SDL_FALSE);SDL_ShowCursor(SDL_ENABLE);
   string m="无法载入校园。请将游戏完整解压，保留同目录中的 data 文件夹，并使用支持 OpenGL 4.3 的显卡驱动。\n\n"+string(e.what());
   SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"南师漫游",m.c_str(),app->win);
  }
  return 5;
 }
}
