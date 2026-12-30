#pragma once
#include "../code/desk.hpp"
static void frontTest(Game g,Renderer&rr){
 ui::Desk desk;desk.init();desk.size(1280,720);Input in;
 auto snap=[&](string name){
  auto s=g.camera(.048f);g.drawWorld(rr,s,1280,720);
  desk.running(g,rr.fs.cam,in,62.f);glFinish();capture("../tests/m_"+name+".jpg",1280,720);
  say(fmt("front %s GL %x",name.c_str(),int(glGetError())));
 };
 g.wall=.8f;snap("title");g.open(SETTINGS);snap("settings");g.set(TITLE);g.open(HELP);snap("help");g.set(TITLE);g.open(TRIALS);snap("race");
 g.start();g.skip();g.time=1.32f;snap("home");
 g.playKey(SDL_SCANCODE_M);snap("map");g.selected=2;snap("map2");g.set(PLAY);
 auto go=[&](float t,int sc=SDL_SCANCODE_W,int k=0){Input a;a.down[sc]=a.down[k]=true;for(int i=0;i<t*60;i++)g.advance(a,1/60.f);};
 g.playKey(SDL_SCANCODE_1);go(.51f);snap("cart");g.playKey(SDL_SCANCODE_V);go(.42f);snap("driver");g.playKey(SDL_SCANCODE_V);
 g.playKey(SDL_SCANCODE_E);g.home(false);g.call(1);go(1.28f);snap("bike");g.playKey(SDL_SCANCODE_V);snap("scooter");g.playKey(SDL_SCANCODE_V);
 g.home(false);g.jet(true);go(3,SDL_SCANCODE_SPACE);go(5,SDL_SCANCODE_W,SDL_SCANCODE_LSHIFT);g.pitch=-.319f;snap("flight");
 g.playKey(SDL_SCANCODE_ESCAPE);snap("pause");g.set(PLAY);g.home(false);g.toPOI(2);go(3.2f);snap("library");go(10.1f);check(g.portal()==1,"doorstep");snap("portal");
 g.interact();go(.4f,0);snap("inside");g.yaw=.738f;go(4.85f);g.interact();go(4.43f);check(g.zone==2,"reading room reached");snap("books");
 g.beginRace(0);go(.9f,0);snap("ready");go(2.77f);snap("run");g.beginRace(1);go(4.97f);snap("raceCar");g.beginRace(2);go(5.9f);snap("jetRace");g.result=2;g.raceFinal=32.5225f;g.pref.best[2]=g.raceFinal;g.highScore=true;g.set(FINISH);snap("finish");
}
