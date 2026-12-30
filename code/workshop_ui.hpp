// Interface for the reversible model workshop, included inside Desk.
 void workshopIcon(P2 origin,int id,Tint main,Tint bright,float time,float scale=1.f){
  auto p=[&](float x,float y){return origin+P2(x,y)*scale;};
  auto bar=[&](float x,float y,float a,float b,float r,Tint col){line(p(x,y),p(a,b),r*scale,col);};
  auto box0=[&](float x,float y,float w,float h,float r,Tint col){auto q=p(x,y);shape({q.x,q.y,w*scale,h*scale},r*scale,col);};
  auto dot0=[&](float x,float y,float r,Tint col){circle(p(x,y),r*scale,col);};
  if(id==0){
   box0(-67,21,98,26,13,main);box0(-61,26,86,16,8,dark);
   for(int j=0;j<5;j++)dot0(-51+j*16.4f,34,4.9f,bright);
   box0(-63,-8,82,24,6,bright);box0(-32,-42,41,42,6,bright);
   box0(-25,-35,27,23,3,dark);
   for(int j=0;j<3;j++)box0(-56+j*7,-2,3,10,1.5f,dark);
   float v=4.8f*sinf(time*2.5f);
   bar(12,3,45,-49+v,11,main);bar(44,-48+v,62,-4+v,7.9f,bright);
   bar(15,-15,34,-39+v,3,bright);
   dot0(45,-49+v,6.8f,main);dot0(45,-49+v,3,dark);
   tri(p(65,-9+v),p(72,17+v),p(34,16+v),main);bar(40,17+v,70,17+v,5,bright);
  }else if(id==1){
   bar(-41,21,43,-23,29,main);
   bar(-39,11,-26,34,7,bright);bar(23,-26,37,-1,7,bright);
   bar(36,-35,50,-8,18,bright);
   bar(-57,17,-39,46,14,bright);
   bar(-15,15,-6,36,13,main);bar(9,4,17,23,9,main);
   bar(-19,-5,-4,-13,5,dark);bar(-21,-12,-1,-23,5,bright);
   bar(56,-37,72,-46,4,main);bar(62,-25,81,-26,3,bright);bar(43,-47,51,-60,3,bright);
  }else{
   box0(-55,-32,110,72,12,main);box0(-38,-23,76,54,6,dark);
   box0(-45,-41,23,10,4,bright);box0(24,-41,20,10,4,bright);
   text("C4",origin.x,origin.y+2,35*scale,bright,2,.5f,1.88f);
   for(int i:{-1,1})for(int s:{-1,1})dot0(46*i,22*s+4,2.8f,dark);
   dot0(0,-49,4.3f,bright*(.7f+.29f*sinf(time*5)));
  }
 }
 void workBadge(P2 v,bool tagged){
  circle(v,7.4f,deep);circle(v,6.21f,tagged?sun:Tint(0xb7432b));
  if(tagged){circle(v,3.56f,deep,1.65f);circle(v,1.23f,deep);}
  else for(float s:{-1.f,1.f})line(v-P2(2.85f,2.85f*s),v+P2(2.85f,2.85f*s),1.94f,ivory);
 }
 void workPage(Game&g,Input&in){
  auto b=header(930,542);headline(in,b,"拆建工坊","MODEL WORKSHOP",11);
  const string names[]={"履带挖掘机","火箭筒","C4 标记"};
  const string hot[]={"G","Y","U"};
  const string help[]={"鼠标转台，左键连续挥铲","瞄准模型，左键发射","左键标记，右键一起触发"};
  const string detail[]={"W S 行驶   A D 原地转向","再次按 Y 收起","可标记 6 栋，再点一次撤下"};
  for(int k=0;k<3;k++){
   auto r=Box{b.x+28+296*k,b.y+109,282,262};
   item(in,k,r);
   bool pick=g.selected==k;
   Tint col=k==0?sun:k==1?foam:Tint(0xff9270);
   shape(r,17,pick?col*.138f:white*.047f);shape(r,17,pick?col:white*.157f,pick?2:1);
   text("0"+to_string(k+1),r.x+21,r.y+23,14.6f,pick?col:dim,2,0,1.5f);
   key(hot[k],r.x+r.w-45,r.y+24,24,pick);
   for(int y=0;y<7;y++)for(int x=0;x<17;x++)circle({r.x+29+x*14.f,r.y+42+y*14.f},.93f,col*.31f);
   workshopIcon({r.cx(),r.y+83},k,col,ivory,pick?g.wall:0,.91f);
   text(names[k],r.cx(),r.y+161,22.6f,ivory,1,.5f,1.63f);
   text(help[k],r.cx(),r.y+201,16,col,1,.5f);
   text(detail[k],r.cx(),r.y+230,14.3f,ice,0,.5f);
  }
  Box reset={b.x+28,b.y+393,430,61},exit={b.x+472,b.y+393,430,61};
  item(in,3,reset);item(in,4,exit);
  bool hotReset=g.selected==3,hotExit=g.selected==4;
  shape(reset,13,hotReset?pale:sun);shape(exit,13,hotExit?foam:white*.087f);
  text("一键复原全校",reset.x+35,reset.cy(),20,dark,1,0,1.54f);
  text("BACKSPACE",reset.x+reset.w-27,reset.cy(),14.3f,dark*.814f,2,1,1.25f);
  text("复原并退出工坊",exit.cx(),exit.cy(),18.7f,hotExit?dark:ivory,1,.5f,1.04f);
  circle({b.x+37,b.y+499},4.2f,foam);
  text("工坊中暂停校园人流，拆建状态不写入存档。",b.x+55,b.y+498,15.4f,ice,0);
  text(fmt("已拆 %02d  /  %02d",g.sites().down(),g.sites().total),b.x+b.w-32,b.y+498,17,sun,1,1,.8f);
 }
 void workshopHUD(Game&g,const Camera&c){
  auto&w=g.work;auto&m=g.sites();bool machine=g.digging(),equipped=g.equipped();
  int id=w.focus.id;
  bool lit=m.available(id)&&(machine||equipped);
  Box status={182,32,227,63};
  shape(status,14,dark*.863f);
  text("拆建工坊",status.x+16,status.y+20,17.4f,sun,1,0,2);
  text("MODEL LAB",status.x+16,status.y+44,11.3f,ice,2,0,1.4f);
  rect({status.x+116,status.y+12,1,38},white*.2f);
  text("已拆",status.x+127,status.y+20,13.4f,ice);
  text(fmt("%02d / %02d",m.down(),m.total),status.x+127,status.y+43,18.1f,ivory,2);
  if(machine||equipped){
   float s=machine?0:w.tool==ROCKET?1:2;
   const string toolTitle=machine?"履带挖掘机":w.tool==ROCKET?"火箭筒":"C4 标记";
   Tint col=machine?sun:w.tool==ROCKET?foam:Tint(0xff9979);
   Box a={W-314,32,284,70};
   shape(a,14,dark*.89f);workshopIcon({a.x+42,a.cy()},int(s),col,ivory,g.time,.311f);
   text(toolTitle,a.x+87,a.y+23,18.55f,col,1,0,1);
   string msg=machine?(w.cycle>0?"挥铲中":lit?"可以挥铲":"靠近模型"):w.tool==ROCKET?(w.cool>0?"准备中":"可发射"):fmt("已标记  %d / 6",int(w.tags.size()));
   text(msg,a.x+88,a.y+48,14.8f,ivory);
   if(!machine){
    float gap=6.f+w.cool*12;
    Tint col0=lit?sun:white;
    for(int k:{-1,1}){
     line({cx()+gap*k,cy()},{cx()+(gap+10)*k,cy()},4.5f,dark*.79f);
     line({cx(),cy()+gap*k},{cx(),cy()+(gap+10)*k},4.5f,dark*.79f);
     line({cx()+gap*k,cy()},{cx()+(gap+10)*k,cy()},2.06f,col0);
     line({cx(),cy()+gap*k},{cx(),cy()+(gap+10)*k},2.06f,col0);
    }
    circle({cx(),cy()},3.25f,dark*.85f);circle({cx(),cy()},2.f,col0);
    if(w.cool>0)arc({cx(),cy()},25,-PI/2,TAU*(1-sat(w.cool/.63f))-PI/2,2.35f,sun);
   }
   if(lit){
    auto&obj=m.block[id];string label=places[id-1].name;
    if(w.has(id))label+="   ·   已标记";
    else if(machine)label+=obj.wear>0?"   ·   再挥一次":"   ·   按住左键";
    float v=width(label,16,1)+40.f;
    Box target={cx()-v*.5f,H-155,v,40};shape(target,11,dark*.874f);
    text(label,target.cx(),target.cy()-.5f,16,ivory,1,.5f);
    shape({target.x+9,target.y+target.h-3,(v-18)*(1-obj.wear),2.54f},1.24f,sun);
   }
   for(auto&p:w.tags){
    auto v=c.vp.project(p.p);if(v.w<.16f)continue;
    P2 point={cx()*(1+v.x/v.w),cy()*(1-v.y/v.w)};
    if(point.x>25&&point.x<W-25&&point.y>54&&point.y<H-95){
     if(len(point-P2(cx(),cy()))<55)point.y=cy()-43;
     shape({point.x-19,point.y-15,38,28},8,dark*.855f);text("C4",point.x,point.y-2,15.4f,sun,2,.5f);
    }
   }
  }
  vector<pair<string,string>> actions;
  if(machine)actions={{"WASD","驾驶"},{"左键","挥铲"},{"Q","回正"},{"E","下车"}};
  else if(equipped&&w.tool==PACK)actions={{"左键","标记 / 撤下"},{"右键","触发"},{"Y","火箭筒"}};
  else if(equipped)actions={{"左键","发射"},{"U","C4"},{"G","挖掘机"}};
  else actions={{"G","挖掘机"},{"Y","火箭筒"},{"U","C4"}};
  actions.push_back({"V","视角"});actions.push_back({"N","工坊"});actions.push_back({"Backspace","复原全校"});
  float x=46;
  auto labelKey=[&](const string&k,const string&txt,float off,bool paint){
   bool ch=k=="左键"||k=="右键";
   float n=ch?49.f:max(24.f,width(k,14.f,2)+18);
   if(paint){
    bool important=k=="Backspace";
    shape({off,H-70,n,26},6,important?sun:white*.132f);
    text(k,off+n/2,H-57.3f,ch?14.f:13.6f,important?dark:white,ch?1:2,.5f);
    text(txt,off+n+8,H-57.3f,15.23f,important?sun:ivory);
   }
   return n+8+width(txt,15.23f)+19;
  };
  float ww=14;for(auto&s:actions)ww+=labelKey(s.first,s.second,0,false);
  shape({30,H-82,ww,50},14,dark*.877f);
  for(auto&s:actions)x+=labelKey(s.first,s.second,x,true);
  if(w.restore>0){
   float a=w.restore/1.28f;
   shape({8,8,W-16,H-16},18,foam*(a*.68f),4.f*a+.1f);
   gradient({0,H-112,W,112},foam*0.f,foam*(.234f*a));
  }
 }
