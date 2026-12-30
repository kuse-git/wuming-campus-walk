#pragma once
#include "../code/play.hpp"
Input driver(Game&g,float dt){
 Input in;
 if(g.race<0)return in;
 auto&r=g.runs[g.race];V p=r.gates[g.gate],target=p-(g.player+UP);
 bool last=g.gate==int(r.gates.size())-1;float d=len(target.xy());float angle=face(target.xy());
 float delta=remainderf(angle-g.yaw,TAU);
 if(g.race==1){
  auto&v=g.rides[g.on];float err=remainderf(angle-v.yaw,TAU);
  float bend=last?0:remainderf(face((r.gates[g.gate+1]-p).xy())-angle,TAU);
  float targetSpd=18.9f-10.f*sstep(.26f,1.38f,max(abs(err),abs(bend)*(1-sstep(14.f,24.f,d))));
  in.pad.x=clamp(err*2.65f,-1.f,1.f);
  if(v.vel>targetSpd+1)in.down[SDL_SCANCODE_SPACE]=true;
  else in.pad.y=1;
 }else{
  in.dx=clamp(delta,-3.21f*dt,3.21f*dt)/g.pref.sens;in.pad.y=1;
  if(g.race==2){
   float sh=target.z-g.velocity.z*.185f;
   if(abs(sh)>1.44f) in.down[sh>0?SDL_SCANCODE_SPACE:SDL_SCANCODE_LCTRL]=true;
   in.down[SDL_SCANCODE_LSHIFT]=d>38&&abs(delta)<.42f;
   float des=-.09f+.042f*clamp(.4f*target.z,-3.f,3.f);
   in.dy=(g.pitch-des)*damp(4.f,dt)/g.pref.sens;
  }else in.down[SDL_SCANCODE_LSHIFT]=true;
 }
 return in;
}
static bool runCourse(Game&g,int id){
 g.beginRace(id);auto&r=g.runs[id];float dt=1.f/60;
 float since=0;int j=0;auto &c=g.bounds();
 for(int i=0;i<60*112;i++){
  auto in=driver(g,dt);
  g.advance(in,dt);
  since+=dt;
  if(j!=g.gate){
   say(fmt("%d - gate %d at %.2f %.2f %.2f time %.1f",id,j,g.player.x,g.player.y,g.player.z,g.clock));
   since=0;j=g.gate;
  }
  if(g.race<0){say(fmt("PASS %d %.3f",id,g.raceFinal));return true;}
  if(since>14.f){
   V p=r.gates[j];auto a=c.floor(g.player.xy(),g.player.z+.93f);
   say(fmt("STUCK %d gate %d p %.2f %.2f %.2f v %.2f %.2f yaw %.2f wants %.2f %.2f %.2f ground %.2f mat %d ceiling %.2f",id,j,g.player.x,g.player.y,g.player.z,g.velocity.x,g.velocity.y,g.facing,p.x,p.y,p.z,a.z,a.mat,c.ceiling(g.player.xy(),g.player.z+.23f)));
   return false;
  }
 }
 return false;
}
static void pilot(Game&g,Renderer&rr){
 for(int j=0;j<3;j++){
  Game x=g;
  for(auto&p:x.runs[j].gates){
   auto&c=x.bounds();
   auto a=c.floor(p.xy(),p.z+1.f);
   auto up=c.floor(p.xy());
   auto slide=c.slide(p.xy(),a.z,2.2f,.855f);
   say(fmt("test %d x %.2f %.2f ground %.3f (%d) top %.2f bypass %.2f",j,p.x,p.y,a.z,a.mat,up.z,len(slide-p.xy())));
  }
  if(!runCourse(x,j)){x.drawWorld(rr,x.camera(.02f),1280,720);capture(fmt("../tests/fail%d.jpg",j),1280,720);}
 }
}
