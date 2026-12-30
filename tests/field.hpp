#pragma once
#include "../code/play.hpp"
static void fieldStudy(Game&g,Renderer&rr){
 auto snap=[&](string name){
  auto s=g.camera(.06f);g.drawWorld(rr,s,1280,720);glFinish();capture("../tests/"+name+".jpg",1280,720);
  say(fmt("%s z %.3f at %.1f %.1f %.2f portal=%d, seat=%d, follow=%.2f",name.c_str(),g.player.z,g.player.x,g.player.y,g.player.z,g.portal(),g.on,g.follow));
 };
 auto walk=[&](float t,int id=SDL_SCANCODE_W,int k=0){Input in;in.down[id]=in.down[k]=true;for(int j=0;j<int(t*60);j++)g.advance(in,1.f/60);};
 snap("open");g.start();g.skip();g.time=1.21f;
 snap("home");g.playKey(SDL_SCANCODE_V);snap("eye");g.playKey(SDL_SCANCODE_V);
 for(int i=0;i<2;i++){
  auto tag=string(i?"bike":"cart");
  g.home(false);g.call(i);walk(.43f);snap(tag);g.playKey(SDL_SCANCODE_V);snap(tag+"Eye");
  walk(3.f);snap(tag+"View");g.playKey(SDL_SCANCODE_V);g.exitRide();snap(tag+"Off");
 }
 g.home(false);g.jet(true);walk(2.1f,SDL_SCANCODE_SPACE,SDL_SCANCODE_W);g.pitch=-.3f;walk(2.f,SDL_SCANCODE_W,SDL_SCANCODE_LSHIFT);snap("fly");g.pref.first=true;snap("fpFly");g.pref.first=false;
 for(int j=0;j<int(g.poi.size());++j){
  auto&q=g.poi[j];g.toPOI(j);walk(.41f,0);snap("p"+to_string(j));say(fmt("poi %.1f %.1f %.2f => %.1f %.1f %.2f",q.arrive.x,q.arrive.y,q.arrive.z,q.p.x,q.p.y,q.p.z));
  g.yaw=face((q.p-g.player).xy());walk(len(q.p-g.player)/3.f+.4f);say(fmt("stamp target %d reach %d %.2f %.2f %.2f dist %.2f",j,g.got(j),g.player.x,g.player.y,g.player.z,len(q.p-g.player)));
 }
 g.toPOI(2);walk(7.7f);snap("entry");g.interact();walk(.25f,0);snap("in");g.yaw=face(P2(6,-5.4f)-g.player.xy());walk(3.28f);snap("hall");g.interact();walk(.29f,0);snap("read");
 for(int i=0;i<3;i++){
  g.beginRace(i);walk(3.3f);snap("trail"+to_string(i));
 }
}
