#pragma once
#include "base.hpp"
#include "structures.hpp"
struct WV {V pos,n;float mat,b;};
struct Quad {WV q[4];};
struct TV {V p,n;V4 data;};
struct TQ {TV q[4];};
struct Plant {V p;float height;float family,wide,angle,hue;};
struct Lamp {V p;float power,kind;};
struct Draw {int offset=0,count=0,layer=0;V mid,half;float detail=0;int site=0;};
struct Proto {int start,count,kind;string name;};
struct PathNPC {int id;V p,dir;float length,speed,offset,angle,size,phase,rate;};
struct StaticNPC {int id;float m[16];};
struct Footing {float z=-.097f;int mat=23;int key=-1;};
struct Tri {
 V a,b,c,n;
 Box3 box;
 int mat,site=0;
 float rr;
 Tri(V p,V q,V r,int m):a(p),b(q),c(r),mat(m){
  n=unit(cross(q-p,r-p));box.add(a);box.add(b);box.add(c);float den=cross((q-p).xy(),(r-p).xy());
  rr=(fabsf(den)>1.e-8f)?1.f/den:0.f;
 }
 float surface(P2 p)const{
  P2 d=p-a.xy();float u=cross(d,(c-a).xy())*rr,v=cross((b-a).xy(),d)*rr;
  if(u<-.00002f||v<-.00002f||u+v>1.00002f||rr==0)return -20000;
  return a.z+u*(b.z-a.z)+v*(c.z-a.z);
 }
 bool cast(V p,V delta,float &t)const{
  V e1=b-a,e2=c-a,h=cross(delta,e2);float det=dot(e1,h);if(fabsf(det)<.0000001f)return false;
  float inv=1.f/det;V s=p-a;
  float u=dot(s,h)*inv;if(u<-.001f||u>1.001f)return false;
  V q=cross(s,e1);float v=dot(delta,q)*inv;if(v<-.001f||u+v>1.001f)return false;
  float k=dot(e2,q)*inv;
  if(k>.0003f&&k<t){t=k;return true;}return false;
 }
 // Intersect the face with the height range of the capsule; project that part to the ground.
 bool slide(P2&p,float z,float high,float r)const{
  if(box.hi.z<z||box.lo.z>high||p.x<box.lo.x-r||p.x>box.hi.x+r||p.y<box.lo.y-r||p.y>box.hi.y+r)return false;
  if(fabsf(n.z)>.62f)return false;
  V v[3]={a,b,c};P2 s={},e={};float low=1.e16f,hi=-1.e16f;
  P2 axis={-n.y,n.x};
  auto add=[&](V h){float t=dot(h.xy(),axis);if(t<low){low=t;s=h.xy();}if(t>hi){hi=t;e=h.xy();}};
  for(int k=0;k<3;k++){
   V l=v[k],h=v[(k+1)%3];if(l.z>=z&&l.z<=high)add(l);
   if((l.z>z)!=(h.z>z))add(l+(h-l)*((z-l.z)/(h.z-l.z)));
   if((l.z>high)!=(h.z>high))add(l+(h-l)*((high-l.z)/(h.z-l.z)));
  }
  if(hi<low)return false;
  P2 v0=e-s;float l=l2(v0);P2 closest=s+v0*sat(dot(p-s,v0)/max(.0000001f,l));
  P2 d=p-closest;float dd=l2(d);if(dd>=r*r)return false;
  if(dd<1.e-12f)p+=unit(n.xy())*r;
  else p+=d*(r/sqrtf(dd)-1.f);
  return true;
 }
};
struct Trunk {P2 p;float z,h,r;};
struct Collision{
 SiteMap sites;
 static constexpr float cell=8;
 P2 origin;int nx=0,ny=0;float base=0;
 struct Bin{vector<int> tris,obstacles;};
 vector<Bin> grid;vector<Tri> tri;vector<Trunk> trunks;
 void init(P2 from,P2 to,float floor=-.092f){
  origin=from;nx=int((to.x-from.x)/cell)+1;ny=int((to.y-from.y)/cell)+1;
  grid.resize(nx*ny);base=floor;
 }
 int col(float x)const{return clamp(int(floorf((x-origin.x)/cell)),0,nx-1);}
 int row(float y)const{return clamp(int(floorf((y-origin.y)/cell)),0,ny-1);}
 int index(P2 p)const{return row(p.y)*nx+col(p.x);}
 void add(V a,V b,V c,int mat,int owner){
  Tri t(a,b,c,mat);t.site=owner;if(l2(t.n)<.5f)return;
  auto lo=t.box.lo,hi=t.box.hi;
  if(hi.z<-.32||lo.x>1420||lo.y>809||hi.x<-1110||hi.y<-171)return;
  // Keep floors, stair treads, roof planes and guard rails; skip microdetail and paint on walls.
  V s=hi-lo;if(fabsf(t.n.z)<.62f&&s.z<.095f&&s.x+s.y<.5f)return;
  if(s.x+s.y<.03f)return;
  int n=(int)tri.size();tri.push_back(t);
  int i0=col(lo.x-.003f),i1=col(hi.x+.003f),j0=row(lo.y-.003f),j1=row(hi.y+.003f);
  for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++)grid[j*nx+i].tris.push_back(n);
 }
 void trunk(Plant t){
  if(t.height<3.15f||t.p.x<-1060||t.p.x>1340||t.p.y<-129||t.p.y>714)return;
  float r=clamp(t.height*.018f,.07f,.32f);
  int n=int(trunks.size());trunks.push_back({t.p.xy(),t.p.z,t.height*.56f,r});
  for(int j=row(t.p.y-r);j<=row(t.p.y+r);j++)
   for(int i=col(t.p.x-r);i<=col(t.p.x+r);i++) grid[j*nx+i].obstacles.push_back(n);
 }
 Footing floor(P2 p,float limit=800)const{
  Footing out{base,23,-1};
  for(auto i:grid[index(p)].tris){
   const Tri&t=tri[i];if(sites.hidden(t.site)||fabsf(t.n.z)<.60f||t.box.hi.z<out.z-.0005f||t.box.lo.z>limit||p.x<t.box.lo.x-.001f||p.x>t.box.hi.x+.001f||p.y<t.box.lo.y-.001f||p.y>t.box.hi.y+.001f)continue;
   float h=t.surface(p);if(h<=limit&&h>out.z-.0001f)out={h,t.mat,i};
  }return out;
 }
 float ceiling(P2 p,float limit)const{
  float ret=400;
  for(int i:grid[index(p)].tris){auto&t=tri[i];if(sites.hidden(t.site)||fabsf(t.n.z)<.39f||t.box.hi.z<limit||t.box.lo.z>ret||t.mat==28)continue;
   if(p.x<t.box.lo.x||p.x>t.box.hi.x||p.y<t.box.lo.y||p.y>t.box.hi.y)continue;
   float h=t.surface(p);if(h>=limit&&h<ret)ret=h;
  }return ret;
 }
 P2 slide(P2 p,float z,float height,float radius,float step=.36f)const{
  float bottom=z+step,head=z+height-.05f;
  int a=col(p.x-radius),b=col(p.x+radius),c=row(p.y-radius),d=row(p.y+radius);
  for(int iter=0;iter<3;iter++){
   bool change=false;
   for(int j=c;j<=d;j++)for(int i=a;i<=b;i++){
    auto &bin=grid[j*nx+i];
    for(int id:bin.tris)if(!sites.hidden(tri[id].site))change|=tri[id].slide(p,bottom,head,radius);
    for(int id:bin.obstacles){
     auto&t=trunks[id];if(bottom>t.z+t.h||head<t.z)continue;
     P2 delta=p-t.p;float r=radius+t.r,dd=l2(delta);
     if(dd<r*r){p=t.p+(dd<1e-8f?P2{1,0}:unit(delta))*(r+.001f);change=true;}
    }
   }
   if(!change)break;
  }return p;
 }
 // Traverse only cells along the cursor, testing visible surfaces. A wall
 // or tree in front consumes the hit, even when the wall itself is permanent.
 SurveyHit probe(V p,V q)const{
  V d=q-p;float extent=len(d);
  if(extent<1e-4f)return {};
  // Cross every grid boundary, including very short intervals at corners.
  V lo=vmin(p,q),hi=vmax(p,q);
  int x=col(p.x),y=row(p.y),ex=col(q.x),ey=row(q.y);
  const int sx=d.x<0?-1:1,sy=d.y<0?-1:1;
  const float tx=cell/max(.000001f,abs(d.x)),ty=cell/max(.000001f,abs(d.y));
  float ix=x==ex?2.f:(origin.x+(x+(sx>0))*cell-p.x)/d.x;
  float iy=y==ey?2.f:(origin.y+(y+(sy>0))*cell-p.y)/d.y;
  float u=1.f;int owner=0;V normal=UP;
  for(;;){
   auto&bin=grid[y*nx+x];
   for(int i:bin.tris){
    auto&g=tri[i];if(sites.hidden(g.site))continue;
    if(g.box.lo.z>hi.z||g.box.hi.z<lo.z||g.box.lo.x>hi.x||g.box.hi.x<lo.x||
       g.box.lo.y>hi.y||g.box.hi.y<lo.y)continue;
    if(g.cast(p,d,u)){owner=g.site;normal=dot(d,g.n)>0?-g.n:g.n;}
   }
   for(int i:bin.obstacles){
    auto&g=trunks[i];float f=dot(g.p-p.xy(),d.xy())/max(.0001f,l2(d.xy()));
    if(f<0.f||f>=u)continue;V a=p+d*f;
    if(a.z>g.z&&a.z<g.z+g.h&&l2(a.xy()-g.p)<sq(g.r)){
     u=f;owner=0;normal=l2(a.xy()-g.p)>.000001f?unit(V(a.xy()-g.p)):-unit(d);
    }
   }
   if((x==ex&&y==ey)||min(ix,iy)>u+.00001f)break;
   if(ix<=iy&&x!=ex){x+=sx;ix=x==ex?2.f:ix+tx;}
   else if(y!=ey){y+=sy;iy=y==ey?2.f:iy+ty;}
   else break;
  }
  return {owner,p+d*u,normal,extent*u,u<1.f};
 }
 float cast(V p,V q)const{
  V l=vmin(p,q),h=vmax(p,q);V v=q-p;float t=1.f;
  int il=col(l.x),ir=col(h.x),j0=row(l.y),j1=row(h.y);
  for(int j=j0;j<=j1;j++)for(int x=il;x<=ir;x++){
   auto &bin=grid[j*nx+x];
   for(int id:bin.tris){auto&g=tri[id];if(sites.hidden(g.site)||g.box.lo.z>h.z||g.box.hi.z<l.z||g.box.lo.x>h.x||g.box.hi.x<l.x||g.box.lo.y>h.y||g.box.hi.y<l.y)continue;g.cast(p,v,t);}
   for(int id:bin.obstacles){
    auto&g=trunks[id];float k=clamp(dot(g.p-p.xy(),v.xy())/max(.0001f,l2(v.xy())),0.f,t);
    V pt=p+v*k;
    if(pt.z<g.z+g.h&&pt.z>g.z&&l2(pt.xy()-g.p)<sq(g.r+.12f))t=k;
   }
  }
  return t;
 }
};
struct Stage{
 vector<Quad> geo;
 vector<TQ> tg;
 vector<Draw> draws;
 vector<Proto> protos;
 vector<Plant> plants;vector<Lamp> lamps;
 vector<PathNPC> walkers;vector<StaticNPC> fixed;
 map<string,int> ids;
 vector<pair<int,int>> trees;
 Collision outside,inside;
 void space(string path,bool in){
  auto&coll=in?inside:outside;
  if(in)coll.init({-28,-28},{90,28},.015f);else coll.init({-1120,-192},{1430,816});
  coll.tri.reserve(in?207000:665000);
  Reader data(path);int count=data.count();
  for(int j=0;j<count;j++){
   string nm=data.text();auto v=data.arrayOf<Quad>();
   int group=in?(j<7?4:5):(j>=48&&j<=50?1:(j>=62?3:(j>=55?2:0)));
   map<array<int,3>,vector<Quad>> parts;
   float size=in?20.f:(group==1?690.f:96.f);
   #ifdef CAMPUS_SURVEY
   int leftovers=0;Box3 leftBounds;
   #endif
   for(auto &r:v){
    auto*q=r.q;V a=q[0].pos,b=q[1].pos,c=q[2].pos,d=q[3].pos;
    V m=(a+b+c+d)*.25f;
    int mat=int(q[0].mat);
    int owner=in?0:SiteMap::select(j,m,max(max(a.z,b.z),max(c.z,d.z)));
    if(owner)coll.sites.add(owner,a,b,c,d);
    #ifdef CAMPUS_SURVEY
    if(!in&&!owner&&j>=43&&j<=47&&m.z>8.4f){++leftovers;leftBounds.add(m);}
    #endif
    if((group==0&&j>0)||(group==4)||(group==5&&j!=25)){
     bool keep=true;
     if(in&&j>=8&&j<24&&mat>=219&&fabsf(q[0].n.z)<.4f&&(len(b-a)+len(c-b)<.52f))keep=false;
     if(keep){coll.add(a,b,c,mat,owner);coll.add(a,c,d,mat,owner);}
    }
    auto key=make_pair(int(floorf(m.x/size)),int(floorf(m.y/size)));
    if((v.size()<4200&&j!=14)||group==2||j==0||j==27)key={0,0};
    parts[{key.first,key.second,owner}].push_back(r);
   }
   #ifdef CAMPUS_SURVEY
   if(leftovers)say(fmt("Unassigned high parts in family %d: %d, (%.1f, %.1f) to (%.1f, %.1f) up to %.1f",j,leftovers,leftBounds.lo.x,leftBounds.lo.y,leftBounds.hi.x,leftBounds.hi.y,leftBounds.hi.z));
   #endif
   for(auto&[k,v0]:parts){
    Box3 box;
    for(auto&q:v0)for(auto&x:q.q)box.add(x.pos);
    int a=int(geo.size());geo.insert(geo.end(),v0.begin(),v0.end());
    draws.push_back({a,int(v0.size()),group,box.mid(),box.half(),0,k[2]});
   }
  } if(!in)say(fmt("Workshop: %d separate models",coll.sites.total));data.done();say(fmt("%s: %d colliders, %d chunks",path.c_str(),int(coll.tri.size()),int(draws.size())));
 }
 void load(){
  geo.reserve(1090000);space("data/campus.wm",false);space("data/library.wm",true);
  Reader data("data/life.wm");plants=data.arrayOf<Plant>();lamps=data.arrayOf<Lamp>();
  for(auto&p:plants)outside.trunk(p);
  for(int i=0;i<16;i++){auto tree=data.arrayOf<TQ>();trees.emplace_back(int(tg.size()),int(tree.size()));tg.insert(tg.end(),tree.begin(),tree.end());}
  int n=data.count();map<string,int>kind={{"walk",0},{"run",1},{"ride",2},{"auto",3},{"bird",4},{"flag",5},{"parked",6}};
  for(int i=0;i<n;i++){
   auto nm=data.text(),role=data.text();auto v=data.arrayOf<Quad>();
   ids[nm]=i;protos.push_back({int(geo.size()),int(v.size()),kind[role],nm});geo.insert(geo.end(),v.begin(),v.end());
  }
  int traffic=data.count();
  for(int i=0;i<traffic;i++){PathNPC p;p.id=ids.at(data.text());memcpy(&p.p,data.take(52),52);walkers.push_back(p);}
  int parked=data.count();
  for(int i=0;i<parked;i++){StaticNPC a;a.id=ids.at(data.text());memcpy(a.m,data.take(64),64);fixed.push_back(a);}
  data.done();say(fmt("Scene: %d quads, %d trees, %d movers, %d parked",int(geo.size()),int(plants.size()),traffic,parked));
 }
};

