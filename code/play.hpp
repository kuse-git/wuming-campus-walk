#pragma once
#include "forms.hpp"
#include "render.hpp"
#include "places.hpp"
enum State {TITLE,OPENING,PLAY,MAP,PAUSE,HELP,TRIALS,SETTINGS,FINISH,ACTIONS,GUIDE,WORKSHOP};
struct Input {
 bool pressed[SDL_NUM_SCANCODES]={},down[SDL_NUM_SCANCODES]={},mouseDown=false;
 int wheel=0,click=0;float mx=0,my=0,dx=0,dy=0;P2 pad{},aim{};float accel=0,slow=0;
 void key(SDL_Scancode sc,bool v){if(sc!=0&&sc<SDL_NUM_SCANCODES){pressed[sc]|=v&&!down[sc];down[sc]=v;}}
 bool tap(SDL_Scancode k)const{return pressed[k];}
 bool held(SDL_Scancode k)const{return down[k];}
 void reset(){memset(pressed,0,sizeof pressed);wheel=click=0;dx=dy=0;}
 void release(){reset();memset(down,0,sizeof down);pad=aim={};mouseDown=false;accel=slow=0;}
};
struct Point {
 string label,area;V p,arrive;float yaw;int zone=0;
};
constexpr int RIDE_COUNT=5;
struct Handling{
 float width,reach,wheel,clearance,acceleration,vmax,extra,steer,ratio,tilt,zoom;
};
constexpr Handling fleet[RIDE_COUNT]={
 {.826f,.976f,.305f,2.27f,8.6f,19.70f,3.8f,.584f,.50f,.023f,6.97f},
 {.304f,.560f,.237f,2.02f,9.8f,23.15f,5.2f,.472f,.86f,.244f,5.37f},
 {.315f,.549f,.341f,2.09f,4.2f, 8.80f,4.1f,.526f,.92f,.284f,4.93f},
 {.893f,1.09f,.312f,1.72f,12.4f,30.4f,7.7f,.533f,.456f,.044f,6.55f},
 {1.095f,.88f,.36f,3.08f,5.12f,7.22f,3.8f,.75f,.35f,0.f,8.85f}
};
inline int numberKey(SDL_Scancode k){
 if(k>=SDL_SCANCODE_1&&k<=SDL_SCANCODE_0)return int(k)-int(SDL_SCANCODE_1);
 if(k>=SDL_SCANCODE_KP_1&&k<=SDL_SCANCODE_KP_0)return int(k)-int(SDL_SCANCODE_KP_1);
 return -1;
}
struct Ride {
 V p;float yaw=0,vel=0,steer=0,roll=0,spin=0,hit=0,slope=0;bool brake=false;
 float wheelie=0,liftRate=0,crank=0,tapTime=0;
};
struct Race {
 string name,info;int type;V start;float yaw;int goal;vector<V> gates;
};
struct Dust {
 V p,v;float span,age;int paint;float radius;
};
struct Memo {
 int mask=0,quality=1,phase=0,suit=0;
 bool crowd=true,fx=true,bgm=true,first=false;
 float sens=.00224f,volume=.63f;
 float best[3]={};
 void limit(){
  mask=mask&4095;quality=clamp(quality,0,2);phase=clamp(phase,0,3);suit=clamp(suit,0,2);
  sens=clamp(sens,.0008f,.0055f);volume=sat(volume);
  for(auto&b:best)if(!isfinite(b)||b<0||b>100000)b=0;
 }
 void load(const fs::path&file){
  ifstream f(file);int v=0;if(f>>v&&v==3)f>>mask>>best[0]>>best[1]>>best[2]>>quality>>phase>>suit>>crowd>>fx>>bgm>>first>>sens>>volume;
  limit();
 }
 bool save(const fs::path&file){
  limit();ofstream f(file);if(f)f<<"3 "<<mask<<" "<<best[0]<<" "<<best[1]<<" "<<best[2]<<" "<<quality<<" "<<phase<<" "<<suit<<" "<<crowd<<" "<<fx<<" "<<bgm<<" "<<first<<" "<<sens<<" "<<volume<<"\n";f.close();return bool(f);
 }
};
static const char* phases[]={"晴昼","落日","蓝调","夜晚"};
static const char* qualityName[]={"流畅","均衡","精细"};
static const char* rideName[]={"校园观光车","电动踏板车","山地自行车","敞篷跑车","履带挖掘机"};
static const char* cameraName[]={"第三人称","第一人称"};
static string timeText(float t){int i=int(max(0.f,t)*100.f+.0001f);return fmt("%02d:%02d.%02d",i/6000,i/100%60,i%100);}
enum Cue {PING,NOTE,TAKE,STEP,LAND,RUSH,DOOR,VROOM,BUMP,FIRE,SNAP,ARRIVE,MENU,SCOOP,LAUNCH,SPLIT,CRACK,REBUILD};
struct Game{
 Stage *stage=nullptr;Memo pref;
 State state=TITLE,previous=TITLE,returnPage=PLAY;
 int selected=0,zone=0,on=-1,active=-1,hoverPin=-1,race=-1,gate=0,result=-1,nav=-1;
 float time=0,wall=0,enter=0,trans=1,mouseIdle=0;
 float countdown=0,clock=0,raceFinal=0,targetSplit=0,finishBeat=0;
 bool highScore=false,muted=false,quit=false,full=false,requestFull=false,cinema=false,shoot=false,seen=false,hasCustom=false,dirty=false;
 float uiW=1280,uiH=720;
 vector<Point> poi;
 vector<Race> runs;
 vector<Dust> parts;
 vector<Cue> sounds;
 Ride rides[RIDE_COUNT]; BodyMotion body;Workshop work;
 int fleetSize()const{return work.enabled?RIDE_COUNT:NUMBER_RIDES;}
 V player,velocity,custom;float yaw=0,pitch=-.087f,facing=0,zoom=5.15f,follow=5.15f,camZ=0,smoothFall=0;
 float boost=0,deploy=0,charge=100,pace=0,stepClock=0,jog=0,move=0,lean=0;
 float lastJump=-5,groundedFor=.1f,coyote=.08f,hintLeft=0,stampLeft=0,toastLeft=0,touchdown=0,rev=0,knock=0;
 float distance=0,flyingTime=0,drivingTime=0;int lastStamp=-1;
 bool flying=false,grounded=true,empty=false,wet=false;
 string notification,customTitle="标记";
 int browse=-1;
 P2 mapCursor={};float mapScale=1;bool showFPS=false;
 int fieldMat=0;V safe;float safeYaw=0;
 // Preserve a short directional tap even when press and release arrive in one frame.
 P2 nudge{};float nudgeLeft=0;
 int nStamp()const{int x=pref.mask,n=0;while(x){n+=x&1;x>>=1;}return n;}
 bool got(int i)const{return (pref.mask>>i)&1;}
 void sound(Cue q){sounds.push_back(q);}
 void notify(string s,float t=2.35f){notification=s;toastLeft=t;}
 Collision&bounds()const{return zone?stage->inside:stage->outside;}
 static string status(State s){const char*names[]={"title","opening","play","map","paused","help","trials","settings","finish","actions","guide","workshop"};return names[int(s)];}
 void set(State s){nudgeLeft=0;previous=state;state=s;selected=0;enter=0;hoverPin=-1;trans=1;}
 void open(State s){returnPage=state;set(s);sound(MENU);}
 #include "workshop_play.hpp"
 void init(Stage &map){
  stage=&map;
  auto add=[&](string name,string where,float x,float y,float ax,float ay,float a,float limit=5.6f,int area=0){
   auto&b=area?stage->inside:stage->outside;
   V p={x,y,b.floor({x,y},limit).z};
   V start={ax,ay,b.floor({ax,ay},area?1.f:limit).z+.024f};
   poi.push_back({name,where,p,start,a*D2R,area});
  };
  add("南门","校门前庭",0,10.8f,-3,-11.65f,0);
  add("南师广场","升旗台",16,70,15,52,-5);
  add("图书馆","中央台阶",0,389,0,370,0);
  add("第一教学楼","教学区",-81,146,-81,132,0);
  add("主体育场","足球场中圈",-265,74,-265,40,0);
  add("西区田径场","西区",-758,73,-758,49,0);
  add("音乐与舞蹈学院","艺苑",293,148,274,155,109);
  add("兰桂桥","兰桂溪",425,177,408,176.49f,88);
  add("3号实验教学楼","临溪钟楼",612,391,599,388,37);
  add("东门（东北）","实验教学区",617,563,617,595,180);
  add("兰园田径场","兰园",1083,490,1083,456,0);
  add("阅览室","图书馆内",60.28f,-1,60.3f,-9,0,1.f,2);
  // Two tapered straights and semicircles form one full lane of the main track.
  Race run={"环场一圈","沿红色跑道跑完一圈，穿过全部金环。",0,{-306,104,.124f},PI,82,{}};
  float r=41.f,cy=74,cy0=cy-42.195f,cy1=cy+42.195f;
  for(float y:{71.f,40.f})run.gates.push_back({-306,y,1.22f});
  for(int j=0;j<=5;j++){float a=PI+PI*j/5;run.gates.push_back({-265+r*cosf(a),cy0+r*sinf(a),1.22f});}
  for(float y:{60.f,91.f})run.gates.push_back({-224,y,1.22f});
  for(int j=0;j<=5;j++){float a=PI*j/5;run.gates.push_back({-265+r*cosf(a),cy1+r*sinf(a),1.22f});}
  run.gates.push_back({-306,104,1.22f});
  runs.push_back(run);
  runs.push_back({"林荫车手","驾驶观光车，穿过广场和图书馆前的林荫路。",1,{15,4,.04f},0,65,{
   {15,38,1.7f},{15,83,1.7f},{26,123,1.7f},{38.5f,143,1.7f},{38.5f,213,1.7f},{38.5f,285,1.7f},{38.5f,363,1.7f},{15,372,1.7f},{-15,372,1.7f},{-38.5f,363,1.7f},{-38.5f,262,1.7f},{-38.5f,174,1.7f},{-36,134,1.7f},{-15,105,1.7f},{-15,41,1.7f},{-13,5,1.7f}}});
  runs.push_back({"飞越武鸣","用飞行背包从南门飞越图书馆，抵达钟楼。",2,{0,-22,4.7f},0,54,{
   {0,16,5.7f},{0,65,19},{-6,129,27},{-12,235,32},{0,346,40},{0,427,48},{66,461,47},{165,441,43},{260,391,44},{347,349,42},{426,323,37},{504,328,30},{576,347,30},{618,370,39}}});
  for(int i=0;i<int(runs.size());++i){
   auto&g=runs[i];if(i==0)g.gates.erase(g.gates.begin()+1);
   if(i==1){g.start.x=13;g.gates[0].x=g.gates[1].x=13;}
  }
  home(false);
 }
 void resetCars(){
  rides[0]=Ride{};rides[0].p={-6.38f,-9.18f,.025f};rides[0].yaw=.12f;
  rides[1]=Ride{};rides[1].p={.13f,-9.24f,.025f};rides[1].yaw=-.092f;
  rides[2]=Ride{};rides[2].p={3.22f,-8.14f,.025f};rides[2].yaw=-.39f;
  rides[3]=Ride{};rides[3].p={-11.17f,-8.37f,.025f};rides[3].yaw=.27f;
  rides[4]=Ride{};rides[4].p={-22,-14,.02f};rides[4].yaw=-.14f;work.swivel=work.cycle=0;
 }
 void place(V p,float dir0,int area=0){
  if(on>=0){auto&r=rides[on];r.vel=r.wheelie=r.liftRate=r.tapTime=r.roll=r.steer=0;}
  nudgeLeft=0;body.reset();stow();zone=area;player=p;facing=yaw=dir0;pitch=area?-.026f:-.09f;
  velocity={};on=-1;flying=false;empty=false;wet=false;grounded=true;deploy=boost=move=jog=lean=pace=0;
  stepClock=0;lastJump=-5;coyote=.1f;charge=100;follow=zoom=area?3.54f:5.15f;
  player.z=bounds().floor(p.xy(),p.z+.65f).z;
  camZ=player.z;safe=player;safeYaw=yaw;mouseIdle=0;touchdown=0;hintLeft=0;
  trans=0;parts.clear();
 }
 void home(bool info=true){
  stampLeft=toastLeft=0;if(race>=0)race=-1;resetCars();place({-3,-11.65f,.04f},0);nav=-1;hasCustom=false;cinema=false;
  if(info)notify("已返回南门   ·   车辆已停好");
 }
 void toPOI(int i){
  if(i<0||i>=int(poi.size()))return;
  if(work.enabled&&poi[i].zone){notify("复原并退出拆建工坊后可进入室内");set(PLAY);return;}
  stampLeft=toastLeft=0;race=-1;auto&q=poi[i];place(q.arrive,q.yaw,q.zone);hasCustom=false;nav=i;
  if(i==4||i==5||i==10)pitch=-.17f;
  set(PLAY);trans=0;cinema=false;notify("已抵达  ·  "+q.label);sound(ARRIVE);
 }
 int nearestCar()const{
  if(zone||flying||on>=0)return -1;
  float d=4.6f;int k=-1;
  for(int i=0;i<fleetSize();i++){
   float a=len(rides[i].p-player);if(a<d){d=a;k=i;}
  }return k;
 }
 int portal()const{
  if(on>=0||flying||work.enabled)return 0;
  if(zone==1){
   if(len(player.xy()-P2(6,-5.4f))<3.6f)return 2;
   if(player.y< -8.7f||len(player.xy()-P2(0,-11.3f))<3)return 3;
  }else if(zone==2){if(player.y< -7.5f||len(player.xy()-P2(60.3f,-10))<3)return 4;}
  else if(abs(player.x)<5.2f&&player.y>389&&player.y<398.8f&&player.z>2.7f&&player.z<7.5f)return 1;
  return 0;
 }
 void door(int v){
  if(v==1)place({0,-10.68f,.1f},0,1);
  if(v==2)place({60.28f,-9.8f,.12f},0,2);
  if(v==3)place({0,393.93f,5.f},PI);
  if(v==4)place({6,-6,.1f},-1.f,1);
  if(v){nav=-1;hasCustom=false;sound(DOOR);notify(v==1?"图书馆  ·  走向右侧书本标记进入阅览室":v==2?"阅览室  ·  沿书架寻找纸雁":v==3?"图书馆  ·  外广场":"返回中庭  ·  靠近南侧出口离馆",3);}
 }
 void jet(bool on0,bool message=true){
  if(!on0){
   if(!flying)return;flying=false;grounded=false;lastJump=-9;velocity.z=min(velocity.z,3.5f);sound(RUSH);
   if(message)notify("背包收起  ·  按 F 可在空中再次点火");
   return;
  }
  if(zone){notify("馆内请步行  ·  在门口按 E 离馆");return;}
  if(on>=0){notify("按 E 下车，再按 F 起飞");return;}
  body.reset();flying=true;velocity.z=max(grounded?9.5f:3.8f,velocity.z);grounded=false;wet=false;
  if(message)notify("飞行模式   空格上升   Ctrl 下降   Shift 加速",3);
  sound(FIRE);lastJump=-9;
 }
 bool openGround(P2 pos,float z,int id)const{
  float r=fleet[id].width+.037f;
  auto &c=stage->outside;
  if(pos.x< -969||pos.x>1308||pos.y< -103||pos.y>667)return false;
  auto f=c.floor(pos,z+.61f);if(abs(f.z-z)>.58f||f.mat==28||c.ceiling(pos,f.z+.25f)-f.z<(fleet[id].clearance+.107f))return false;
  return l2(c.slide(pos,f.z,fleet[id].clearance,r,.197f)-pos)<.0003f;
 }
 bool occupied(P2 q,float z,float radius,int ignore=-1)const{
  if(zone)return false;
  for(int j=0;j<fleetSize();++j){
   if(j==ignore||abs(rides[j].p.z-z)>2.3f)continue;
   P2 u=dir(rides[j].yaw),d=q-rides[j].p.xy();float l=fleet[j].reach;
   if(l2(d-u*clamp(dot(u,d),-l,l))<sq(radius+fleet[j].width))return true;
  }return false;
 }
 M vehiclePose(int id)const{
  auto&r=rides[id];const V axle(0,-.61f,.244f);
  return T(r.p)*Z(-r.yaw)*X(r.slope)*Y(r.roll)*T(axle)*X(r.wheelie)*T(-axle);
 }
 int nearestPlace(P2 from)const{
  float d=1.e15f;int nearest=0;
  for(int i=0;i<PLACE_COUNT;++i){
   const auto &p=places[i];float r=min(l2(from-p.center),l2(from-p.entry));
   if(r<d){nearest=i;d=r;}
  }
  return nearest;
 }
 void guidePage(){
  if(browse<0)browse=nearestPlace(zone?poi[2].p.xy():player.xy());
  set(GUIDE);selected=browse;sound(MENU);
 }
 void mapPage(){set(MAP);selected=zone?11:max(0,dest());sound(MENU);}
 void district(int k){
  k=(k+DISTRICT_COUNT)%DISTRICT_COUNT;
  for(int i=0;i<PLACE_COUNT;i++)if(places[i].area==k){browse=selected=i;sound(MENU);break;}
 }
 bool accessPoint(int index,V &point,float &heading)const{
  if(index<0||index>=PLACE_COUNT)return false;
  auto& pl=places[index];auto& c=stage->outside;
  float best=1.e10f;
  // Prefer paving on the correct side of an entrance, with open headroom, a clear view
  // of the door, space for the follow camera and a walkable circle around the player.
  for(float rad:{0.f,1.8f,3.7f,5.65f,8.2f,11.3f,15.7f,20.f,25.f}){
   if(rad>best+1.f)break;
   int n=rad<=0.f?1:max(10,int(rad*3.f));
   for(int j=0;j<n;j++){
    P2 loc=pl.entry+dir(TAU*j/n)*rad;
    const auto& f=c.floor(loc,99.f);
    if(f.mat==28||f.z>1.08f||f.mat==24||f.mat==25||c.ceiling(loc,f.z+.105f)-f.z<2.21f||
       len(loc-c.slide(loc,f.z,1.94f,.66f))>.005f)continue;
    bool ok=true;
    for(auto&r:rides){
     if(&r-rides>=fleetSize())continue;
     auto& spec=fleet[&r-rides];P2 edge=dir(r.yaw);P2 dist=loc-r.p.xy();
     if(l2(dist-edge*clamp(dot(dist,edge),-spec.reach,spec.reach))<sq(spec.width+.745f)){ok=false;break;}
    }
    if(!ok)continue;
    for(P2 off:{P2(.57f,0),P2(-.57f,0),P2(0,.57f),P2(0,-.57f)}){
     auto nf=c.floor(loc+off,8.f);
     if(nf.mat==28||abs(nf.z-f.z)>.278f){ok=false;break;}
    }
    if(!ok)continue;
    P2 facing=pl.lookAt-loc;
    if(len(facing)<2.f||dot(facing,pl.lookAt-pl.entry)<.7f)continue;
    V origin(loc,f.z+1.47f);
    float clear=c.cast(origin,V(pl.lookAt,2.76f));
    float space=c.cast(origin,origin-V(unit(facing)*4.47f,-.38f));
    float score=rad+(f.mat==22||f.mat==23?3.1f:0.f)+max(0.f,.87f-clear)*22.f+(1-space)*7.8f;
    if(score<best){point=V(loc,f.z);heading=face(facing);best=score;}
   }
  }
  return best<1.e8f;
 }
 void visitPlace(int id,bool track){
  V point;float a=0;if(!accessPoint(id,point,a)){set(PLAY);notify("入口被挡住了，换个地点试试");return;}
  string name=places[id].name;browse=id;race=-1;nav=-1;hasCustom=false;cinema=false;stampLeft=0;
  if(track){
   if(zone)door(3);custom=point+UP*1.63f;customTitle=name;hasCustom=true;set(PLAY);
   notify("跟随蓝色指引  ·  "+name);sound(PING);
  }else{
   place(point,a);set(PLAY);trans=0;pitch=pref.first?.125f:.028f;
   notify("已抵达  ·  "+name);sound(ARRIVE);
  }
 }
 bool playFirst()const{return pref.first&&!body.act;}
 bool canPerform(){
  if(work.enabled){notify("按 N 退出拆建工坊，再使用动作");return false;}
  if(on>=0||flying||!grounded||wet||race>=0){notify("请在自由漫游时下车，在平地上表演");return false;}
  return true;
 }
 V danceMate()const{return player+V(rightward(body.stageYaw)*body.groupSide);}
 void performAction(int id){
  if(id<1||id>NACTS||!canPerform())return;
  if(body.act==id&&!body.stopping){body.cancel();return;}
  velocity={};move=jog=pace=0;body.begin(id,yaw);
  hintLeft=stampLeft=toastLeft=0;pitch=clamp(pitch,-.24f,.08f);
  if(id==2&&pref.crowd&&!zone){
   auto& c=bounds();
   for(int side:{-1,1}){
    body.groupSide=1.72f*side;P2 q=danceMate().xy();auto g=c.floor(q,player.z+.32f);
    if(abs(g.z-player.z)<.067f&&g.mat!=28&&!occupied(q,player.z,.902f)&&
       c.ceiling(q,player.z+.22f)>player.z+2.25f&&len(c.slide(q,player.z,2.046f,.802f)-q)<.018f&&
       c.cast(player+UP,V(q,player.z+1))>.992f){
     P2 path=rightward(body.stageYaw)*float(side);
     for(float v=.31f;v<=3.97f;v+=.31f){
      P2 p=q+path*v;auto ground=c.floor(p,player.z+.56f);
      if(ground.mat==28||abs(ground.z-player.z)>.102f||occupied(p,player.z,.57f)||
         c.ceiling(p,player.z+.2f)<player.z+2.f||len(c.slide(p,player.z,1.91f,.495f)-p)>.015f)break;
      body.approachLength=v;
     }
     if(body.approachLength>.54f)break;
    }
    body.groupSide=0;
   }
  }
  sound(NOTE);
 }
 void ride(int id){
  if(on>=0||id<0||id>=fleetSize())return;auto&r=rides[id];on=id;body.reset();stow();
  player=r.p;facing=yaw=r.yaw;pitch=-.167f;mouseIdle=2;zoom=fleet[id].zoom;follow=zoom;
  velocity={};flying=false;deploy=boost=move=jog=0;grounded=true;camZ=player.z;wet=false;sound(id==2?NOTE:VROOM);
  if(id==EXCAVATOR){pitch=-.23f;work.swivel=0;notify("移动鼠标转动机械臂  ·  左键挥铲  ·  E 下车");}
  else if(race<0)notify(string(rideName[id])+(id==1?"   W 加速   按住 Q 翘头   空格刹车   E 下车":id==2?"   W 蹬车   Shift 冲刺   空格刹车   E 下车":"   W 加速   S 刹车 / 倒车   E 下车"),3.22f);
 }
 void exitRide(){
  if(on<0)return;
  auto&r=rides[on];float gap=fleet[on].width+.685f;
  for(int i=0;i<20;i++){
   P2 side=rightward(r.yaw)*(i%2?-1.f:1.f);P2 p=r.p.xy()+side*(gap+.53f*(i/6))+dir(r.yaw)*float(((i/2)%3)-1)*.73f;
   auto ground=bounds().floor(p,r.p.z+.56f);
   if(ground.mat==28||abs(ground.z-r.p.z)>1.f||bounds().ceiling(p,ground.z+.14f)-ground.z<1.96f)continue;
   P2 q=bounds().slide(p,ground.z,1.8f,.334f);
   if(len(q-p)>.25f||occupied(q,ground.z,.347f))continue;
   player=V(q,ground.z);on=-1;facing=r.yaw;velocity={};grounded=true;camZ=ground.z;zoom=5.15f;follow=4.85f;pitch=-.112f;r.vel=r.wheelie=r.liftRate=r.tapTime=r.roll=0;r.brake=true;body.reset();
   stow();notify("已下车");sound(DOOR);return;
  }
  notify("侧面空间不足，请驶到空旷处下车");
 }
 void call(int i){
  if(zone||flying||!grounded||wet||player.z>5.42f){notify("请在室外平地上叫车");return;}
  if(on==i){notify("已在驾驶这辆车");return;}
  if(on>=0){exitRide();if(on>=0)return;}
  if(i<0||i>=fleetSize())return;P2 f=dir(yaw);float rad=fleet[i].reach+.036f;
  for(int k=0;k<33;k++){
   float d=k==0?0.f:2.7f+(k-1)/8*1.55f;P2 off=dir(yaw+(k-1)*PI*.75f)*d;
   P2 q=player.xy()+off;V pos(q,bounds().floor(q,player.z+.55f).z);
   if(occupied(q,pos.z,fleet[i].width+.1f,i)||occupied(q+f*rad,pos.z,fleet[i].width+.1f,i)||occupied(q-f*rad,pos.z,fleet[i].width+.1f,i))continue;
   if(!openGround(q,pos.z,i)||!openGround(q+f*rad,pos.z,i)||!openGround(q-f*rad,pos.z,i))continue;
   rides[i]=Ride{};rides[i].p=pos;rides[i].yaw=yaw;ride(i);trans=0;return;
  }notify("附近没有足够的空地，换个位置再叫车");
 }
 void interact(){
  if(on>=0){exitRide();return;}
  int d=portal();if(d){door(d);return;}
  int r=nearestCar();if(r>=0){ride(r);return;}
  if(flying)notify("按 F 收起飞行背包");
  else if(zone)notify(zone==1?"靠近书本或出口标记，按 E 进入":"沿过道回到出口，按 E 返回中庭");
  else notify("靠近车辆按 E，或按 1-4 就地叫车");
 }
 int autoTarget()const{
  if(work.enabled)return -1;
  if(zone==2&&!got(11))return 11;
  if(zone)return -1;
  int pick=-1;float minD=1.e9f;
  for(int i=0;i<11;i++)if(!got(i)){
   float d=l2(player.xy()-poi[i].p.xy());if(d<minD){minD=d;pick=i;}
  }
  if(pick<0&&!got(11))pick=2;
  return pick;
 }
 int dest()const{return nav>=0?nav:autoTarget();}
 V currentTarget()const{
  if(race>=0)return runs[race].gates[gate];
  if(hasCustom)return custom;
  int i=dest();
  if(zone==1)return {6,-5.4f,1.56f};
  if(i==11&&zone==0)return {0,393.4f,6.96f};
  if(i==2&&got(2)&&zone==0)return {0,393.4f,6.96f};
  if(i>=0)return poi[i].p+UP;
  return player;
 }
 string location()const{
  if(zone==1)return "图书馆 · 中庭";
  if(zone==2)return "图书馆 · 阅览室";
  if(player.z<5.f){auto&p=places[nearestPlace(player.xy())];if(len(player.xy()-p.entry)<11.7f||len(player.xy()-p.center)<12.f)return p.name;}
  if(player.x>940&&player.y>411&&player.x<1047)return "兰园体育馆";
  if(player.x>920.f|| (player.x>792&&player.y>218&&player.y<382))return "兰园";
  if(player.x>700&&player.y<173)return player.x<789?"校医务室":"师生公寓";
  if(player.x< -700&&player.y<170)return "西区田径场";
  if(player.x< -518)return "西区产学研组团";
  if(player.y>550&&abs(player.x)<42)return "北校门";
  if(player.x>506&&player.x<746&&player.y>529)return "东门（东北）";
  if(player.x>185&&player.x<463&&player.y>279)return "实验教学区";
  if(player.x>455&&player.y<295.f)return "桂园";
  if(player.x>400&&player.y<385.f)return "兰桂溪";
  if(player.x>420)return "临溪教学区";
  if(player.x>202)return player.y>142?"美术与设计学院":"音乐与舞蹈学院";
  if(player.x< -359)return "柳园";
  if(player.x< -189&&player.y<191)return "主体育场";
  if(player.x< -190&&player.y<290)return "体育馆";
  if(player.x<-175&&player.y>=290)return "松园";
  if(abs(player.x)<58&&player.y>=360&&player.y<=482)return "图书馆";
  if(player.x< -65&&player.y>56&&player.y<133)return "行政办公楼";
  if(player.y>=134&&abs(player.x)>47)return player.x<0?"西侧教学区":"东侧教学区";
  if(player.y>104)return "林荫大道";
  if(player.y<19)return "南门";return "南师广场";
 }
 void beginRace(int id){
  if(work.enabled)rebuild(true,false);
  auto&r=runs[id];race=id;gate=0;clock=0;countdown=3.15f;toastLeft=0;stampLeft=0;nav=-1;hasCustom=false;cinema=false;
  place(r.start,r.yaw);set(PLAY);trans=0;
  if(id==1){rides[0]=Ride{};rides[0].p=player;rides[0].yaw=r.yaw;ride(0);}
  if(id==2){player=r.start;camZ=player.z;jet(true,false);velocity={};deploy=1;pitch=-.067f;}
  safe=player;safeYaw=r.yaw;finishBeat=0;sound(NOTE);
 }
 void resetRace(){
  if(race<0)return;
  player=safe;velocity={};camZ=player.z;yaw=facing=safeYaw;
  flying=(race==2);grounded=!flying;pitch=-.119f;charge=100;trans=0;
  if(on>=0){rides[on].p=safe;rides[on].vel=0;rides[on].yaw=yaw;rides[on].steer=rides[on].roll=0;}
  clock+=2;notify("返回上一检查点   +2 秒");sound(NOTE);
 }
 void abortRace(){if(race>=0){race=-1;countdown=0;notify("已退出挑战  ·  自由漫游");}}
 void checkpoint(){
  auto&r=runs[race];V goal=r.gates[gate];
  if(len((player+UP*(race==1?1.24f:1.f))-goal)>(race==2?6.8f:race==1?5.45f:4.5f))return;
  safe=goal-UP*(race==2?1.f:0.f);
  if(race!=2)safe.z=bounds().floor(goal.xy(),goal.z).z;
  burst(goal,22);gate++;targetSplit=1.2f;
  if(gate<int(r.gates.size())){safeYaw=face((r.gates[gate]-goal).xy());sound(PING);}
  else{
   result=race;race=-1;raceFinal=clock;highScore=pref.best[result]==0||pref.best[result]>clock;
   if(highScore){pref.best[result]=clock;dirty=true;}sound(TAKE);set(FINISH);finishBeat=1.3f;
  }
 }
 void burst(V p,int n){
  for(int i=0;i<n;i++){float r=rand01(i+134);parts.push_back({p,V(dir(i*2.41f)*(1.64f+r*2.01f),1.04f+4.14f*rand01(i+31)),.77f+.52f*r,0,i%3?AMBER:MINT,.043f+.046f*r});}
 }
 void collect(){
  if(work.enabled)return;
  for(int i=0;i<int(poi.size());i++){
   auto &q=poi[i];if(zone!=q.zone||l2(q.p.xy()-player.xy())>sq(zone?1.5f:on>=0?4.3f:3.35f)||abs(player.z-q.p.z)>4.36f)continue;
   if(nav==i){nav=-1;if(got(i))notify("已到达目的地  ·  "+q.label);}
   if(got(i))continue;
   pref.mask|=(1<<i);dirty=true;lastStamp=i;stampLeft=3.41f;sound(TAKE);burst(q.p+UP*1.34f,42);
  }
  if(hasCustom&&len(custom-player)<5){hasCustom=false;notify(customTitle=="标记"?"到达自定义地点":"已抵达  ·  "+customTitle);sound(ARRIVE);}
 }



 void stepPlayer(const Input&input,float dt,float axisX,float axisY,bool fast){
  auto &c=bounds();P2 wish=dir(yaw)*axisY+rightward(yaw)*axisX;float mag=len(wish);if(mag>1)wish*=1.f/mag;
  bool up=input.held(SDL_SCANCODE_SPACE),down=input.held(SDL_SCANCODE_LCTRL)||input.held(SDL_SCANCODE_RCTRL)||input.held(SDL_SCANCODE_X);
  float drive=fast&&!empty&&mag>.02f&&flying?1.f:0.f;
  boost=mix(boost,drive,damp(5,dt));deploy=mix(deploy,flying?1.f:0.f,damp(9,dt));
  charge=clamp(charge+dt*(drive? -7.9f:flying?4.8f:18.f),0.f,100.f);if(charge<.06f)empty=true;if(charge>22.5f)empty=false;
  float speed=flying?18.6f+boost*23.45f:wet?1.45f:fast?(zone?4.1f:RUN_SPEED):(zone?INSIDE_SPEED:WALK_SPEED);
  float k=flying?3.6f:grounded?15.6f:6.46f;
  velocity.x=mix(velocity.x,wish.x*speed,damp(k,dt));
  velocity.y=mix(velocity.y,wish.y*speed,damp(k,dt));
  if(flying){
   float verticalWish=float(up)-float(down);
   float climb=verticalWish*(fast?22.f:11.85f);
   if(!up&&!down&&axisY>.05f){
    float guide=sstep(.175f,.71f,abs(pitch))*copysignf(1.f,pitch);
    climb+=axisY*guide*speed*.659f;
    if(race==2&&abs(pitch)<.39f){
     V dst=runs[2].gates[gate]-(player+UP);
     float aligned=sstep(.448f,.925f,dot(dir(yaw),unit(dst.xy())));
     float rate=clamp(dst.z*speed/max(13.f,len(dst.xy())*.73f),-17.f,17.f);
     climb=mix(climb,rate,aligned*(1-sstep(.17f,.381f,abs(pitch))));
    }
   }
   velocity.z=mix(velocity.z,climb,damp(5.22f,dt));
  }else velocity.z=max(-24.f,velocity.z-17.8f*dt);
  P2 old=player.xy(),newP=old+velocity.xy()*dt;
  if(zone==1){newP.x=clamp(newP.x,-13.6f,13.6f);newP.y=clamp(newP.y,-12.1f,13.2f);}
  else if(zone==2){newP.x=clamp(newP.x,51.27f,66.3f);newP.y=clamp(newP.y,-17.77f,17.14f);}
  else {newP.x=clamp(newP.x,-976.f,1301.f);newP.y=clamp(newP.y,-109.f,666.f);}
  float step=grounded?.371f:.092f;
  newP=c.slide(newP,player.z,1.81f,.303f,step);
  if(!zone)for(int i=0;i<fleetSize();i++){
   const auto&r=rides[i];
   if(abs(r.p.z-player.z)>2.03f)continue;
   V target=r.p;
   P2 face0=dir(r.yaw);float half=fleet[i].reach;
   P2 d=newP-target.xy();P2 axis=target.xy()+face0*clamp(dot(d,face0),-half,half);
   P2 off=newP-axis;float w=fleet[i].width+.303f;
   if(len(off)<w)newP=axis+unit(off)*w;
  }
  V newPos=V(newP,player.z);
  auto foot=c.floor(newP,player.z+step);
  float roof=c.ceiling(newP,player.z+1.758f);
  if(roof-foot.z<1.802f&&roof-player.z<1.818f){newPos.x=player.x;newPos.y=player.y;foot=c.floor(old,player.z+.1f);}
  if(len(newP-old)>1.02f){newPos=player;foot=c.floor(old,player.z+.1f);}
  float drop=velocity.z;bool was=grounded;newPos.z+=velocity.z*dt;
  if(velocity.z>0&&newPos.z+1.79f>roof){
   newPos.z=max(player.z,roof-1.81f);velocity.z=0;
  }
  float cap=zone?2.03f:184.f;
  if(newPos.z>cap){newPos.z=cap;velocity.z=min(0.f,velocity.z);}
  wet=false;
  if(newPos.z<=foot.z+(was&&velocity.z<=0?.16f:0)){
   newPos.z=foot.z;velocity.z=0;
   if(flying&&down&&race!=2){flying=false;deploy*=.88f;notify("着陆  ·  按 F 再次起飞",1.55f);}
   if(flying){newPos.z+=.10f;velocity.z=.5f;}
   grounded=!flying;
   if(!was&&grounded&&drop< -1.33f){touchdown=min(.27f,-drop*.012f);sound(LAND);}
   wet=foot.mat==28&&!zone;
  }else grounded=false;
  fieldMat=foot.mat;
  auto dp=(newPos-player).xy();
  if(l2(velocity.xy())>1&&dot(dp,velocity.xy())<.1f*l2(velocity.xy())*dt){velocity.x*=.77f;velocity.y*=.77f;}
  player=newPos;float moved=len(dp);distance+=moved;
  pace=mix(pace,min(moved/dt,50.f),damp(12,dt));
  if(flying){flyingTime+=dt;grounded=false;}
  float lastFacing=facing;
  // Side steps and backpedalling must not rotate a held tool away from the reticle.
  if(mag>.1f||(pref.first&&!body.act)||flying||equipped()){
   float next=(equipped()||pref.first||flying||mag<.01f)?yaw:face(wish);
   facing=turn(facing,next,damp(18,dt));
  }
  body.turning=mix(body.turning,clamp(remainderf(facing-lastFacing,TAU)/dt*.18f,-1.f,1.f),damp(8,dt));
  lean=mix(lean,axisX,damp(6,dt));groundedFor=grounded?groundedFor+dt:0;
  coyote=grounded?.118f:max(0.f,coyote-dt);
  move=mix(move,grounded?sstep(.047f,1.17f,pace):0.f,damp(18,dt));
  jog=mix(jog,grounded?sstep(1.97f,4.78f,pace):0.f,damp(17,dt));
  float prev=stepClock;
  if(grounded)stepClock+=min(moved,dt*(speed+4.97f))*TAU/cycleMeters(jog);
  if(grounded&&move>.22f&&int(prev/PI)!=int(stepClock/PI))sound(STEP);
  if(stepClock>TAU*16.f)stepClock-=TAU*16.f;
  body.air=mix(body.air,!grounded&&!flying?1.f:0.f,damp(15,dt));body.landing=touchdown;
  for(int k:{0,1}){
   auto ankle=locomotionFoot(stepClock,k?1:-1,jog,move);
   P2 under=player.xy()+dir(facing)*ankle.y+rightward(facing)*ankle.x;
   float diff=grounded?c.floor(under,player.z+.378f).z-player.z:0;
   body.ground[k]=mix(body.ground[k],clamp(diff,-.235f,.306f),damp(25,dt));
  }
  if(!zone&&grounded&&!wet&&groundedFor>.45f&&race<0){safe=player;safeYaw=yaw;}
 }
 void stepVehicle(const Input&input,float dt,float x,float y,bool fast){
  auto&c=bounds();int i=on;Ride&r=rides[i];bool cart=i==0;const auto&m=fleet[i];
  bool stop=input.held(SDL_SCANCODE_SPACE);r.brake=stop||(r.vel>1.f&&y<-.02f);
  float speed=abs(r.vel),acc=m.acceleration,maxSpeed=m.vmax;
  if(fast&&!stop){maxSpeed+=m.extra;acc*=1.18f;}
  float rate=(abs(y)>.01f?(y*r.vel<0?16.f:acc):(i==2?.565f:1.85f)+speed*.075f);
  r.vel=approach(r.vel,stop?0.f:y*(y>0?maxSpeed:i==2?1.53f:5.92f),dt*(stop?25.f:rate));
  r.steer=mix(r.steer,x*m.steer*(1-.65f*r.wheelie)/(1+speed*(cart?.105f:i==3?.082f:.182f)),damp(7.52f,dt));
  float yawDot=clamp(r.vel*m.ratio*tanf(r.steer),-1.67f,1.67f);
  if(stop)yawDot*=1.25f;
  if(i==EXCAVATOR)yawDot=stop?0.f:x*(1.31f-.47f*sat(speed/m.vmax));
  float newYaw=r.yaw+yawDot*dt;
  P2 h=dir(newYaw);float reach=m.reach,w=m.width;
  P2 q=r.p.xy()+h*(r.vel*dt),want=q;
  bool splash=false,blocked=false;
  float nextSlope=0;
  for(int j:{1,-1,0}){
   P2 pt=q+h*(reach*j);
   P2 b=c.slide(pt,r.p.z,m.clearance+.5f*r.wheelie,w,.219f);
   auto g=c.floor(b,r.p.z+.48f);
   if(g.mat==28||g.z<r.p.z-.88f){splash=g.mat==28;blocked=true;break;}
   if(c.ceiling(b,r.p.z+.39f)<r.p.z+(m.clearance+.5f*r.wheelie)){blocked=true;break;}
   for(int n=0;n<fleetSize();n++)if(n!=i&&abs(r.p.z-rides[n].p.z)<2.3f){
    auto&other=rides[n];P2 od=dir(other.yaw);float al=fleet[n].reach;
    P2 prevPos=other.p.xy()+od*clamp(dot(b-other.p.xy(),od),-al,al);
    auto v=b-prevPos;float gap=w+fleet[n].width;
    if(l2(v)<sq(gap))b=prevPos+unit(v)*gap;
   }
   q+=b-pt;
   if(j)nextSlope+=(g.z-r.p.z)*j/(2*reach);
  }
  if(q.x<-972||q.x>1301||q.y<-107||q.y>664)blocked=true;
  float diff=len(q-want);
  if(blocked||diff>.051f){
   if(abs(r.vel)>3&&knock<=0){sound(BUMP);knock=.6f;touchdown=.085f;}
   if(splash&&speed>3)notify("前方是水面，沿路面或桥梁通行");
   r.vel*=blocked?0.f:.28f;
   if(blocked||diff>.36f){q=r.p.xy();newYaw=r.yaw;}
  }
  auto floor=c.floor(q,r.p.z+.352f);if(floor.mat==28||floor.z<r.p.z-.85f){q=r.p.xy();floor=c.floor(q,r.p.z+.31f);r.vel=0;}
  r.p=V(q,floor.z+.011f);fieldMat=floor.mat;
  r.spin=remainderf(r.spin-r.vel*dt/m.wheel,TAU);
  if(i==2&&y>.005f&&!stop)r.crank=remainderf(r.crank-dt*min(12.8f,max(0.f,r.vel)*1.54f),TAU);
  if(i==1){
   r.tapTime=max(0.f,r.tapTime-dt);
   bool lifting=(input.held(SDL_SCANCODE_Q)||r.tapTime>0)&&r.vel>1.7f&&y>=0&&!r.brake&&!blocked&&diff<.05f&&
               c.ceiling(q,r.p.z+.26f)-r.p.z>2.43f&&abs(nextSlope)<.27f;
   float angle=lifting?sstep(1.7f,5.8f,r.vel)*(.627f+.062f*sat(r.vel/19.f))*(1.f-.61f*abs(x)):0.f;
   float spring=lifting?9.67f:r.brake||blocked?16.8f:10.55f;
   r.liftRate+=((angle-r.wheelie)*sq(spring)-r.liftRate*spring*1.58f)*dt;
   r.wheelie+=r.liftRate*dt;
   if(r.wheelie<0){r.wheelie=r.liftRate=0;}
   if(r.wheelie>.755f){r.wheelie=.755f;r.liftRate=0;}
   if(r.brake||blocked)r.tapTime=0;
  }
  r.roll=mix(r.roll,m.tilt*(1-r.wheelie)*yawDot*min(1.f,speed*.138f),damp(5.47f,dt));
  r.slope=mix(r.slope,clamp(atanf(nextSlope),-.27f,.27f),damp(10.f,dt));
  if(i==EXCAVATOR||pref.first||mouseIdle<1.15f)yaw+=remainderf(newYaw-r.yaw,TAU);
  r.yaw=newYaw;
  if(i==EXCAVATOR){
   for(int j=0;j<2;j++)work.track[j]=pmod(work.track[j]+dt*(r.vel+(j?-1:1)*yawDot*.80f),32.f);
  }
  if(i!=EXCAVATOR&&mouseIdle>1.08f&&speed>.42f){
   yaw=turn(yaw,newYaw,damp(pref.first?2.2f:4.16f,dt));
   pitch=mix(pitch,pref.first?-.176f:cart?-.221f:-.185f,damp(1.44f,dt));
  }
  if(i!=EXCAVATOR&&pref.first)yaw=newYaw+clamp(remainderf(yaw-newYaw,TAU),-1.63f,1.63f);
  player=r.p;facing=r.yaw;velocity=V(h*r.vel,0);
  drivingTime+=dt;rev=mix(rev,abs(y),damp(4,dt));
  pace=abs(r.vel);distance+=pace*dt;boost=deploy=jog=move=0;
 }
 void simulate(const Input&in,float dt){
  wall+=dt;enter+=dt;
  if(state==TITLE){time+=dt*.63f;return;}
  if(state==OPENING){time+=dt;if(enter>=2.76f){set(PLAY);hintLeft=13.5f;trans=1;}return;}
  if(state!=PLAY)return;
  time+=dt;stepWorks(dt);trans=sat(trans+dt*3.68f);mouseIdle+=dt;
  for(float* p:{&knock,&hintLeft,&stampLeft,&toastLeft,&targetSplit,&finishBeat})*p=max(0.f,*p-dt);
  touchdown=mix(touchdown,0.f,damp(9.7f,dt));
  for(auto&p:parts){p.p+=p.v*dt;p.v.z-=dt*6.5f;p.age+=dt;}
  parts.erase(remove_if(parts.begin(),parts.end(),[](auto&p){return p.age>=p.span;}),parts.end());
  if(race>=0&&countdown>0){
   float n=countdown;countdown-=dt;if(ceilf(n)!=ceilf(countdown))sound(countdown<=0?TAKE:NOTE);
   return;
  }
  if(race>=0)clock+=dt;
  float y=float(in.held(SDL_SCANCODE_W)||in.held(SDL_SCANCODE_UP))-float(in.held(SDL_SCANCODE_S)||in.held(SDL_SCANCODE_DOWN));
  float x=float(in.held(SDL_SCANCODE_D)||in.held(SDL_SCANCODE_RIGHT))-float(in.held(SDL_SCANCODE_A)||in.held(SDL_SCANCODE_LEFT));
  if(nudgeLeft>0.f){
   if(!x)x=nudge.x;
   if(!y)y=nudge.y;
   nudgeLeft-=dt;
  }
  x=clamp(x+in.pad.x,-1.f,1.f);y=clamp(y+in.pad.y+(on>=0?in.accel-in.slow:0),-1.f,1.f);
  bool fast=in.held(SDL_SCANCODE_LSHIFT)||in.held(SDL_SCANCODE_RSHIFT);
  if(body.act&&(abs(x)+abs(y)>.15f||!grounded||flying))body.cancel();
  body.update(dt);
  if(on<0)stepPlayer(in,dt,x,y,fast);else stepVehicle(in,dt,x,y,fast);
  if(race>=0)checkpoint();else collect();
  camZ=mix(camZ,player.z,damp(flying?25.f:grounded?18.f:26.f,dt));
  camZ=clamp(camZ,player.z-.48f,player.z+.43f);
 }
 void playKey(SDL_Scancode k){
  int digit=numberKey(k);
  if(digit>=0){
   if(digit>=NUMBER_RIDES)performAction(digit-NUMBER_RIDES+1);
   else if(race<0)call(digit);else notify("挑战中按 T 可退出");
   return;
  }
  switch(k){
   case SDL_SCANCODE_N:panel();break;
   case SDL_SCANCODE_G:workshopChoice(0);break;
   case SDL_SCANCODE_Y:workshopChoice(1);break;
   case SDL_SCANCODE_U:workshopChoice(2);break;
   case SDL_SCANCODE_BACKSPACE:if(work.enabled)rebuild();else notify("校园完好   ·   N 拆建工坊");break;
   case SDL_SCANCODE_Q:
    if(digging()){yaw=rides[on].yaw;pitch=-.22f;break;}
    if(equipped()){if(work.tool==PACK)triggerTags();break;}
    if(on==1){rides[1].tapTime=.41f;if(rides[1].vel<1.71f)notify("按住 W 加速，同时按住 Q 翘头",1.25f);}
    else notify("按 2 骑上电动踏板车，行驶中按住 Q 翘头",1.75f);
    break;
   case SDL_SCANCODE_Z:
    if(canPerform()){open(ACTIONS);selected=max(0,body.act-1);}
    break;
   case SDL_SCANCODE_HOME:home();break;
   case SDL_SCANCODE_ESCAPE:if(cinema){cinema=false;notify("已退出拍照模式");}else{set(PAUSE);sound(MENU);}break;
   case SDL_SCANCODE_V:case SDL_SCANCODE_C:
    if(body.act){body.cancel(true);if(pref.first){notify("返回第一人称",1.25f);break;}}
    pref.first=!pref.first;follow=zoom;dirty=true;
    if(pref.first){pitch=equipped()?pitch:on<0?-.075f:-.18f;yaw=on<0||digging()?yaw:facing;}
    else if(!equipped())pitch=on<0?-.106f:-.194f;
    notify(cameraName[pref.first],1.25f);sound(NOTE);break;
   case SDL_SCANCODE_SPACE:
    body.cancel();if(on<0&&!flying&&!(race>=0&&countdown>0)){
     if(race<0&&!zone&&!grounded&&time-lastJump<.44f){jet(true);}
     else if(coyote>.001f||grounded){velocity.z=6.22f;grounded=false;lastJump=time;coyote=0;sound(RUSH);}
     else lastJump=time;
    }break;
   case SDL_SCANCODE_F:case SDL_SCANCODE_J:
    if(race<0)jet(!flying);else notify(race==2?"空格上升   Ctrl 下降   Shift 加速":"挑战中按 T 可退出");break;
   case SDL_SCANCODE_E:
    if(race<0)interact();else notify("挑战中按 T 可退出");break;
   case SDL_SCANCODE_R:
    if(race>=0)resetRace();
    else if(zone)door(zone==1?1:2);
    else if(on>=0){int vehicle=on;auto point=rides[on].p;float a=rides[on].yaw;place(point,a);rides[vehicle].vel=0;call(vehicle);notify("载具已复位");}
    else{place(safe,safeYaw);notify("已返回上次落脚点");}
    break;
   case SDL_SCANCODE_M:if(race<0){open(MAP);selected=zone?11:max(0,dest());}else notify("挑战中按 T 可退出");break;
   case SDL_SCANCODE_TAB:
    if(race<0&&!zone){nav=nav>=10?-1:nav+1;hasCustom=false;notify(nav<0?"自动指向附近纸雁":"目的地  ·  "+poi[nav].label,1.38f);}break;
   case SDL_SCANCODE_T:if(work.enabled){notify("请先在拆建工坊中复原并退出");break;}if(race>=0)abortRace();else open(TRIALS);break;
   case SDL_SCANCODE_F1:case SDL_SCANCODE_H:open(HELP);break;
   case SDL_SCANCODE_L:pref.phase=(pref.phase+1)%4;dirty=true;notify(string("天色  ·  ")+phases[pref.phase],1.6f);sound(NOTE);break;
   case SDL_SCANCODE_P:cinema=!cinema;notify(cinema?"F12 保存照片，P 恢复界面":"已恢复界面");break;
   case SDL_SCANCODE_F12:shoot=true;break;
   case SDL_SCANCODE_B:pref.bgm=!pref.bgm;dirty=true;notify(pref.bgm?"背景音乐已开":"背景音乐已关");break;
   case SDL_SCANCODE_K:muted=!muted;notify(muted?"已静音":"声音已恢复");break;
   case SDL_SCANCODE_F3:showFPS=!showFPS;break;
   default:break;
  }
 }
 void steerCamera(const Input&input,float dt){
  if(state!=PLAY)return;
  if(input.dx!=0||input.dy!=0||l2(input.aim)>.028f)mouseIdle=0;
  yaw+=input.dx*pref.sens+input.aim.x*dt*2.85f;
  float lo=pref.first?-1.456f:-1.365f;
  pitch=clamp(pitch-input.dy*pref.sens-input.aim.y*dt*2.12f,lo,pref.first?1.451f:1.11f);
  zoom=clamp(zoom-input.wheel*.51f,2.1f,zone?5.4f:11.7f);
 }
 bool titleWorld()const{return state==TITLE||((state==HELP||state==SETTINGS||state==TRIALS)&&returnPage==TITLE);}
 FrameState camera(float dt){
  FrameState view;view.quality=pref.quality;view.time=time;view.phase=pref.phase;view.zone=zone;view.boost=boost;
  view.seat=on;view.velocity=velocity;view.crowds=pref.crowd&&!work.enabled;view.focus=player+UP*1.1f;view.activeLight=flying?.73f:on>=0?1.24f:.48f;view.fade=.31f+.69f*sstep(0.f,1.f,trans);
  Camera& c=view.cam;
  float w=wall*.104f;
  if(titleWorld()||state==OPENING){
   view.zone=0;view.crowds=pref.crowd&&!work.enabled;view.phase=0;
   float t=state==OPENING?sat(enter/2.76f):0.f;
   float a=sstep(0,.73f,t),b=sstep(.5f,1,t);
   V pos={-741+140*sinf(w),-1430+71*cosf(w),1256+70*sinf(w*.8f)};
   V fix={-288-40*cosf(w),254,15};
   float pageTime=state==OPENING?max(wall,enter*6.15f):wall;
   float reading=sstep(.91f,3.84f,pageTime);
   pos=lerp({-72,-1428,1920},pos,reading);fix=lerp({314,236,27},fix,reading);
   V top={-8,-108,33},gate={-2.3f,14,7.7f};
   V pc=pref.first?player+V(0,.078f,1.656f):player+UP*1.293f-look(0,-.09f)*zoom;
   c.eye=lerp(lerp(pos,top,a),pc,b);
   c.fw=unit(lerp(lerp(unit(fix-pos),unit(gate-top),a),look(0,-.09f),b));
   c.fov=mix(65.f,76.f,a);c.near=mix(1.4f,.085f,sstep(.38f,.68f,t));
   view.book=t<.584f;view.focus=view.book?V(211,216,0):player+UP;view.time=view.book?4.68f+1.17f*a:time;
   view.exposure=view.book?.878f:1.f;
   if(view.book){
    view.turn=sat((pageTime-.89f)/2.53f);
    view.grow=mix(-.16f,1.58f,sstep(2.818f,4.42f,pageTime));
    view.time=mix(.06f,4.68f,sstep(.05f,4.11f,pageTime))+1.17f*a;
   }
   view.fade=1;
   return view;
  }
  V base={player.xy(),camZ};
  float lift=on==1?rides[on].wheelie:0.f;
  if(playFirst()){
   float bob=move*(.015f+.009f*jog)*-cosf(stepClock*2-.4f);
   if(on<0)c.eye=base+UP*(1.656f+bob-touchdown*.48f)+V(dir(yaw)*.079f+rightward(yaw)*(-.012f*sinf(stepClock)*move));
   else{
    V eyes[]={V(-.306f,.032f,1.624f),V(0,-.241f+.371f*lift,1.543f+.341f*lift),V(0,-.209f,1.547f),V(-.354f,-.302f,1.218f),V(-.536f,.187f,2.338f)};
    c.eye=(digging()?turntable():vehiclePose(on))*eyes[on]+(base-player);
   }
   c.fw=look(digging()?rides[on].yaw+work.swivel:yaw,pitch+lift*.127f);c.fov=(on==2?104.f:on>=0?94.f:86.f)+boost*11.f+jog*2; c.near=.048f;
   c.up=unit(UP+V(rightward(yaw)*(on<0?-.028f*lean*deploy:rides[on].roll*.54f)));
   return view;
  }
  float z=digging()?2.02f:on==0?1.64f:on==1?1.34f+lift*.38f:on==3?1.04f:1.21f;V target=base+UP*(z-touchdown+.189f*deploy);
  if(!zone&&grounded&&on<0)target.z+=.083f;
  c.fw=look(yaw+lift*.735f*sstep(.24f,1.16f,mouseIdle),pitch);float arm=zoom+.16f*jog+.9f*boost+(on>=0?pace*.046f:.0f);
  if(flying)arm+=.693f;
  if(equipped()){
   target+=V(rightward(yaw)*.655f,.295f);arm=min(arm,3.74f);
   V head=base+UP*1.54f;float space=bounds().cast(head,target);
   target=lerp(head,target,max(0.f,space-.035f));
  }
  if(digging()){
   // A three-quarter follow view shows the linkage and the driver together.
   float swivelYaw=rides[on].yaw+work.swivel;
   V lead=V(dir(swivelYaw)*1.27f,-.17f);
   target+=lead*sat(bounds().cast(target,target+lead)-.03f);
   c.fw=look(yaw-.554f,clamp(pitch-.055f,-1.4f,.94f));
   arm=clamp(arm,5.8f,11.7f);
  }
  if(body.act){
   float a=body.alpha();
   bool leap=body.act==6,duet=body.groupSide!=0&&pref.crowd;
   target=lerp(target,base+UP*(leap?1.223f:1.011f)+V(rightward(body.stageYaw)*(duet?.5f*body.groupSide:0.f)),a);
   float stageZoom=(leap?4.977f:duet?4.721f:4.195f)+.672f*(zoom-(zone?3.54f:5.15f));
   arm=mix(arm,clamp(stageZoom,2.28f,8.93f),a);
  }
  V ideal=target-c.fw*arm;auto &b=bounds();
  float shorten=1.f;
  for(V border:{V{},V(rightward(yaw)*.169f),V(rightward(yaw)*-.169f),V(0,0,.176f),V(0,0,-.177f)})
   shorten=min(shorten,b.cast(target+border,ideal+border));
  float safeLength=shorten>=1.f?arm:max(.197f,arm*shorten-.246f);
  follow=min(safeLength,mix(follow,safeLength,damp(8,dt)));
  c.eye=target-c.fw*follow;c.near=.078f;
  c.fov=mix(76.6f,60.5f,body.alpha())+jog*.99f+8.62f*boost+(on>=0?sat(pace/20.f)*6.f:0.f);
  c.up=unit(UP+V(rightward(yaw)*(.064f*lean*deploy+(on<0?0.f:rides[on].roll*.25f))));
  return view;
 }



 #include "workshop_draw.hpp"
 void drawWorld(Renderer&rr,FrameState view,int w,int h){
  rr.dynamic.clear();Forms root(rr.dynamic);
  bool show=!titleWorld()&&!view.book;
  if(show){
   int jacket=pref.suit==0?RED:pref.suit==1?JADE:INDIGO;
   auto person=[&](Forms obj,float st){
    if(!playFirst()&&follow<.806f)return;
    obj.hero(time,stepClock,jog,move,deploy,sat(velocity.z*.077f),boost,body.air,on,st,playFirst(),jacket,body,on==1?rides[1].wheelie:0,on==2?rides[2].crank:0,equipped()?work.tool:FREE_HANDS,pitch);
   };
   if(!zone)for(int i=0;i<fleetSize();i++){
    const auto&r=rides[i];if(l2(r.p-view.cam.eye)>sq(350.f))continue;
    if(on!=i){
     V viewLine=view.focus-view.cam.eye;
     V rel=r.p+UP*(fleet[i].clearance*.48f)-view.cam.eye;
     float k=dot(rel,viewLine)/max(.01f,l2(viewLine));
     if(k<.965f&&len(rel-viewLine*sat(k))<(i==0||i==3?1.39f:.712f))continue;
    }
    auto obj=root.local(vehiclePose(i));
    bool lamps=pref.phase>0&&on==i;
    if(i==0)obj.shuttle(r.spin,r.steer,r.brake&&on==0,lamps);
    else if(i==1)obj.scooter(r.spin,r.steer,r.brake&&on==1,lamps);
    else if(i==2)obj.trailBike(r.spin,r.steer,r.crank,r.brake&&on==2,lamps);
    else if(i==3)obj.roadster(r.spin,r.steer,r.brake&&on==3,lamps);
    else obj.digger(work,time,lamps,cab());
    if(on==i){
     if(digging())person(obj.local(Z(-work.swivel)*T(-.23f,.15f,.706f)),0);
     else person(obj,r.steer);
    }
   }
   if(on<0){
    float facingDraw=body.act?turn(facing,body.stageYaw,body.alpha()):facing;
    person(root.local(T(player)*Z(-facingDraw)*Y(.125f*lean*deploy)),0);
    if(body.act==2&&body.groupSide!=0&&pref.crowd){
     BodyMotion friendPose;friendPose.act=2;friendPose.age=max(0.f,body.age-.081f);
     float side=body.groupSide>0?1.f:-1.f;
     float duration=clamp(body.approachLength/4.38f,.41f,.924f);
     float u=sat(body.age/duration),join=sstep(.5f,1.f,u);
     float traveled=body.approachLength*(1-sq(1-u)*(.77f*u+1));
     V mate=danceMate()+V(rightward(body.stageYaw)*(side*(body.approachLength-traveled)));
     float run=sstep(1.9f,4.7f,body.approachLength/duration);
     float ph=traveled*TAU/cycleMeters(run);
     friendPose.weight=join*body.alpha();
     float mateYaw=body.stageYaw-side*PI*.5f*(1-join);
     auto friendObj=root.local(T(mate)*Z(-mateYaw));
     friendObj.hero(time+.81f,ph,run*(1-join),1-join,0,0,0,0,-1,0,false,jacket==INDIGO?JADE:INDIGO,friendPose);
    }
   }
   if(work.enabled&&!zone)drawWorkshop(root,view);
   if(!cinema&&race<0&&!work.enabled){
    for(int i=0;i<int(poi.size());i++){
     auto&q=poi[i];if(zone!=q.zone||(got(i)&&nav!=i)||l2(q.p-player)>sq(177.f))continue;
     float ph=time*2.42f+i*1.421f;
     auto obj=root.local(T(q.p+UP*.041f)*S(zone?.66f:1.f));
     obj.tire({},UP,1.06f,1.014f,.023f,AMBER,42);
     obj.tire({0,0,.007f},UP,.934f,.924f,.018f,WARM,42);
     auto a=obj.local(T(0,0,1.55f+.142f*sinf(ph))*Z(ph*.557f)*Y(.125f*sinf(ph*.78f))*X(.22f));
     a.plane({},AMBER,.69f);
     for(int j=0;j<8;j++){
      float t=ph*.36f+j*1.58f,p=fmodf((j+1)*.712f+ph*.128f,1.f);
      float l=(.014f+.018f*(j%3))*sinf(p*PI);
      obj.local(T(V(dir(t)*(.77f-.18f*p),p*2.26f))*Z(t)*X(t*1.5f)).box({},{l,l,l*1.36f},j%2?WARM:AMBER);
     }
    }
    auto entry=[&](V p,bool out){
     if(l2(p-player)>sq(76.f)||l2(p.xy()-player.xy())<sq(2.3f))return;
     auto a=root.local(T(p));a.tire({0,0,.049f},UP,1.442f,1.368f,.026f,MINT,38);
     float t=1.93f+.122f*cosf(time*3);
     auto b=a.local(T(0,0,t)*Z(-yaw));
     if(!out){
      for(int s:{1,-1}){
       auto leaf=b.local(Y(-s*.29f));
       leaf.box({s*.185f,0,0},{.374f,.065f,.49f},MINT);
       leaf.box({s*.18f,0,.025f},{.323f,.083f,.423f},CREAM);
       for(int j=0;j<3;j++)leaf.box({s*.171f,-.047f,.119f-.07f*j},{.208f,.008f,.019f},TEAL);
      }
     }else{
      b.box({-.253f,0,0},{.064f,.06f,.528f},MINT);
      for(int s:{-1,1}){
       b.box({-.133f,0,s*.255f},{.264f,.06f,.06f},MINT);
       b.rod({.31f,0,0},{.163f,0,s*.145f},.036f,MINT);
      }
      b.box({.118f,0,0},{.42f,.05f,.047f},MINT);
     }
    };
    if(zone==0)entry({0,393.38f,stage->outside.floor({0,393.38f},6.f).z},false);
    if(zone==1){entry({0,-11.23f,.01f},true);entry({6,-5.4f,.01f},false);}
    if(zone==2)entry({60.28f,-10.f,.01f},true);
   }
   if(race>=0){
    auto&r=runs[race];
    for(int i=gate;i<min(gate+4,int(r.gates.size()));i++){
     V p=r.gates[i];V prev=i?r.gates[i-1]:r.start;V next=i+1<int(r.gates.size())?r.gates[i+1]:p+(p-prev);
     float radius=race==2?6.8f:race==1?5.45f:4.5f;
     float a=face((next-prev).xy());auto obj=root.local(T(p)*Z(-a));
     if(i==gate){
      obj.ring({},radius,.233f,AMBER,80);
      obj.ring({},radius+.25f,.046f,WARM,80);
      auto spin=obj.local(Y(-time*.52f));
      for(int j=0;j<12;j++)spin.local(Y(TAU*j/12)).box({radius+.33f,0,0},{.25f,.139f,j%3?.056f:.199f},AMBER);
      obj.local(T(0,0,radius+.78f+.18f*cosf(time*3))*X(-1.86f)).plane({},AMBER,.7f);
     }else if(i==gate+1)obj.ring({},radius,.104f,MINT);
     else obj.ring({},radius,.054f,SKYBLUE);
     for(int k=0;k<2;k++){
      auto sign=obj.local(T(0,-.297f,-min(.814f,radius*.364f)+.21f*k));
      for(int side:{-1,1})sign.rod({0,0,0},{side*.46f,0,-.169f},.044f,i==gate?AMBER:MINT);
     }
    }
   }
   for(auto&p:parts){
    float u=p.age/p.span;
    root.local(T(p.p)*Z(10*p.age)*Y(4*p.age)).box({},V(.9f,.247f,1.64f)*(p.radius*(1-u*u)),p.paint);
   }
  }
  if(work.enabled&&work.shake>0&&state==PLAY){
   float k=work.shake*(playFirst()?.091f:.14f);
   view.cam.eye+=view.cam.right()*(k*sinf(time*95.f))+UP*(k*cosf(time*76.f));
  }
  rr.draw(view,w,h);
 }
 void start(){
  if(work.enabled)rebuild(true,false);
  home(false);set(OPENING);trans=1;sound(ARRIVE);toastLeft=stampLeft=0;seen=true;
 }
 void skip(){set(PLAY);trans=1;hintLeft=13.5f;}
 void backToTitle(){if(work.enabled)rebuild(true,false);home(false);set(TITLE);trans=1;toastLeft=stampLeft=0;}
 void advance(const Input&input,float dt){
  steerCamera(input,dt);
  if(state==PLAY)playTools(input,dt);
  if(state==PLAY&&(race<0||countdown<=0)){
   auto pulse=[&](SDL_Scancode a,SDL_Scancode b){return float(input.tap(a)||input.tap(b));};
   P2 d={pulse(SDL_SCANCODE_D,SDL_SCANCODE_RIGHT)-pulse(SDL_SCANCODE_A,SDL_SCANCODE_LEFT),
         pulse(SDL_SCANCODE_W,SDL_SCANCODE_UP)-pulse(SDL_SCANCODE_S,SDL_SCANCODE_DOWN)};
   if(l2(d)>0){nudge=d;nudgeLeft=on>=0||flying?.055f:.075f;}
  }
  int n=clamp(int(ceilf(dt*(flying?205.f:on>=0?151.f:105.f))),1,24);
  for(int i=0;i<n;i++)simulate(input,dt/n);
 }
};

