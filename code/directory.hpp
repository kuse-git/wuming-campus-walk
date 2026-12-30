// Included by Desk. The same UV range is used for the wide campus map and the enlarged district view.
 void directoryMap(Game&g,Input&in){
  Box b=header(1210,653);headline(in,b,"楼栋索引","DISTRICTS",9);
  const int index=g.selected,k=places[index].area;
  int first=index,last=index;
  while(first>0&&places[first-1].area==k)--first;
  while(last+1<PLACE_COUNT&&places[last+1].area==k)++last;
  Box toggle={b.x+402,b.y+21,190,42};
  bool over=item(in,41,toggle,false);shape(toggle,11,over?pale:white*.105f);
  text("地标地图",toggle.x+15,toggle.cy(),16.3f,over?dark:ivory,1);
  text("TAB",toggle.x+136,toggle.cy(),15,over?dark:foam,2);
  text(fmt("本区 %d 处   /   全校 %d 处",last-first+1,PLACE_COUNT),b.x+b.w-147,b.y+42,16.2f,ice,1,1);
  for(int n=0;n<DISTRICT_COUNT;n++){
   Box a={b.x+25+n*166,b.y+97,159,38};bool active=n==k,hover=item(in,n+50,a,false);
   shape(a,10,active?sun:hover?ocean:white*.061f);
   text(to_string(n+1),a.x+18,a.cy(),14.8f,active?forest:foam,2,.5f);
   text(districts[n],a.cx()+8,a.cy(),16.8f,active?dark:ivory,1,.5f);
  }
  Box m={b.x+25,b.y+150,650,392};
  P2 lo=places[first].center,hi=lo;
  for(int i=first;i<=last;i++){
   P2 p=places[i].center;
   lo={min(lo.x,p.x),min(lo.y,p.y)};hi={max(hi.x,p.x),max(hi.y,p.y)};
  }
  float scale=min(m.w/(hi.x-lo.x+128.f),m.h/(hi.y-lo.y+112.f));
  P2 mid=(lo+hi)*.5f,half={m.w*.5f/scale,m.h*.5f/scale};
  mid.x=clamp(mid.x,-1038.f+half.x,1358.f-half.x);
  mid.y=clamp(mid.y,-148.f+half.y,748.f-half.y);
  auto uv=[](P2 q){return P2(2+(q.x+1040.f)/2400.f,(750.f-q.y)/900.f);};
  auto project=[&](P2 q){return P2(m.cx()+(q.x-mid.x)*scale,m.cy()-(q.y-mid.y)*scale);};
  image(m,uv(mid+P2(-half.x,half.y)),uv(mid+P2(half.x,-half.y)),ivory);
  auto here=project(g.zone?g.poi[2].p.xy():g.player.xy());
  bool inside=abs(here.x-m.cx())<m.w*.5f-11&&abs(here.y-m.cy())<m.h*.5f-11;
  if(inside){circle(here,10,Tint(0x0d8eee));pointer(here,g.zone?0:g.yaw,9,ivory,blue);}
  int pin=-1;float closest=15;
  array<P2,PLACE_COUNT> dots{};
  for(int i=first;i<=last;i++){
   P2 p=project(places[i].center);dots[i]=p;
   // Keep coincident services selectable (clinic / faculty residence and store / canteen).
   for(int j=first;j<i;j++)if(len(dots[i]-dots[j])<19.f){
    float dir=dots[i].x<m.cx()?1.f:-1.f;
    dots[i]={dots[j].x+dir*23.f,dots[j].y-15.f};
    if(dots[i].y<m.y+13)dots[i].y+=39;
   }
   if(len(dots[i]-p)>1)line(p,dots[i],1.9f,deep);
   float gap=len(dots[i]-mouse);
   if(gap<closest){pin=i;closest=gap;}
  }
  if(pin>=0)item(in,pin+100,{dots[pin].x-15,dots[pin].y-15,30,30},false);
  int rows=max(6,(last-first+2)/2);
  float step=min(43.f,m.h/float(rows));
  array<Box,PLACE_COUNT> boxes{};
  for(int i=first;i<=last;i++){
   int j=i-first;Box row={m.x+m.w+14+(j/rows)*246,m.y+step*(j%rows),242,step-2};
   boxes[i]=row;if(item(in,i+100,row,false))pin=i;
  }
  for(int i=first;i<=last;i++){
   bool active=index==i,high=i==pin;Box row=boxes[i];
   if(active||high)shape(row,8,active?sun:ocean);
   else if((i-first)%rows%2==0)shape(row,8,white*.044f);
   string n=fmt("%02d",i-first+1);
   text(n,row.x+20,row.cy(),13.8f,active?forest:foam,2,.5f);
   float sz=clamp((row.w-45.f)/max(width(places[i].name,16.f,1),1.f)*16,13.6f,16.f);
   text(places[i].name,row.x+43,row.cy(),sz,active?dark:ivory,1);
   if(g.work.enabled&&(g.sites().block[i+1].fall>0||g.work.has(i+1)))workBadge({row.x+row.w-13,row.cy()},g.work.has(i+1));
  }
  auto badge0=[&](int i,bool hi){
   P2 p=dots[i];
   circle(p,hi?14.f:10.15f,deep);circle(p,hi?12.f:8.99f,hi?sun:dark);
   text(to_string(i-first+1),p.x,p.y-.11f,hi?13.f:11.45f,hi?dark:ivory,2,.5f);
   if(g.work.enabled&&(g.sites().block[i+1].fall>0||g.work.has(i+1)))workBadge(p+P2(8,-7),g.work.has(i+1));
  };
  for(int i=first;i<=last;i++)if(i!=index&&i!=pin)badge0(i,false);
  if(pin>=0)badge0(pin,true);
  badge0(index,true);
  if(pin>=0){
   float w=width(places[pin].name,15.5f,1)+24;
   P2 p=dots[pin];Box tip={clamp(p.x-w*.5f,m.x+3,m.x+m.w-w-3),p.y<m.y+53?p.y+18:p.y-49,w,30};
   shape(tip,8,dark*.935f);text(places[pin].name,tip.cx(),tip.cy(),15.5f,ivory,1,.5f);
  }
  P2 n={m.x+22,m.y+26};circle(n,15,deep*.84f);pointer(n,0,8.66f,sun,deep);
  float metres=scale>1.35f?50.f:100.f,dist=metres*scale;
  Box sc={m.x+9,m.y+m.h-30,dist+68,22};
  shape(sc,6,deep*.881f);text(fmt("%.0f m",metres),sc.x+8,sc.cy(),12.3f,ice,2);
  P2 h={sc.x+55,sc.cy()};line(h,h+P2(dist,0),2,ivory);
  for(float d:{0.f,dist})line(h+P2(d,-3),h+P2(d,3),1.5f,ivory);
  float tx=b.x+32,ty=b.y+573,rx=b.x+b.w-32;
  auto& place=places[index];text(place.name,tx,ty,23.2f,ivory,1);
  if(!g.zone)text(fmt("约 %.0f m",len(place.entry-g.player.xy())),tx+width(place.name,23.2f,1)+19,ty+1,16.7f,foam,1);
  text("左右切换分区   ·   上下或滚轮选地点   ·   双击可前往",tx,ty+41,15.f,ice);
  Box warp={rx-184,ty-10,184,56},track={rx-353,ty-10,154,56};
  bool a=item(in,43,warp,false),d=item(in,42,track,false);
  shape(warp,13,a?pale:sun);shape(track,13,d?ocean:white*.094f);
  text("快速前往",warp.x+19,warp.cy(),17.5f,dark,1);text("ENTER",warp.x+warp.w-19,warp.cy()+1,14,dark*.73f,2,1);
  text("追踪地点",track.x+18,track.cy(),17.4f,ivory,1);
  text("G",track.x+track.w-20,track.cy()+1,18,foam,2,1);
 }

