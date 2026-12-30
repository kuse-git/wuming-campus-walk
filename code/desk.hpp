#pragma once
#include "paper.hpp"
namespace ui {
struct Desk:Paper {
 Game*game=nullptr;
 P2 mouse,prevMouse={-5,-5};
 float fps=0,fade=0;
 bool hover=false,moving=false,used=false;
 int action=-1,turn=0;
 int lastPin=-1;float clicked=-16;
 bool visible=false;
 float cx()const{return W*.5f;}float cy()const{return H*.5f;}
 Box header(float w,float h){return {cx()-w*.5f,cy()-h*.5f,w,h};}
 void handle(Game&g,Input&in){
  if(in.tap(SDL_SCANCODE_F11))g.requestFull=true;
  if(g.state==PLAY){
   for(int k=0;k<SDL_NUM_SCANCODES&&g.state==PLAY;k++)if(in.pressed[k])g.playKey(static_cast<SDL_Scancode>(k));
   return;
  }
  // A click choosing a card must not also activate its tool on the next frame.
  in.mouseDown=false;
  if(g.state==OPENING){
   if(in.click||in.tap(SDL_SCANCODE_RETURN)||in.tap(SDL_SCANCODE_SPACE)||in.tap(SDL_SCANCODE_ESCAPE)||in.tap(SDL_SCANCODE_W))g.skip();
   return;
  }
  if(in.tap(SDL_SCANCODE_N)&&(g.state==TITLE||g.state==PAUSE)){
   if(g.state==TITLE){g.start();g.skip();}
   g.panel();return;
  }
  if(g.state==PAUSE&&g.work.enabled&&in.tap(SDL_SCANCODE_BACKSPACE)){perform(g,89);return;}
  if(g.state==WORKSHOP){
   if(in.tap(SDL_SCANCODE_N)){closePage(g);in.click=0;return;}
   SDL_Scancode keys[]={SDL_SCANCODE_G,SDL_SCANCODE_Y,SDL_SCANCODE_U,SDL_SCANCODE_BACKSPACE};
   for(int i=0;i<4;i++)if(in.tap(keys[i])){perform(g,i);in.click=0;return;}
  }
  if(g.state==MAP&&in.tap(SDL_SCANCODE_TAB)){g.guidePage();return;}
  if(g.state==GUIDE){
   if(in.tap(SDL_SCANCODE_ESCAPE)||in.tap(SDL_SCANCODE_TAB)){g.mapPage();return;}
   if(in.tap(SDL_SCANCODE_M)||in.click==3){closePage(g);in.click=0;return;}
   for(int k=0;k<SDL_NUM_SCANCODES;k++)if(in.pressed[k]){
    int d=numberKey(static_cast<SDL_Scancode>(k));
    if(d>=0&&d<DISTRICT_COUNT){g.district(d);return;}
   }
   int nv=int(in.tap(SDL_SCANCODE_DOWN)||in.tap(SDL_SCANCODE_S))-int(in.tap(SDL_SCANCODE_UP)||in.tap(SDL_SCANCODE_W))-clamp(in.wheel,-1,1);
   int nh=int(in.tap(SDL_SCANCODE_RIGHT)||in.tap(SDL_SCANCODE_D))-int(in.tap(SDL_SCANCODE_LEFT)||in.tap(SDL_SCANCODE_A));
   if(nh)g.district(places[g.selected].area+nh);
   else if(nv){
    int k=places[g.selected].area,j=g.selected;
    do{j=(j+nv+PLACE_COUNT)%PLACE_COUNT;}while(places[j].area!=k);
    g.browse=g.selected=j;g.sound(MENU);
   }
   if(in.tap(SDL_SCANCODE_G))g.visitPlace(g.selected,true);
   if(in.tap(SDL_SCANCODE_RETURN)||in.tap(SDL_SCANCODE_KP_ENTER)||in.tap(SDL_SCANCODE_SPACE))g.visitPlace(g.selected,false);
   return;
  }
  if(g.state==ACTIONS){
   for(int k=0;k<SDL_NUM_SCANCODES;k++)if(in.pressed[k]){
    int d=numberKey(static_cast<SDL_Scancode>(k));
    if(d>=NUMBER_RIDES){perform(g,d-NUMBER_RIDES);return;}
   }
  }
  if(in.tap(SDL_SCANCODE_ESCAPE)||(in.click==3&&g.state!=MAP)||(g.state==ACTIONS&&in.tap(SDL_SCANCODE_Z))||
     (in.tap(SDL_SCANCODE_H)&&g.state==HELP)||(in.tap(SDL_SCANCODE_T)&&g.state==TRIALS)||(in.tap(SDL_SCANCODE_M)&&g.state==MAP)){
   closePage(g);in.click=0;return;
  }
  if(g.state==TITLE&&in.tap(SDL_SCANCODE_H)){g.open(HELP);return;}
  if(g.state==TITLE&&in.tap(SDL_SCANCODE_T)){g.open(TRIALS);return;}
  if(g.state==PAUSE&&in.tap(SDL_SCANCODE_M)&&g.race<0){g.open(MAP);g.selected=g.zone?11:max(0,g.dest());return;}
  int lines=g.state==WORKSHOP?5:g.state==ACTIONS?NACTS:g.state==TITLE?5:g.state==PAUSE?7:g.state==MAP?12:g.state==SETTINGS?10:g.state==TRIALS?3:g.state==FINISH?3:1;
  int nv=int(in.tap(SDL_SCANCODE_DOWN)||in.tap(SDL_SCANCODE_S))-int(in.tap(SDL_SCANCODE_UP)||in.tap(SDL_SCANCODE_W));
  int nh=int(in.tap(SDL_SCANCODE_RIGHT)||in.tap(SDL_SCANCODE_D))-int(in.tap(SDL_SCANCODE_LEFT)||in.tap(SDL_SCANCODE_A));
  if(g.state==ACTIONS)nv*=3;
  if(in.tap(SDL_SCANCODE_TAB))nv++;
  if(g.state==SETTINGS){if(nh)change(g,g.selected,nh);}
  else nv+=nh;
  nv-=clamp(in.wheel,-1,1);
  if(nv!=0){g.selected=(g.selected+nv+lines)%lines;g.sound(MENU);}
  if(g.state==MAP&&in.tap(SDL_SCANCODE_G))perform(g,30);
  else if(in.tap(SDL_SCANCODE_RETURN)||in.tap(SDL_SCANCODE_KP_ENTER)||in.tap(SDL_SCANCODE_SPACE)){
   bool inWorks=g.state==WORKSHOP;
   perform(g,g.state==MAP?31:g.selected);in.click=0;
   if(inWorks){in.pressed[SDL_SCANCODE_RETURN]=false;g.work.waitRelease=in.held(SDL_SCANCODE_RETURN);}
  }
 }
 void closePage(Game&g){
  if(g.state==TITLE)return;
  if(g.state==PAUSE||g.state==FINISH)g.set(PLAY);
  else if(g.state==MAP||g.state==GUIDE)g.set(PLAY);
  else g.set(g.returnPage);
  g.sound(MENU);
 }
 void change(Game&g,int i,int d){
  auto&p=g.pref;
  switch(i){
   case 0:p.quality=(p.quality+3+d)%3;break;
   case 1:g.requestFull=true;break;
   case 2:p.phase=(p.phase+4+d)%4;break;
   case 3:p.suit=(p.suit+3+d)%3;break;
   case 4:p.crowd=!p.crowd;break;
   case 5:p.sens=clamp(p.sens+d*.00028f,.00084f,.00532f);break;
   case 6:p.volume=sat(p.volume+d*.05f);if(d>0)g.muted=false;break;
   case 7:p.bgm=!p.bgm;break;
   case 8:p.fx=!p.fx;break;
   case 9:closePage(g);break;
  }
  g.dirty=true;g.sound(MENU);
 }
 void perform(Game&g,int i){
  if(i<0)return;
  if(i==99){closePage(g);return;}
  switch(g.state){
   case WORKSHOP:g.workshopChoice(i);break;
   case TITLE:
    if(i==88){g.start();g.skip();g.panel();}
    if(i==0)g.start();
    if(i==1)g.open(TRIALS);
    if(i==2)g.open(HELP);
    if(i==3)g.open(SETTINGS);
    if(i==4)g.quit=true;
    break;
   case PAUSE:
    if(i==88)g.panel();
    if(i==89){g.set(PLAY);g.rebuild();}
    if(i==0)g.set(PLAY);
    if(i==1){if(g.race>=0){g.abortRace();g.set(PLAY);}else{g.open(MAP);g.selected=g.zone?11:max(0,g.dest());}}
    if(i==2)g.open(TRIALS);
    if(i==3)g.open(HELP);
    if(i==4)g.open(SETTINGS);
    if(i==5){g.backToTitle();g.sound(ARRIVE);}
    if(i==6)g.quit=true;
    break;
   case HELP:closePage(g);break;
   case ACTIONS:g.set(PLAY);g.performAction(i+1);break;
   case TRIALS:if(i<3)g.beginRace(i);break;
   case SETTINGS:change(g,i,turn?turn:1);break;
   case FINISH:
    if(i==0)g.beginRace(g.result);
    if(i==1){g.returnPage=PLAY;g.set(TRIALS);}
    if(i==2)g.set(PLAY);
    break;
   case GUIDE:
    if(i==41){g.mapPage();break;}
    if(i==42||i==43){g.visitPlace(g.selected,i==42);break;}
    if(i>=50&&i<50+DISTRICT_COUNT){g.district(i-50);break;}
    if(i>=100&&i<100+PLACE_COUNT){
     if(i==lastPin&&g.wall-clicked<.51f)g.visitPlace(i-100,false);
     else {g.selected=g.browse=i-100;lastPin=i;clicked=g.wall;g.sound(NOTE);}
    }
    break;
   case MAP:
    if(i==40){g.guidePage();break;}
    if(i>=0&&i<12){
     if(g.selected==i&&lastPin==i&&g.wall-clicked<.48f)g.toPOI(i);
     else{g.selected=i;lastPin=i;clicked=g.wall;g.sound(NOTE);}
    }
    if(i==30){
     if(g.zone&&g.selected!=11)g.door(3);
     g.nav=g.selected;g.hasCustom=false;g.set(PLAY);g.sound(PING);
     g.notify(string("跟随指引  ·  ")+g.poi[g.selected].label);
    }
    if(i==31)g.toPOI(g.selected);
    if(i==32){g.nav=-1;g.hasCustom=false;g.set(PLAY);g.notify("自动指向附近的纸雁");}
    break;
   default:break;
  }
 }
 bool item(const Input&in,int id,Box b,bool focus=true){
  if(!b.hit(mouse)||used)return false;
  hover=true;
  if(focus&&moving&&game->selected!=id){game->selected=id;game->sound(MENU);}
  if(in.click==1){action=id;used=true;}
  return true;
 }
 void closeButton(Input&in,Box b){
  Box q={b.x+b.w-111,b.y+23,86,35};bool h=item(in,99,q,false);
  shape(q,9,h?white*.15f:white*.066f);
  text("返回",q.x+11,q.cy(),14,h?sun:ivory);text("ESC",q.x+65,q.cy()+.4f,13,h?sun:dim,2,.5f);
 }
 void headline(Input&in,Box box,string zh,string en,int sym){
  panel(box,23);closeButton(in,box);
  circle({box.x+45,box.y+43},20,sun*.13f);icon(sym,{box.x+45,box.y+43},11.4f,sun);
  text(zh,box.x+78,box.y+41,26,ivory,1);float x=box.x+78+width(zh,26,1)+16;
  text(en,x,box.y+46,13,dim,2,0,2.34f);
  rect({box.x+25,box.y+82,box.w-50,1},white*.128f);
 }
 void workshopShortcut(Input&in,Box b,bool restore=false){
  bool hot=item(in,restore?89:88,b,false);
  shape(b,13,hot?pale:restore?sun:dark*.9f);
  if(restore){
   text("一键复原全校",b.cx(),b.cy(),17.6f,dark,1,.5f,1);
  }else{
   shape({b.x+13,b.cy()-13,27,26},6,hot?dark:sun);
   text("N",b.x+26.5f,b.cy()-.5f,15,hot?ivory:dark,2,.5f);
   text("拆建工坊",b.x+55,b.cy()-.5f,18,hot?dark:ivory,1,0,1.45f);
   arrow({b.x+b.w-23,b.cy()},16,hot?dark:sun);
  }
 }
 void titlePage(Game&g,Input&in){
  float x=clamp(W*.079f,79.f,203.f),y=cy()-264;
  gradient({0,0,W*.31f,H},black*.948f,dark*.841f,true);
  gradient({W*.31f,0,W*.39f,H},dark*.841f,black*0,true);
  gradient({0,H*.62f,W,H*.38f},black*0,black*.52f);
  P2 mark={x+11,y+11};
  goose(mark,14.9f,sun,ivory);
  text("N N N U",x+37,y+10,14.7f,ivory,2,0,.3f);
  rect({x+111,y+4,1,15},ivory*.52f);
  text("WUMING CAMPUS",x+126,y+10.5f,14.3f,ivory*.91f,2,0,2.27f);
  float t=g.wall*.61f;
  float ty=y+97;
  string name="南师漫游";
  float s=105;shadow(name,x-8,ty,s,ivory,3,0,-4);
  float tx=x-4+width(name,s,3,-4);
  shape({tx+5,ty-33,31,61},4,Tint(0xc64635));
  shape({tx+7.2f,ty-30.6f,26.6f,56.2f},3,ivory*.85f,1.12f);
  text("武",tx+20.4f,ty-16,23.7f,ivory,3,.5f);text("鸣",tx+20.4f,ty+10.3f,23.7f,ivory,3,.5f);
  text("南宁师范大学",x+5,y+173,18.8f,ivory,0,0,4.8f);
  circle({x+166,y+173},2.2f,sun);
  text("武鸣校区",x+189,y+173,18.8f,ivory,0,0,4.8f);
  float top=y+244;
  const string options[]={"开始漫游","计时挑战","操作指南","游戏设置","退出游戏"};
  for(int i=0;i<5;i++){
   Box b={x,top+(i?i*51.f+14.f:0.f),292,i==0?56.f:48.f};
   item(in,i,b);
  }
  for(int i=0;i<5;i++){
   Box b={x,top+(i?i*51.f+14.f:0.f),292,i==0?56.f:48.f};
   bool active=g.selected==i;
   if(active||!i){
    shape(b,13,active?sun:ivory*.135f);
    if(!active)shape(b,13,ivory*.37f,1);
   }
   Tint c=active?dark:ivory;
   icon(i,{b.x+28,b.cy()},i?11.46f:12.52f,active?dark:sun);
   text(options[i],b.x+55,b.cy()-.72f,i?17.8f:19.8f,c,active||!i?1:0,0,1.79f);
   if(active)arrow({b.x+b.w-31+2.34f*sinf(g.wall*3.8f),b.cy()},22,c);
  }
  float bottom=H-38;
  if(H>=705){
   text("WUMING",x,bottom,13.3f,ivory*.68f,2,0,2.46f);rect({x+84,bottom-.5f,35,1},ivory*.44f);
   text("01",x+130,bottom,14.1f,sun,2);
  }
  workshopShortcut(in,{W-238,36,184,48});
  float rx=W-54;
  if(g.nStamp()){
   Box b={rx-170,bottom-23,170,46};shape(b,14,dark*.67f);
   goose({b.x+24,b.cy()},11,sun,pale);text("纸雁",b.x+47,b.cy(),16,ivory,1);
   text(fmt("%02d / 12",g.nStamp()),b.x+152,b.cy(),18,sun,2,1);
  }else{
   shadow("方向键选择     回车确认",rx,bottom,14.5f,ivory*.93f,0,1,1.03f);
  }
 }
 void pausePage(Game&g,Input&in){
  Box b=header(432,550);headline(in,b,"暂停","PAUSED",0);
  if(!g.zone&&g.race<0){
   workshopShortcut(in,{b.x+b.w+19,b.y+9,184,49});
   if(g.work.enabled)workshopShortcut(in,{b.x+b.w+19,b.y+69,184,49},true);
  }
  const char*names[]={"继续漫游",g.race>=0?"退出挑战":"校园地图","计时挑战","操作指南","游戏设置","返回书桌","退出游戏"};
  const int icons[]={0,9,1,2,3,7,4};
  float y0=b.y+103.f;
  for(int j=0;j<7;j++)item(in,j,{b.x+23,y0+j*54,b.w-46,49});
  for(int j=0;j<7;j++){
   Box r={b.x+23,y0+j*54,b.w-46,49};bool a=g.selected==j;
   if(a)shape(r,11,sun);
   icon(icons[j],{r.x+25,r.cy()},11,a?dark:dim);
   text(names[j],r.x+53,r.cy(),18.2f,a?dark:ivory,1,0,1);
   if(a)arrow({r.x+r.w-24,r.cy()},18,dark);
  }
  rect({b.x+24,b.y+b.h-58,b.w-48,1},white*.13f);
  text(g.location(),b.x+27,b.y+b.h-29,15.1f,ice);
  text(fmt("纸雁  %02d / 12",g.nStamp()),b.x+b.w-27,b.y+b.h-29,15.1f,sun,1,1);
 }



 void gesture(P2 p,float radius,int id,float t,Tint ink,Tint detail){
  auto a=Performance::pose(id,pmod(t,3.75f));
  auto flat=[&](V q){return p+P2(-q.x-.146f*q.y,-q.z)*radius;};
  auto arm=[&](P2 x,P2 y,float w,Tint c){line(x,y,w,c);circle(x,w*.5f,c);circle(y,w*.5f,c);};
  auto shoulder=a.hip+V(.42f*a.bank,0,.43f);
  auto cap=flat(shoulder+V(.13f*a.bank,0,.282f));
  arm(flat(a.hip),flat(shoulder),15,ink);
  circle(cap,8.3f,ink);arm(cap+P2(-6,-2),cap+P2(10,-2.7f),2.4f,detail);
  for(int i=0;i<2;i++){
   float s=i?1.f:-1.f;
   auto top=flat(shoulder+V(.142f*s,0,0)),wrist=flat(a.hand[i]);
   auto elbow=(top+wrist)*.5f+P2(-s*(id==4?13.f:id==3?4.f:8.f),id==4?-2.f:5.f);
   arm(top,elbow,5.9f,ink);arm(elbow,wrist,5.1f,ink);circle(wrist,3.42f,detail);
   auto thigh=flat(a.hip+V(.068f*s,0,0)),shoe=flat(a.ankle[i]);
   auto knee=(thigh+shoe)*.5f+P2(-s*3-a.ankle[i].y*7,0);
   arm(thigh,knee,6.7f,ink);arm(knee,shoe,5.8f,ink);arm(shoe,shoe+P2(-s*4,1),4,detail);
  }
 }
 void actionsPage(Game&g,Input&in){
  Box b=header(774,537);headline(in,b,"人物动作","EMOTES",6);
  Box cards[NACTS];
  for(int j=0;j<NACTS;j++){cards[j]={b.x+26+244*(j%3),b.y+102+185*(j/3),233,174};item(in,j,cards[j]);}
  for(int j=0;j<NACTS;j++){
   int id=j+1;bool hot=g.selected==j;Box q=cards[j];Tint ink=hot?dark:ivory;
   shape(q,15,hot?sun:white*.066f);
   shape({q.x+14,q.y+13,28,26},6,hot?dark:deep);
   text(to_string((j+5)%10),q.x+28,q.y+26,16,hot?sun:ivory,2,.5f);
   float t=hot?g.wall:.68f+.11f*(j%3);
   if(id==2)gesture({q.cx()+27,q.y+102},41,id,t+.12f,hot?forest:foam,hot?ivory:sun);
   gesture({q.cx()-(id==2?26:0),q.y+102},id==6?36:43,id,t,ink,hot?forest:sun);
   shape({q.cx()-43,q.y+104,86,1.6f},.8f,ink*.177f);
   text(actName[j],q.cx(),q.y+126,18.4f,ink,1,.5f,1);
   text(g.body.act==id?"再按一次结束":actDesc[j],q.cx(),q.y+151,14.3f,hot?dark*.814f:ice,0,.5f);
  }
  text("方向键选择    回车表演    移动时结束动作",b.x+29,b.y+498,15.7f,ice);
  text("Z  收起",b.x+b.w-30,b.y+498,15.7f,sun,1,1);
 }
 #include "workshop_ui.hpp"
 void controls(Game&g,Input&in){
  Box b=header(1056,606);headline(in,b,"操作指南","CONTROLS",2);
  using pair2=pair<string,string>;
  vector<pair2> lines[2]={
   {{"W A S D","移动  /  方向键也可以移动"},{"鼠标","环顾四周，滚轮拉近或拉远"},{"V  /  C","切换第一人称和第三人称"},{"Shift","按住奔跑，驾驶或飞行时加速"},{"Space","跳跃，连按两次启动飞行背包"},{"F","起飞或收起背包，松开方向键悬停"},{"Space   Ctrl","飞行时上升或下降，降到地面自动落地"},{"E","上下车，进出图书馆和阅览室"},{"1   2   3   4","观光车、踏板车、山地车、敞篷跑车"},{"W S  /  A D","加减速与转向，空格键紧急制动"},{"Q","骑踏板车加速后按住翘头，松开落地"}},
   {{"M","打开地图，按 Tab 查找校区楼栋"},{"Tab","漫游时切换要追踪的地标"},{"T","打开计时挑战，再按退出当前比赛"},{"R","脱困复位，挑战中回检查点并加时"},{"Home","回到南门并重置车辆"},{"L","切换晴昼、落日、蓝调和夜晚"},{"P   F12","隐藏界面或拍摄无界面的照片"},{"B   K","开关音乐或切换全局静音"},{"F11   F3","切换全屏或显示帧率"},{"Esc","暂停游戏或返回上一页"},{"Z   /   5 至 0","选择动作或跳舞，移动或再按一次结束"}}
  };
  for(int k=0;k<2;k++){
   float x=b.x+33+k*513;
   text(k?"探索与系统":"人物与载具",x,b.y+114,17.4f,sun,1,0,1.5f);
   for(int j=0;j<int(lines[k].size());j++){
    float y=b.y+151+j*36.f;auto&s=lines[k][j];
    if(j%2==0)shape({x-6,y-16,481,32},7,white*.043f);
    text(s.first,x+5,y,16.35f,foam,1);text(s.second,x+125,y,15.1f,ivory);
   }
  }
  rect({b.cx()-2,b.y+104,1,b.h-178},white*.12f);
  rect({b.x+29,b.y+b.h-63,b.w-58,1},white*.13f);
  goose({b.x+49,b.y+b.h-32},12,sun,pale);
  text("N  拆建工坊       G  挖掘机       Y  火箭筒       U  C4 标记       Backspace  复原全校",b.x+75,b.y+b.h-32,16,ice);
  Box z={b.x+b.w-165,b.y+b.h-52,136,39};bool hot=item(in,0,z,false);shape(z,11,hot?pale:sun);
  text("知道了",z.cx(),z.cy(),16.36f,dark,1,.5f,1.72f);
 }
 void settings(Game&g,Input&in){
  Box b=header(620,634);headline(in,b,"游戏设置","SETTINGS",3);
  auto&p=g.pref;
  string label[]={"画面品质","显示模式","校园天色","外套配色","校园人流","鼠标灵敏度","总音量","背景音乐","游戏音效","返回"};
  string which[]={"朱红","松绿","靛青"};
  auto mark=[](bool a)->string{return a?"开启":"关闭";};
  string opts[]={qualityName[p.quality],g.full?"全屏":"窗口",phases[p.phase],which[p.suit],mark(p.crowd),fmt("%d%%",int(lroundf(p.sens/.0000224f))),fmt("%d%%",int(lroundf(p.volume*100))),mark(p.bgm),mark(p.fx),""};
  for(int i=0;i<10;i++){
   Box r={b.x+21,b.y+99+i*47.f,b.w-42,43};
   if(item(in,i,r))turn=mouse.x<r.x+r.w-119?-1:1;
  }
  for(int i=0;i<10;i++){
   Box r={b.x+21,b.y+99+i*47.f,b.w-42,43};bool ac=g.selected==i;
   if(ac)shape(r,10,sun);else if(i==9)shape(r,10,white*.08f);
   Tint c=ac?dark:ivory;
   text(label[i],r.x+17,r.cy(),17.3f,c,ac?1:0,0,.96f);
   if(i==9){arrow({r.x+r.w-24,r.cy()},18,c,true);continue;}
   float x=r.x+r.w-113;
   if(i==5||i==6){
    float u=i==5?(p.sens-.00084f)/.00448f:p.volume;
    shape({r.x+182,r.cy()-2.5f,164,5},2.5f,c*.18f);
    shape({r.x+182,r.cy()-2.5f,164*u,5},2.5f,ac?dark:foam);
    circle({r.x+182+u*164,r.cy()},5,c);
   }
   if(i==3)circle({x-37,r.cy()},7.2f,p.suit==0?Tint(0xd94836):p.suit==1?Tint(0x29836c):Tint(0x4b70c4));
   for(int j:{-1,1})for(int a:{-1,1})line({x+j*88,r.cy()},{x+j*82,r.cy()+a*5.66f},1.86f,ac?dark:dim);
   text(opts[i],x,r.cy(),17.36f,ac?dark:foam,1,.5f);
  }
  text("左右键调整   ·   设置自动保存",b.cx(),b.y+b.h-34,15.3f,dim,0,.5f,.6f);
 }
 void challenges(Game&g,Input&in){
  Box b=header(850,566);headline(in,b,"计时挑战","TIME TRIALS",1);
  for(int i=0;i<3;i++)item(in,i,{b.x+24,b.y+105+133.f*i,b.w-48,119});
  for(int i=0;i<3;i++){
   auto &r=g.runs[i];
   Box p={b.x+24,b.y+105+133.f*i,b.w-48,119};bool ac=g.selected==i;
   shape(p,16,ac?sun:white*.061f);
   Tint t=ac?dark:ivory,l=ac?ocean:ice;
   P2 mark={p.x+52,p.cy()};
   circle(mark,30,ac?dark*.093f:foam*.107f);
   icon(11+(i==0?1:i==1?0:2),mark,19,ac?dark:foam);
   text(r.name,p.x+102,p.y+31,22.35f,t,1,0,1.2f);
   text(r.info,p.x+102,p.y+63,15.4f,l);
   text(fmt("%d 个检查点     目标 %d 秒",int(r.gates.size()),r.goal),p.x+102,p.y+91,14.76f,ac?ocean:dim);
   float x=p.x+p.w-131;
   text("个人最佳",x,p.y+41,14.5f,l,0,.5f,1.3f);
   text(g.pref.best[i]>0?timeText(g.pref.best[i]):"--:--.--",x,p.y+75,24,t,2,.5f);
   if(ac)arrow({p.x+p.w-43,p.cy()},23,dark);
  }
  text("按回车开始   ·   比赛中按 R 返回检查点，按 T 退出",b.cx(),b.y+b.h-32,15.4f,ice,0,.5f,.42f);
 }
 void results(Game&g,Input&in){
  Box b=header(620,447);headline(in,b,"抵达终点","FINISH",1);
  auto&r=g.runs[g.result];text(r.name,b.cx(),b.y+124,19.8f,ice,1,.5f,2);
  text(timeText(g.raceFinal),b.cx(),b.y+193,77,sun,2,.5f,.8f);
  string result=(g.highScore?"刷新个人最佳  ·  ":"")+(g.raceFinal<=r.goal?string("已达成目标时间"):string("已通过全部检查点"));
  text(result,b.cx(),b.y+256,17.6f,foam,1,.5f,1);
  text("个人最佳  "+timeText(g.pref.best[g.result])+fmt("      目标  %d 秒",r.goal),b.cx(),b.y+300,16.6f,ivory,0,.5f);
  const char*opt[]={"再跑一次","换个挑战","继续漫游"};
  for(int j=0;j<3;j++)item(in,j,{b.x+31+191.f*j,b.y+353,176,56});
  for(int j=0;j<3;j++){
   Box x={b.x+31+191.f*j,b.y+353,176,56};bool a=j==g.selected;
   shape(x,11,a?sun:white*.085f);text(opt[j],x.cx(),x.cy(),17.3f,a?dark:ivory,1,.5f,1);
  }
 }



 void atlas(Game&g,Input&in){
  Box b=header(1210,653);headline(in,b,"校园地图","CAMPUS MAP",9);
  Box directoryButton={b.x+402,b.y+20,215,44};
  bool choose=item(in,40,directoryButton,false);shape(directoryButton,11,choose?pale:sun);
  text("楼栋索引",directoryButton.x+16,directoryButton.cy(),16.8f,dark,1);
  text("108",directoryButton.x+108,directoryButton.cy(),16.8f,forest,2);
  text("TAB",directoryButton.x+168,directoryButton.cy(),15.5f,dark,2);
  text(g.work.enabled?fmt("拆建工坊    已拆 %02d / %02d",g.sites().down(),g.sites().total):fmt("已收集纸雁   %02d / 12",g.nStamp()),b.x+b.w-149,b.y+42,16.37f,sun,1,1,.4f);
  Box m={b.cx()-580,b.y+101,1160,435};
  image(m,{2,0},{3,1},white);
  auto here=[&](P2 a){return P2(m.x+(a.x+1040)*m.w/2400,m.y+(750-a.y)*m.h/900);};
  auto there=[&](P2 p){return P2((p.x-m.x)*2400/m.w-1040,750-(p.y-m.y)*900/m.h);};
  if(g.work.enabled)for(int i=1;i<SiteMap::count;i++){
   if(g.sites().block[i].fall>0||g.work.has(i)){
    auto center=here(g.sites().block[i].box.mid().xy());workBadge(center,g.work.has(i));
   }
  }
  P2 hereNow=here(g.zone?g.poi[2].p.xy():g.player.xy());
  float r=13.4f;
  array<P2,12> dirs={P2(-59,29),P2(60,-35),P2(-55,1),P2(-8,-43),P2(-74,-22),P2(0,-48),P2(24,39),P2(-26,39),P2(51,16),P2(1,-39),P2(-8,-45),P2(50,-17)};
  array<P2,12> dot;
  for(int i=0;i<12;i++){
   dot[i]=here(g.poi[i].p.xy());
   if(i==11){dot[i]=here(g.poi[2].p.xy())+P2(18,-37);line(here(g.poi[2].p.xy()),dot[i],1.85f,dark*.73f);}
  }
  int pin=-1;
  for(int i=0;i<12;i++){
   P2 center=dot[i]+dirs[i];
   float tw=width(g.poi[i].label,14.74f,1)+18;
   Box pick={center.x-tw*.5f,center.y-13,tw,26};
   if(len(mouse-dot[i])<17||pick.hit(mouse))pin=i;
  }
  if(pin>=0){hover=true;if(in.click==1){action=pin;used=true;}}
  if(in.click==3&&m.hit(mouse)&&!g.zone){
   auto pos=there(mouse);pos.x=clamp(pos.x,-970.f,1296.f);pos.y=clamp(pos.y,-105.f,663.f);
   g.custom=V(pos,g.bounds().floor(pos,3.f).z+1.8f);
   g.hasCustom=true;g.customTitle="标记";g.nav=-1;g.set(PLAY);g.sound(NOTE);g.notify("已标记  ·  跟随蓝色指引");return;
  }
  auto drawLabel=[&](int i){
   P2 p=dot[i];auto &q=g.poi[i];
   bool high=i==g.selected||i==pin;
   auto center=p+dirs[i];
   float tw=width(q.label,14.74f,1)+18;
   Box b={center.x-tw*.5f,center.y-13,tw,26};
   line(p,center,1.56f,deep*.74f);
   shape({b.x,b.y+2,b.w,b.h},6,black*.19f);shape(b,6,high?sun:ivory*.96f);
   text(q.label,center.x,center.y-.32f,14.74f,dark,1,.5f);
   if(high)circle(p,20+1.8f*sinf(g.wall*3.83f),deep*.8f,1.64f);
   badge(p,high?r+1:r-1,g.got(i),high);
  };
  for(int j=0;j<12;j++)if(j!=g.selected&&j!=pin)drawLabel(j);
  if(pin!=-1&&pin!=g.selected)drawLabel(pin);
  drawLabel(g.selected);
  if(g.hasCustom){auto a=here(g.custom.xy());circle(a,11,blue);icon(5,a,7.33f,white);}
  if(!g.zone)for(int j=0;j<g.fleetSize();j++){
   auto v=here(g.rides[j].p.xy());if(len(hereNow-v)>25&&len(dot[g.selected]-v)>20){circle(v,9,deep);text(j==EXCAVATOR?"G":to_string(j+1),v.x,v.y,12,sun,2,.5f);}
  }
  float gap=1.e5f;
  for(P2 place:dot)gap=min(gap,len(place-hereNow));
  if(gap<=23){
   circle(hereNow,6.2f,ivory);
   circle(hereNow,4.75f,Tint(0x0e86bc));
   if(!g.zone)pointer(hereNow+P2(sinf(g.yaw),-cosf(g.yaw))*8,g.yaw,4.48f,blue,ivory);
  }else{circle(hereNow,9.8f,blue*.29f);pointer(hereNow,g.zone?0:g.yaw,10.6f,Tint(0x0e86bc),ivory);}
  P2 n={m.x+34,m.y+36};circle(n,21,deep*.89f);pointer(n+P2(0,3),0,8.66f,sun,deep);
  text("N",n.x,n.y-12,10.5f,ivory,2,.5f);
  Box scaleBox={m.x+15,m.y+m.h-36,122,26};shape(scaleBox,6,deep*.859f);
  text("100 m",scaleBox.x+14,scaleBox.cy(),13,ivory,2);float gx=scaleBox.x+61,gy=scaleBox.cy();
  line({gx,gy},{gx+48.33f,gy},2,ivory);for(float i:{0.f,48.33f})line({gx+i,gy-3},{gx+i,gy+3},1.43f,ivory);
  float tx=b.x+33,ty=b.y+573;
  auto &p=g.poi[g.selected];
  text(p.label,tx,ty,23.46f,ivory,1);float off=width(p.label,23.46f,1)+16;
  text(p.area,tx+off,ty+1,16.42f,ice);
  text(g.got(g.selected)?"已收集":"待收集",tx+off+width(p.area,16.42f)+24,ty+1,16.2f,g.got(g.selected)?foam:sun);
  text(g.zone?"选择地标前往  ·  方向键切换地标":"单击选择，双击前往   ·   右键标记地图   ·   方向键切换地标",tx,ty+41,14.89f,dim);
  float x=b.x+b.w-32;
  Box warp={x-184,ty-10,184,56},track={x-353,ty-10,154,56},autoDest={x-494,ty-10,126,56};
  bool a=item(in,31,warp,false),d=item(in,30,track,false),e=item(in,32,autoDest,false);
  shape(warp,13,a?pale:sun);shape(track,13,d?ocean:white*.094f);
  text("快速前往",warp.x+19,warp.cy(),17.5f,dark,1);text("ENTER",warp.x+warp.w-19,warp.cy()+1,14,dark*.73f,2,1);
  text("追踪地标",track.x+18,track.cy(),17.4f,ivory,1);
  text("G",track.x+track.w-20,track.cy()+1,18,foam,2,1);
  text("自动指引",autoDest.cx(),autoDest.cy(),16.97f,e?sun:ice,0,.5f);
 }



 #include "directory.hpp"
 void radar(Game&g){
  P2 p={95,94};float radius=65;
  float z=g.flying?.306f:g.on>=0?.442f:.613f;
  if(!g.zone){
   circle(p,radius+6.5f,black*.22f);circle(p,radius+4,dark*.91f);circle(p,radius+1,ivory*.97f);
   mini(p,g.player.xy(),radius,z,white);
   auto uv=[&](V a,float r){
    P2 d=(a-g.player).xy()*z;d.y=-d.y;
    if(len(d)>r)d=unit(d)*r;return p+d;};
   if(g.race<0){
    if(g.work.enabled)for(int i=1;i<SiteMap::count;i++){
     auto &model=g.sites().block[i];
     if(!model.faces||(model.fall<=0&&!g.work.has(i)))continue;
     if(len((model.box.mid()-g.player).xy())*z<radius-9)workBadge(uv(model.box.mid(),radius-9),g.work.has(i));
    }
    if(!g.work.enabled)for(int i=0;i<11;i++)if(!g.got(i)&&len((g.poi[i].p-g.player).xy())*z<radius-7){
     P2 v=uv(g.poi[i].p,radius-7);circle(v,5.5f,deep);circle(v,3.48f,sun);
    }
    for(int i=0;i<g.fleetSize();i++)if(g.on!=i&&len((g.rides[i].p-g.player).xy())*z<radius-9){
     P2 v=uv(g.rides[i].p,radius-9);if(len(v-p)>14){circle(v,6.49f,deep);text(i==EXCAVATOR?"G":to_string(i+1),v.x,v.y,9.7f,foam,2,.5f);}
    }
   }
   if(g.race>=0||g.hasCustom||g.dest()>=0){
    auto goal=uv(g.currentTarget(),radius-8.f);
    if(g.race>=0){
     auto&r=g.runs[g.race];P2 a=p;
     for(int j=g.gate;j<min(int(r.gates.size()),g.gate+4);j++){
      P2 b=uv(r.gates[j],radius-5);
      line(a,b,3.43f,forest*.92f);line(a,b,1.26f,pale);
      circle(b,3,forest);a=b;if(len(r.gates[j]-g.player)*z>radius)break;
     }
    }
    circle(goal,6,dark);circle(goal,4,g.hasCustom?foam:sun);
   }
   pointer(p,g.yaw,10.6f,Tint(0x1387bf),ivory);
   circle({p.x,p.y-radius},10.4f,dark);text("N",p.x,p.y-radius-.3f,12.8f,ivory,2,.5f);
   circle({p.x,p.y+radius},11,dark);text("M",p.x,p.y+radius,12.4f,ivory,2,.5f);
  }
  if(g.work.enabled)return;
  float x=g.zone?30:178;
  string loc=g.location();float ww=max(135.f,width(loc,18.1f,1)+50);
  shape({x,36,ww,37},12,dark*.785f);
  icon(5,{x+19,54.5f},9.8f,foam);text(loc,x+37,54,18.1f,ivory,1);
  if(g.race>=0){
   auto &r=g.runs[g.race];shape({x,80,132,31},10,dark*.78f);icon(1,{x+17,95},8,sun);
   text(r.name,x+34,95,15,sun,1,0,1.33f);
  }else{
   shape({x,80,110,31},10,dark*.78f);goose({x+17,96},9.5f,sun,ivory);
   text(fmt("%02d / 12",g.nStamp()),x+36,95,17.4f,ivory,2,0,.95f);
  }
 }
 void compass(Game&g){
  float x=cx(),y=33;float deg=g.yaw/D2R;
  const string lab[]={"N","NE","E","SE","S","SW","W","NW"};
  for(int i=-8;i<=8;i++){
   int idx=int(roundf(deg/7.5f))+i;float d=(idx*7.5f-deg)*2.55f;
   float u=1-sstep(79.f,157.f,abs(d));
   if(idx%6==0)shadow(lab[(idx/6%8+8)%8],x+d,y,15.67f,ivory*u,2,.5f,.76f);
   else{
    float h=idx%3==0?8.f:4.f;
    rect({x+d+.42f,y-h*.52f+1,2,h+.71f},black*(u*.49f));
    rect({x+d-.42f,y-h*.52f,1.44f,h},ivory*(u*.94f));
   }
  }
  tri({x-4.8f,y+16},{x+4.8f,y+16},{x,y+10.4f},sun);
 }
 void bearing(Game&g,const Camera&cam){
  bool course=g.race>=0;
  if(!course&&!g.hasCustom&&g.dest()<0&&g.zone!=1)return;
  int i=g.dest();V p=g.currentTarget();
  float d=len((p-g.player).xy());
  if(!course&&(d<(g.zone?3.f:4.52f)||g.portal()==1))return;
  string title=course?fmt("%02d / %02d",g.gate+1,int(g.runs[g.race].gates.size())):g.hasCustom?g.customTitle:g.zone==1?"阅览室":i==11&&!g.zone?"阅览室 · 入口":i==2&&g.got(2)?"图书馆 · 入口":i>=0?g.poi[i].label:"";
  string range=fmt("%d m",int(lroundf(d)));
  Tint tint=g.hasCustom||g.zone==1?foam:sun;
  float dist=len(p-cam.eye);
  if(course)p.z+=g.race==2?8.2f:g.race==1?6.5f:5.46f;else p.z+=g.zone?.93f:2.88f;
  auto proj=cam.vp.project(p);
  float widthCase=course?width(range,16,2)+31:width(title,15,1)+width(range,15.66f,2)+38;
  float dx=proj.x/max(.0001f,proj.w),dy=proj.y/max(.0001f,proj.w);
  if(proj.w<0||abs(dx)>.924f-widthCase/W||abs(dy)>.89f){
   if(course&&dist<13)return;
   float turnAngle=remainderf(face((p-g.player).xy())-g.yaw,TAU);
   bool left=turnAngle<0;float x=left?41:W-41;
   float y=cy()+clamp((abs(turnAngle)-PI*.5f)*68.f,-90.f,92.f);
   shape({x-24,y-34,48,68},15,dark*.82f);arrow({x,y-9},21,tint,left);text(fmt("%d",int(d)),x,y+14,13.2f,ivory,2,.5f);
   return;
  }
  float x=cx()*(1+dx),y=clamp(cy()*(1-dy),course?146.f:118.f,H-150.f);
  if(y<175.f&&x<283.f)x=284+widthCase*.5f;
  if(y<129.f&&x>W-206.f)x=W-213-widthCase*.5f;
  if(course&&d<14)return;
  float alpha=course?sstep(14,26,d):g.zone?.82f:.957f;
  Box b={x-widthCase*.5f,y-22,widthCase,30};
  shape(b,11,dark*(.86f*alpha));
  if(!course)text(title,b.x+13,b.cy(),15,ivory*alpha,1);
  text(range,course?b.cx():b.x+b.w-13,b.cy(),15.66f,tint*alpha,2,course?.5f:1);
  tri({x-5.57f,y+12},{x+5.57f,y+12},{x,y+18},tint*alpha);
 }
 void spot(Game&g){
  string msg;int a=g.nearestCar(),d=g.portal();
  if(g.race<0&&g.on<0){
   if(d){const char*q[]={"","进入图书馆","进入阅览室","离开图书馆","返回中庭"};msg=q[d];}
   else if(a>=0)msg="驾驶"+string(rideName[a]);
  }
  if(msg.size()){
   float w=width(msg,16.55f,1)+68;
   Box b={cx()-w*.5f,H-148,w,42};
   shape(b,13,dark*.874f);key("E",b.x+10,b.cy(),25,true);
   text(msg,b.x+46,b.cy(),16.55f,ivory,1);
  }
 }
 void toast(Game&g){
  bool got=g.stampLeft>0&&g.lastStamp>=0;
  if(got&&g.race<0){
   float a=sat(min(g.stampLeft*3.07f,(3.41f-g.stampLeft)*5.43f));
   float y=82-12*(1-a);
   string t=g.nStamp()==12?"十二只纸雁已集齐":g.poi[g.lastStamp].label+"  ·  收到纸雁";
   float w=width(t,17.5f,1)+73;
   shape({cx()-w*.5f,y-20.5f,w,41},15,dark*(.92f*a));
   goose({cx()-w*.5f+27,y},12.8f,sun*a,pale*a);
   text(t,cx()-w*.5f+50,y,17.5f,sun*a,1);
  }
  if(g.toastLeft>0&&g.race<0&&!got){
   float a=sat(g.toastLeft*4.5f);
   auto w=width(g.notification,15.6f)+44;
   float y=g.work.enabled?122.f:84.f;
   shape({cx()-w*.5f,y-18,w,37},15,dark*(.769f*a));
   text(g.notification,cx(),y,15.6f,ivory*a,0,.5f);
  }
 }
 void drivePanel(Game&g){
  bool jet=g.flying,car=g.on>=0;
  if(!jet&&!car)return;
  float x=W-35,y=H-34;
  auto a=jet?g.bounds().floor(g.player.xy(),g.player.z+.41f).z:0.f;
  Box b={x-231,y-(jet?141.f:113.f),231,jet?141.f:113.f};
  shape(b,16,dark*.845f);shape(b,16,white*.113f,1);
  float sx=b.x+18,ty=b.y+20;
  icon(jet?13:11,{sx+9,ty+3},10,jet?foam:sun);
  text(jet?"飞行背包":rideName[g.on],sx+28,ty+2,15,ivory,1,0,.67f);
  if(jet)text(fmt("%.0f m",max(0.f,g.player.z-a)),x-16,ty+2,16,foam,2,1);
  else if(g.on==1&&g.rides[1].wheelie>.025f)text(fmt("翘头 %.0f°",g.rides[1].wheelie*180/PI),x-16,ty+2,15,sun,1,1);
  else text(g.rides[g.on].vel<-.2f?"R":g.pace<.11f?"P":"D",x-20,ty+3,19,sun,2,1);
  int speed=int((jet?len(g.velocity):g.pace)*3.6f+.5f);
  text(fmt("%03d",speed),sx,ty+43,46,white,2,0,.8f);
  text("KM/H",sx+100,ty+54,14.25f,ice,2,0,.71f);
  float ratio=jet?g.charge*.01f:sat(g.pace/(fleet[g.on].vmax+fleet[g.on].extra));
  for(int i=0;i<20;i++){
   float t=sat(ratio*20-i);Tint c=jet?(g.empty?poppy:foam):(i>=17?poppy:sun);
   shape({sx+9.88f*i,ty+72,7.58f,6.5f},1.3f,white*.21f);
   if(t>.05f)shape({sx+9.88f*i,ty+72,7.58f*t,6.5f},1.3f,c);
  }
  if(jet){text(g.empty?"加速冷却":"加速能量",sx,ty+98,13,ice);text(fmt("%.0f%%",g.charge),x-16,ty+98,14.4f,foam,2,1);}
 }



 void trialHud(Game&g){
  if(g.race<0)return;
  Box box={cx()-143,23,286,57};shape(box,16,dark*.892f);
  text(timeText(g.clock),box.x+20,box.cy()-1,28.7f,ivory,2);
  rect({box.x+145,box.y+14,1,29},white*.273f);
  text(fmt("%02d / %02d",g.gate,int(g.runs[g.race].gates.size())),box.x+214,box.cy(),21.6f,g.targetSplit>.35f?foam:sun,2,.5f,1);
  auto&r=g.runs[g.race];
  for(int j=0;j<int(r.gates.size());j++){
   float step=248.f/r.gates.size();
   rect({box.x+19+j*step,box.y+49,step-2,2.86f},j<g.gate?foam:j==g.gate?sun:white*.24f);
  }
  if(g.countdown>0||g.clock<.63f){
   int n=clamp(int(ceilf(g.countdown)),0,3);
   float t=max(0.f,g.countdown-floorf(g.countdown));
   auto p=P2(cx(),cy()-48);
   circle(p,61+5*t,dark*.76f);arc(p,64+5*t,0,TAU*max(.001f,t),4,sun,66);
   text(n?to_string(n):"GO",p.x,p.y,67+5*t,sun,2,.5f);
   if(n){string msg=g.race==2?"朝向金环可辅助调整高度   ·   空格上升，Ctrl 下降":g.race==1?"穿过金环   ·   转弯前松开 W 或轻点空格减速":"沿跑道穿过金环   ·   按住 Shift 奔跑";
    float w=width(msg,17)+34;
    shape({cx()-w*.5f,H-184,w,40},13,dark*.91f);text(msg,cx(),H-164,17,ivory,0,.5f);
   }
  }
  if(g.toastLeft>0&&g.clock>.65f)shadow(g.notification,cx(),105,16.53f,sun,1,.5f);
 }
 void hints(Game&g){
  vector<pair<string,string>> actions;
  if(g.on>=0){actions={{"W S","加减速"},{"A D","转向"},{"Space","刹车"},{"Shift","加速"}};if(g.on==1)actions.emplace_back("Q","按住翘头");}
  else if(g.flying)actions={{"Space","上升"},{"Ctrl","下降"},{"Shift","加速"}};
  else if(g.zone)actions={{"WASD","走动"},{"E","进出"},{"Z","动作"},{"M","地图"},{"H","帮助"}};
  else if(g.race==0)actions={{"WASD","方向"},{"Shift","奔跑"},{"Space","跳跃"}};
  else if(g.hintLeft>0)actions={{"WASD","移动"},{"Shift","奔跑"},{"Space","跳跃"},{"1-4","叫车"},{"Z","动作"},{"F","飞行"},{"M","地图"},{"N","工坊"},{"H","帮助"}};
  else actions={{"1-4","叫车"},{"Z","动作"},{"F","飞行"},{"M","地图"},{"T","挑战"},{"N","拆建工坊"},{"H","帮助"}};
  if(g.race>=0){actions.emplace_back("R","复位");actions.emplace_back("T","退出");}
  else if(g.on>=0){actions.emplace_back("E","下车");actions.emplace_back("M","地图");}
  else if(g.flying){actions.emplace_back("F","收起");actions.emplace_back("M","地图");}
  float sx=31,y=H-57,w=14;
  constexpr float sz=15.07f;
  for(auto it:actions)w+=max(sz*1.48f,width(it.first,sz*1.48f*.559f,2)+15)+7+width(it.second,sz)+19;
  shape({sx,y-23,w,46},14,dark*.803f);
  float x=sx+16;
  for(auto &it:actions)x+=hint(it.first,it.second,x,y,it.first=="F"||it.first=="E",sz)+19;
 }
 void overlay(Game&g,const Camera&cam){
  if(g.cinema)return;
  if(g.body.act&&!g.body.stopping){
   int ix=g.body.act-1;
   Box b={27,25,390,53};
   shape(b,16,dark*.86f);
   key(to_string((ix+5)%10),b.x+16,b.cy(),24);
   text(actName[ix],b.x+57,b.cy(),17.5f,ivory,1);
   text("移动收招    Z 换动作",b.x+b.w-18,b.cy(),14.7f,ice,0,1);
   if(musical(g.body.act)){
    for(int j=0;j<4;j++){
     float beat=pmod(g.body.age*DANCE_BPM/60.f-j,4.f);
     float l=9+14*(1-sstep(0,.91f,beat));
     shape({b.x+165+j*8,b.cy()-l*.5f,4,l},2,sun);
    }
   }
   if(g.toastLeft>0)toast(g);
   return;
  }
  gradient({0,0,W,135},black*.235f,black*0);
  gradient({0,H-138,W,138},black*0,black*.249f);
  radar(g);
  if(g.work.enabled){
   if(g.toastLeft<=0&&(g.nav>=0||g.hasCustom))bearing(g,cam);
   workshopHUD(g,cam);drivePanel(g);toast(g);return;
  }
  if(g.race<0)compass(g);
  if((g.race<0||g.countdown<=0)&&g.toastLeft<=0&&g.stampLeft<=0)bearing(g,cam);
  hints(g);spot(g);drivePanel(g);trialHud(g);toast(g);
  Box b={W-184,34,154,37};
  shape(b,12,dark*.794f);key("V",b.x+12,b.cy(),21.3f);text(cameraName[g.pref.first],b.x+49,b.cy(),16.3f,ivory,1,0,1);
  if(!g.zone){float x=W-130;shape({x,79,100,32},11,dark*.78f);icon(6,{x+19,95},9.15f,g.pref.phase<2?sun:foam);text(phases[g.pref.phase],x+37,94.5f,14.8f,ivory,0,0,1.89f);}
  if(g.muted){shape({W-108,120,78,31},11,dark*.75f);text("已静音",W-69,135.5f,14.3f,sun,0,.5f);}
  if(g.pref.first){
   circle({cx(),cy()},3.25f,black*.52f);circle({cx(),cy()},2.05f,ivory);
  }
  if(g.showFPS){shape({29,H-123,94,33},10,dark*.84f);text(fmt("%.0f FPS",fps),76,H-106.5f,16,foam,2,.5f,.47f);}
 }
 void running(Game&g,const Camera&cam,Input&in,float frameRate){
  game=&g;fps=frameRate;action=-1;turn=0;
  hover=used=false;mouse={in.mx,in.my};moving=l2(mouse-prevMouse)>.5f;prevMouse=mouse;
  v.clear();
  if(g.state==TITLE)titlePage(g,in);
  else if(g.state==OPENING){
   float a=sstep(0.f,.34f,g.enter)*(1-sstep(1.71f,2.63f,g.enter));
   gradient({0,H-190,W,190},black*0,black*(.68f*a));
   shadow("武鸣校区",66,H-84,34,ivory*a,1,0,6);
   shadow("NANNING NORMAL UNIVERSITY",68,H-47,13.5f,sun*a,2,0,2.4f);
   shadow("空格跳过",W-54,H-47,15.4f,ivory*a,0,1,1.5f);
  }
  else if(g.state==PLAY)overlay(g,cam);
  else{
   rect({0,0,W,H},black*.537f);
   if(g.state==PAUSE)pausePage(g,in);
   if(g.state==HELP)controls(g,in);
   if(g.state==ACTIONS)actionsPage(g,in);
   if(g.state==WORKSHOP)workPage(g,in);
   if(g.state==TRIALS)challenges(g,in);
   if(g.state==SETTINGS)settings(g,in);
   if(g.state==FINISH)results(g,in);
   if(g.state==MAP)atlas(g,in);
   if(g.state==GUIDE)directoryMap(g,in);
  }
  flush();
  if(action>=0)perform(g,action);
 }
 void loading(float progress,string step){
  v.clear();
  gradient({0,0,W,H},Tint(0x143944),dark);
  goose({cx(),cy()-77},30,sun,ivory);text("南师漫游",cx(),cy()-2,55.5f,ivory,3,.5f,2);
  shape({cx()-181,cy()+61,362,4.53f},2.1f,white*.134f);
  shape({cx()-181,cy()+61,362*max(.016f,progress),4.53f},2.1f,sun);
  text(step,cx(),cy()+99,15,ice,0,.5f,1.55f);flush();
 }
};
}

