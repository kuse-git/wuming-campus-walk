#pragma once
#include "places.hpp"
// Scene-family identifiers come from survey/rebuild.py. A single scene family
// can contain many halls. A piece uses the same owner in draw and collision
// lists. Ground cover, trees, roads, bridges and water never become targets.
struct Structure {
 Box3 box;
 int faces=0;
 float wear=0,fall=0,pulse=0;
 V contact;
 bool gone()const{return fall>=1.f;}
 bool moving()const{return fall>0&&!gone();}
 void repair(){wear=fall=pulse=0;contact={};}
};
struct SiteMap {
 static constexpr int count=PLACE_COUNT+1;
 array<Structure,count> block{};
 int revision=0,total=0;
 bool changed=false;
 // IDs are 1 based; zero denotes scenery. House blocks with a shared sign
 // include their return wing. A lengthwise score keeps adjacent rows distinct.
 static int select(int j,V p,float top){
  if(top<.32f||j<=0||(j>=48&&j<62))return 0;
  if(j>=62)return 3;
  if(j==1||j==2||j==3)return 1;
  if(j==6||j==7)return 3;
  if(j==8)return 4;
  if(j==11)return 5;
  if(j==9||j==10||j==12||j==13){
   int start=j==9?6:j==10?8:j==12?10:12;
   return 1+start+(p.y>places[start].center.y+52.f);
  }
  if(j==15)return 71;
  if(j==17)return 19;
  if(j==19)return 20;
  if(j>=23&&j<=25)return j+45;
  if(j==33)return 6;
  if(j==34||j==35)return j+25;
  if(j>=36&&j<=41)return j+26;
  if(j==27&&fabsf(p.x-612)<8&&fabsf(p.y-396)<2&&p.z>3)return 68;
  int id=-1;float best=1e9f;
  auto within=[&](int k,P2 center,float w,float d,float a=0){
   P2 off=p.xy()-center;float x=abs(dot(off,P2(cosf(a),sinf(a)))),y=abs(dot(off,P2(-sinf(a),cosf(a))));
   if(x>w||y>d)return;
   float v=sq(x/w)+sq(y/d);
   if(v<best){id=k;best=v;}
  };
  auto hit=[&](int k,float x,float y){within(k,places[k].center,x,y);};
  switch(j){
   case 14:hit(14,25,8);hit(15,40,9);hit(16,19,9);hit(17,19,9);break;
   case 18:within(19,{-259,206},7,6);within(5,{-124,71.2f},8,4);break;
   case 43:
    hit(23,36,27);
    for(int k=24;k<=37;k++)hit(k,33,18);
    break;
   case 44:
    hit(76,31,34);
    for(int k=81;k<=93;k++)hit(k,32,20);
    for(int k=94;k<=96;k++)within(k,places[k].center,31,17,.734f);
    within(97,{772.07f,81.64f},25,43,.734f);
    within(98,{826.65f,153.21f},26,40,.734f);
    within(98,{838,133},24.5f,12.2f,.735f);
    hit(107,23,19);
    break;
   case 45:
    hit(99,56,63);hit(101,35,28);
    within(102,{1038,381.5f},43,27);within(103,{978,317},43,27);
    hit(104,66,25);break;
   case 46:
    hit(40,25,22);
    for(int k=41;k<=46;k++)within(k,places[k].center+P2(0,16),27,27);
    within(41,{-481,174},27,11);within(45,{-481,8},27,11);break;
   case 47:
    // The covered walkway joins the three courtyards and the east wing.
    if((abs(p.x+614)<4.6f&&p.y>=10&&p.y<=152)||
       (p.x>=-618&&p.x<=-566&&abs(p.y-146)<4.5f))return 52;
    for(int k=47;k<=54;k++)hit(k,k==47?34:31,27);
    for(int k=55;k<=57;k++)hit(k,21,19);
    break;
  }
  return id+1;
 }
 void add(int id,const V&a,const V&b,const V&c,const V&d){
  if(id<=0)return;
  auto&g=block[id];if(!g.faces)total++;
  g.faces++;g.box.add(a);g.box.add(b);g.box.add(c);g.box.add(d);
 }
 bool hidden(int id)const{return changed&&id&&block[id].gone();}
 bool valid(int id)const{return id>0&&id<count&&block[id].faces>0;}
 bool available(int id)const{return valid(id)&&block[id].fall<=0;}
 int down()const{int n=0;for(auto&b:block)n+=b.fall>0;return n;}
 bool obstructed(V p,float padding=0)const{
  for(const auto&b:block)if(b.fall>0&&p.z<=b.box.hi.z+1.f&&
    p.x>b.box.lo.x-padding&&p.x<b.box.hi.x+padding&&p.y>b.box.lo.y-padding&&p.y<b.box.hi.y+padding)return true;
  return false;
 }
 void reset(){for(auto&g:block)g.repair();if(changed)revision++;changed=false;}
};
struct SurveyHit {int id=0; V point,normal;float dist=0;bool surface=false;};
