#pragma once
#include "gl.hpp"
#include "world.hpp"
struct Instance {
 V4 x,y,z,rig;
 Instance()=default;
 Instance(const M&m,V4 r){x={m.a[0],m.a[4],m.a[8],m.a[12]};y={m.a[1],m.a[5],m.a[9],m.a[13]};z={m.a[2],m.a[6],m.a[10],m.a[14]};rig=r;}
};
struct Lighting {
 V sun,sunColor,skyLight,haze;float rotation,night,gold,exposure,fade;
 int sky1,sky2;float mixSky,skyGain;
 void choose(int phase){
  const float p[4][9]={{228,37,.105f,0,.94f,2250,0,0,0},{291,17,.834f,.081f,1.07f,1540,1,2,.065f},{318,16,.43f,.56f,1.28f,1650,2,3,.436f},{331,24,.195f,.982f,1.47f,2100,2,3,.92f}};
  const float*q=p[phase%4];rotation=q[0]*D2R;gold=q[2];night=q[3];exposure=q[4];fade=q[5];sky1=int(q[6]);sky2=int(q[7]);mixSky=q[8];skyGain=1;
  sun=look(rotation,q[1]*D2R);
  sunColor=lerp(V{1.24f,1.101f,.936f},V{1.63f,.79f,.323f},gold)*(.883f*powf(1-night,1.53f))+V{.05f,.081f,.171f}*night;
  skyLight=lerp(V{.248f,.336f,.489f},V{.354f,.303f,.311f},gold)*powf(1-night,1.32f)+V{.072f,.108f,.207f}*night;
  haze=lerp(V{.714f,.842f,.983f},V{1.09f,.657f,.441f},gold)*powf(1-night,1.5f)+V{.032f,.059f,.147f}*night;
 }
};
struct FrameState {
 Camera cam;
 int zone=0,phase=0,quality=1;
 float time=0,boost=0,fade=1,activeLight=1,exposure=1;
 V focus={0,0,1};
 bool crowds=true; int seat=-1; V velocity;
 bool book=false,keepShadow=false;
 float grow=3,turn=1;
 float mode()const{return book?2.f:zone?1.f:0.f;}
};
struct Renderer{
 Stage *stage=nullptr;
 Program prog[2][3],skyP,lightP,post;
 GLuint staticVA=0,treeVA=0,actorVA=0,heroVA=0,lightVA=0;
 GLuint geo=0,treeGeo=0,elements=0,plBuffer=0,actBuffer=0,heroBuffer=0;
 GLuint patterns=0,leaf=0,baked=0,meta=0,plate=0,binding=0,flag=0,placards=0,skies[4]={};
 array<V4,512> materials;
 Frame scene,mirror,shadow[4];
 V center[4];float radius[4]={76,341,1610,34},texel[4];
 M sh[4];
 Lighting light;
 FrameState fs;
 int siteVersion=-1;
 int bookFrame=-1;int prevQ=-1,prevPhase=-1,prevMode=-1,sw=0,shh=0;
 int trianglesDrawn=0,treesDrawn=0,peopleDrawn=0;
 vector<Plant> bucket[16];
 vector<vector<Instance>> actors;
 vector<int> starts,counts;
 vector<const void*> zeros;
 vector<WV> dynamic;
 void attributes(bool tree=false){
  attrib(0,3,tree?40:32,0);attrib(1,3,tree?40:32,12);attrib(2,tree?4:2,tree?40:32,24);
 }
 void material(int k,uint32_t rgb,float shader=0){
  auto c=[&](int shift){float v=(rgb>>shift&255)/255.f;return powf((v+.055f)/1.055f,2.4f);};
  materials[k]={c(16),c(8),c(0),shader};materials[256+k]={-1,1,0,0};
 }
 void loadMaterials(){
  Reader blob("data/lighting.wm");
  memcpy(materials.data(),blob.take(sizeof materials),sizeof materials);
  int n=blob.count();patterns=textureStack(768,768,n,true,blob.take(size_t(n)*768*768));
  leaf=textureStack(512,512,3,false,blob.take(512*512*4*3));
  for(int i=0;i<4;i++){
   skies[i]=texture2D(2048,512,GL_RGB16F,GL_RGB,GL_HALF_FLOAT,blob.take(2048*512*3*2),true,false);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  }blob.done();
  // Hero palette. IDs are stored per vertex together with the static building pigments.
  const unsigned colors[]={0x0e1b27,0x27384a,0xfaf3e4,0xed4331,0xa71e29,0x128b89,0xf5b52f,0x2a65aa,
   0xeeb992,0x39242a,0x201d25,0xa7bbbf,0xe9f4f3,0x708093,0x1f444b,0x205967,
   0x141921,0x424957,0xed8c2d,0x52babc,0x376467,0x0b4850,0x4b2c24,0xf4e6c5,
   0x3da2cc,0x2e447b,0xf46838,0x642f24,0xf7dac1,0xf5ded0,0x9e4829,0x4c8c81};
  for(int i=0;i<32;i++)material(160+i,colors[i],(i==11||i==13||i==17)?1:(i==15||i==20)?2:0);
  material(192,0xffdf8a,42.5);material(193,0x42edff,43.1);material(194,0xff4a25,42.68);material(195,0xfff1c3,45);
  material(196,0x238cb6,41.0);material(197,0xe79724,41.4);material(198,0x67ffcb,42.1);material(199,0xf9f6df,40.3);
  material(200,0x1d6972,40.2);material(201,0xf9b335,40.6);material(202,0x2496c2,40.2);material(203,0x58b5e9,41);
  material(204,0xff9470,40.8);material(205,0xe0462a,40.34);material(206,0x2d4c65,40.3);material(207,0x2c8191,40.9);
  meta=texture2D(256,2,GL_RGBA32F,GL_RGBA,GL_FLOAT,materials.data(),false,true,true);
  placards=imageTex("data/campus-signs.png");baked=imageTex("data/bake.png");plate=imageTex("data/etch.png",true);flag=imageTex("data/pennant.png",true);binding=imageTex("data/type.png",true);
  glCheck("ground textures");
 }
 void init(Stage&w){
  stage=&w;
  for(int i=0;i<2;i++)for(int j=0;j<3;j++){
   string flags=i?"#define SHADOW\n":"";
   flags+=j==1?"#define TREE\n":j==2?"#define ACTOR\n":"";
   auto &p=prog[i][j];p.create("scene.vert","scene.frag",flags);
   p.use();
   int ix=0;for(auto k:{"pigments","mapset","leaves","lightmap","skya","skyb","plate","bindingsMap","shadowA","shadowB","shadowC","shadowD","mirrorTex","pennant","placards"})p.tex(k,ix++);
  }
  skyP.create("screen.vert","sky.frag");skyP.use();skyP.tex("skya",4);skyP.tex("skyb",5);
  lightP.create("light.vert","light.frag");post.create("screen.vert","finish.frag");post.use();post.tex("img",0);
  glCheck("programs");loadMaterials();actors.resize(w.protos.size());
  vector<unsigned> idx;
  int maxblock=150000;
  for(auto &d:w.draws)maxblock=max(maxblock,d.count);
  for(unsigned i=0;i<(unsigned)maxblock;i++){unsigned x=i*4;idx.insert(idx.end(),{x,x+1,x+2,x,x+2,x+3});}
  staticVA=newVAO();geo=newBuffer(GL_ARRAY_BUFFER,w.geo.size()*sizeof(Quad),w.geo.data());attributes();
  elements=newBuffer(GL_ELEMENT_ARRAY_BUFFER,idx.size()*4,idx.data());
  actorVA=newVAO();glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,elements);glBindBuffer(GL_ARRAY_BUFFER,geo);attributes();
  actBuffer=newBuffer(GL_ARRAY_BUFFER,4096*sizeof(Instance),nullptr,GL_STREAM_DRAW);
  for(int i=0;i<4;i++)attrib(3+i,4,64,i*16,1);
  treeVA=newVAO();glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,elements);
  treeGeo=newBuffer(GL_ARRAY_BUFFER,w.tg.size()*sizeof(TQ),w.tg.data());attributes(true);
  plBuffer=newBuffer(GL_ARRAY_BUFFER,80000*sizeof(Plant),nullptr,GL_STREAM_DRAW);
  attrib(3,4,32,0,1);attrib(4,4,32,16,1);
  lightVA=newVAO();newBuffer(GL_ARRAY_BUFFER,w.lamps.size()*sizeof(Lamp),w.lamps.data());attrib(0,3,20,0);attrib(1,2,20,12);
  heroVA=newVAO();heroBuffer=newBuffer(GL_ARRAY_BUFFER,100000*sizeof(WV),nullptr,GL_STREAM_DRAW);attributes();
  glBindVertexArray(quadVAO);glCheck("geometry");
  vector<Quad>().swap(w.geo);vector<TQ>().swap(w.tg);
 }
 static M shadowSpace(V origin,V sun,float width,float far){return orth(width,far)*view(origin,-sun);}
 void bindTextures(bool reflection){
  btex(0,meta);btex(1,patterns,GL_TEXTURE_2D_ARRAY);btex(2,leaf,GL_TEXTURE_2D_ARRAY);btex(3,baked);
  btex(4,skies[light.sky1]);btex(5,skies[light.sky2]);btex(6,plate);btex(7,binding);
  for(int i=0;i<4;i++)btex(8+i,shadow[i].depth);
  btex(12,reflection?mirror.col:0);btex(13,flag);btex(14,placards);
 }
 void global(Program&p,const Camera&cam){
  p.set("eye",cam.eye);p.set("tick",fs.time);p.set("mode",fs.mode());p.set("turn",fs.turn);p.set("grow",fs.grow);
  p.set("clockTime",fs.time);p.set("night",light.night);p.set("gold",light.gold);p.set("sun",light.sun);p.set("sunColor",light.sunColor);
  p.set("haze",light.haze);p.set("skyLight",light.skyLight);p.set("skyMix",light.mixSky);p.set("skyRotation",light.rotation);
  p.set("skyGain",light.skyGain);p.set("fadeDist",light.fade*(fs.book?1.f:1.f+2.36f*sstep(231.f,919.f,cam.eye.z)));
 }
 void shader(Program&p,const Camera&cam,const M&vp,bool depth,bool refl,bool cut,int w,int h){
  p.use();p.set("vp",vp);
  if(depth){p.set("tick",fs.time);p.set("clockTime",fs.time);p.set("mode",fs.mode());p.set("turn",fs.turn);p.set("grow",fs.grow);return;}
  global(p,cam);p.set("resolution",P2(float(w),float(h)));
  p.set("hasReflection",refl?1:0);p.set("cutPlane",cut?1:0);
  p.set("area",V4(-995,-221,2457.6f,972.8f));p.set("pilot",fs.focus);p.set("lampPower",fs.activeLight);
  p.set("sunNear",sh[0]);p.set("sunFar",sh[1]);p.set("sunWide",sh[2]);p.set("motionMat",sh[3]);p.set("castFoot",texel[3]);
  p.set("biases",V(texel[0],texel[1],texel[2]));p.set("hasActors",fs.book?0.f:1.f);
 }
 bool show(const Draw &g,bool depth)const{
  if(fs.zone==1)return g.layer==4;if(fs.zone==2)return g.layer==5;
  if(g.layer>=4)return false;
  if(fs.book){if(g.layer==2)return true;if(g.layer!=0||g.offset==0||fs.grow<-.06f)return false;}
  if(g.layer==2)return false;
  if(g.layer==3)return !depth&&fs.cam.eye.y<396.82f&&abs(fs.cam.eye.x)<134&&fs.cam.eye.y>125;
  if(depth&&(g.layer==1||g.offset==0))return false;
  return true;
 }
 void buildings(const Frustum&fr,bool depth,bool cut){
  starts.clear();counts.clear();
  auto& sites=stage->outside.sites;
  vector<const Draw*> reacting;
  for(const Draw&d:stage->draws){
   if(!show(d,depth)||sites.hidden(d.site))continue;
   if(d.layer!=2&&!fr.has(d.mid,d.half))continue;
   if(cut&&d.half.z<.08f&&d.mid.z<.128f)continue;
   if(!depth&&d.layer==0&&d.half.x+d.half.y<140&&l2(d.mid-fs.cam.eye)>sq((fs.quality==0?920.f:1490.f)+fs.cam.eye.z*1.24f+584.f*sstep(90.f,431.f,fs.cam.eye.z)))continue;
   if(d.site&&sites.changed){
    auto&g=sites.block[d.site];if(g.fall>0||g.pulse>0||g.wear>0){reacting.push_back(&d);continue;}
   }
   starts.push_back(4*d.offset);counts.push_back(6*d.count);if(!depth&&!cut)trianglesDrawn+=d.count*2;
  }
  if(!starts.empty()){
   zeros.resize(starts.size(),nullptr);glBindVertexArray(staticVA);
   glMultiDrawElementsBaseVertex(GL_TRIANGLES,counts.data(),GL_UNSIGNED_INT,zeros.data(),int(starts.size()),starts.data());
  }
  if(!reacting.empty()){
   auto&p=prog[depth?1:0][0];
   glBindVertexArray(staticVA);
   for(const Draw*d:reacting){
    const auto&b=sites.block[d->site];
    p.set("breaking",V4(b.box.mid().x,b.box.mid().y,b.fall,b.box.hi.z));
    p.set("dent",V4(b.contact,b.wear+b.pulse));
    glDrawElementsInstancedBaseVertex(GL_TRIANGLES,d->count*6,GL_UNSIGNED_INT,nullptr,1,d->offset*4);
    if(!depth&&!cut)trianglesDrawn+=d->count*2;
   }
   p.set("breaking",V4{});p.set("dent",V4{});
  }
 }
 void grove(const Camera&cam,const Frustum&fr,int cascade,bool cut){
  if(fs.zone|| (fs.book&&fs.grow<.19f))return;
  bool depth=cascade>=0;
  float focal=scene.w*.5f/tanf(cam.fov*.5f*D2R)*(cut?.46f:1.f);
  for(auto&b:bucket)b.clear();
  float farTrees=fs.quality==0?1230.f:1950.f;
  for(const Plant&t:stage->plants){
   V p=t.p+UP*(t.height*.48f);float dd=l2(p-cam.eye);
   if(!depth&&dd>sq(farTrees+.96f*cam.eye.z)&&!fs.book)continue;
   if(fs.book&&(abs(p.x-216)>1088||abs(p.y-236)>592))continue;
   V r=V(.84f,.84f,.78f)*(t.height*max(1.f,t.wide));
   if(!fr.has(p,r))continue;
   float sz=depth?t.height/texel[cascade]:t.height*focal/sqrtf(max(dd,.09f));
   if(!depth&&sz<2.1f)continue;
   sz*=depth?.53f:fs.quality==2?1.02f:fs.quality==1?.72f:.48f;
   int lod=sz>151?0:sz>60?1:sz>20?2:3;
   if(depth&&cascade==2)lod=3;
   int k=min(int(t.family),3)*4+lod;
   bucket[k].push_back(t);
  }
  glBindVertexArray(treeVA);glBindBuffer(GL_ARRAY_BUFFER,plBuffer);
  for(int i=0;i<16;i++)if(!bucket[i].empty()){
   auto&b=bucket[i];auto pm=stage->trees[i];
   int n=(int)b.size();
   glBufferData(GL_ARRAY_BUFFER,n*sizeof(Plant),b.data(),GL_STREAM_DRAW);
   glDrawElementsInstancedBaseVertex(GL_TRIANGLES,pm.second*6,GL_UNSIGNED_INT,nullptr,n,pm.first*4);
   if(!depth&&!cut){treesDrawn+=n;trianglesDrawn+=pm.second*2*n;}
  }
 }
 void traffic(){
  for(auto&a:actors)a.clear();
  if(fs.zone||fs.book)return;
  V eye0=fs.cam.eye;float t=fs.time;
  auto &ids=stage->ids;
  Frustum fr(fs.cam.vp);
  auto canSee=[&](V p,float r){return l2(p-fs.focus)<sq(49.f)||fr.has(p+UP,{r,r,r});};
  auto inst=[&](int id,V p,float heading,float scale,float phase,float parm=0.f,float speed=1.f){
   auto &o=stage->protos[id];
   if(!canSee(p,4.f))return;
   if(o.kind<3&&l2(p-eye0)<sq(22.f)&&ids.count(o.name+"_detail"))id=ids.at(o.name+"_detail");
   M tr=T(p)*Z(heading)*S(scale);
   actors[id].emplace_back(tr,V4(phase,speed,parm,float(o.kind)));
  };
  if(fs.crowds){
   for(auto&a:stage->walkers){
    float v=pmod(a.offset+t*a.speed,a.length);
    bool car=stage->protos[a.id].kind==3;
    V p=a.p+a.dir*v;
    if(l2(p-eye0)>sq(car?448.f:198.f)||!canSee(p,4))continue;
    // Continuous actors yield softly to a pedestrian at very close range.
    if(!car){
     P2 d=p.xy()-fs.focus.xy();float l=len(d);float span=fs.seat==0||fs.seat==3?2.96f:fs.seat>=0?2.0f:1.12f;
     if(fs.seat>=0){P2 b=unit(fs.velocity.xy());P2 rel=d-b*clamp(dot(b,d),-.93f,3.47f);l=min(l,len(rel));}
     if(l<span*2.43f&&abs(fs.focus.z-p.z)<2.7f){
      V normal={a.dir.y,-a.dir.x,0};float u=dot(normal,p-fs.focus);
      p+=normal*((u>0?1.f:-1.f)*max(0.f,span-abs(u))*(1-sstep(span*.89f,span*2.43f,l)));
     }
    }
    float size=a.size;
    if(l2(p-eye0)<sq(85.f))size*=.18f+.82f*sstep(.1f,2.3f,min(v,a.length-v));
    inst(a.id,p,a.angle,size,a.phase+a.rate*t);
   }
   for(auto&x:stage->fixed){
    V p={x.m[3],x.m[7],x.m[11]};if(l2(p-eye0)>sq(stage->protos[x.id].kind==3?255.f:116.f)||!canSee(p,2))continue;
    Instance in;memcpy(&in,x.m,64);in.rig.w=6;actors[x.id].push_back(in);
   }
   for(int j=0;j<19;j++){
    int k=(j*3+1)%8;float R=37.11f+1.22f*k;
    float l=84.39f,arc=PI*R,v=2.88f+(j%4)*.51f;
    float s=pmod(j*137.59f+13.f+v*t,2*l+2*arc),x,y,a;
    if(s<l){x=R;y=s-l*.5f;a=0;}
    else if(s<l+arc){a=(s-l)/R;x=R*cosf(a);y=l*.5f+R*sinf(a);}
    else if(s<2*l+arc){x=-R;y=l*.5f-(s-l-arc);a=PI;}
    else{a=PI+(s-2*l-arc)/R;x=R*cosf(a);y=-l*.5f+R*sinf(a);}
    V p={-265+x,74+y,.113f};if(l2(p-eye0)<sq(220.f))
     inst(ids.at("run"+to_string(j%6)),p,a,1+.043f*sinf(j*4.6f),t*TAU*v/2.447f+j*2.37f);
   }
  }
  if(l2(eye0-V(0,86,18))<sq(700.f)){
   for(int s:{-1,1})inst(ids.at("校园旗"),{s*4.7f,86,16.23f},-.12f,1.f,s*1.8f);
   inst(ids.at("校园旗"),{0,86,18.39f},-.1f,1.19f,0,1);
  }
  for(int a=0;a<4;a++)for(int j=-2;j<=2;j++){
   V o=a==0?V(0,90,14):a==1?V(0,398,38):a==2?V(612,382,25):V(-265,77,11);
   float an=t*(.153f+.008f*a)+j*.11f+a*.9f;
   float r=31+abs(j)*2.4f;
   V p=o+V(cosf(an)*r,sinf(an)*r*.75f,2.6f*sinf(an*2+j*.15f)+j*.5f);
   if(l2(p-eye0)<sq(312.f))inst(ids.at("纸雁"),p,an,1.3f,t*6.38f+j*.98f,1,.8f);
  }
 }
 void pedestrians(bool depth){
  glBindVertexArray(actorVA);glBindBuffer(GL_ARRAY_BUFFER,actBuffer);
  for(int k=0;k<int(actors.size());++k){
   auto&buf=actors[k];if(buf.empty())continue;
   auto &p=stage->protos[k];int n=int(buf.size());
   glBufferData(GL_ARRAY_BUFFER,n*64,buf.data(),GL_STREAM_DRAW);
   glDrawElementsInstancedBaseVertex(GL_TRIANGLES,p.count*6,GL_UNSIGNED_INT,nullptr,n,p.start*4);
   if(!depth){peopleDrawn+=n;trianglesDrawn+=n*p.count*2;}
  }
 }
 void hero(){
  if(dynamic.empty())return;
  glBindVertexArray(heroVA);glDrawArrays(GL_TRIANGLES,0,int(dynamic.size()));
 }
 void shadows(){
  bool reset=siteVersion!=stage->outside.sites.revision||prevQ!=fs.quality||prevMode!=(fs.book?3:fs.zone)||prevPhase!=fs.phase;
  siteVersion=stage->outside.sites.revision;
  prevMode=fs.book?3:fs.zone;prevQ=fs.quality;prevPhase=fs.phase;
  int bookSample=int(fs.turn*34)+int(fs.grow*11);
  if(fs.book&&bookFrame!=bookSample){reset=true;bookFrame=bookSample;}
  Camera cam=fs.cam;
  glEnable(GL_DEPTH_TEST);glDepthMask(1);glDisable(GL_BLEND);glColorMask(0,0,0,0);
  btex(2,leaf,GL_TEXTURE_2D_ARRAY);
  for(int i=0;i<4;i++){
   int sizes[3][4]={{1024,1024,1536,768},{2048,2048,3072,1024},{3072,3072,4096,2048}};
   int s=fs.book?(i==2?2048:512):sizes[fs.quality][i];
   V p=(i==3?fs.focus:(i==2?V(207,253,0):fs.focus));
   if(i<2){p.z*=.51f;p+=V(cam.fw.xy()*(i==0?14.f:48.f));}
   if(fs.book){p={212,226,20};}
   if(fs.zone){p=i==3?fs.focus:V(fs.zone==1?0:64,0,4);}
   if(i<3&&!reset&&!fs.book&&(i==2||len(center[i]-p)<radius[i]*(i==0?.36f:.31f)))continue;
   if(i<3&&!reset&&fs.book)continue;
   center[i]=p;shadow[i].fit(s,s,true);
   texel[i]=radius[i]*2.f/s;
   sh[i]=shadowSpace(p,light.sun,radius[i],i==2?2860.f:i==3?170.f:950.f);
   shadow[i].bind();glClearDepth(1.);glClear(GL_DEPTH_BUFFER_BIT);
   if(i<3){
    Frustum fr(sh[i]);shader(prog[1][0],cam,sh[i],true,false,false,s,s);buildings(fr,true,false);
    shader(prog[1][1],cam,sh[i],true,false,false,s,s);grove(cam,fr,i,false);
   }else if(!fs.book){
    shader(prog[1][0],cam,sh[i],true,false,false,s,s);hero();
    shader(prog[1][2],cam,sh[i],true,false,false,s,s);pedestrians(true);
   }
  }glColorMask(1,1,1,1);
 }
 void paint(Frame&dst,Camera cam,bool cut,bool reflection){
  dst.bind();bindTextures(reflection);glDisable(GL_BLEND);glDepthMask(1);glClearDepth(1.);glClear(GL_DEPTH_BUFFER_BIT);
  glDisable(GL_DEPTH_TEST);skyP.use();global(skyP,cam);skyP.ray(cam);fulltri();
  glEnable(GL_DEPTH_TEST);
  Frustum fr(cam.vp);
  auto use=[&](int n){shader(prog[0][n],cam,cam.vp,false,reflection,cut,dst.w,dst.h);};
  use(0);buildings(fr,false,cut);hero();
  if(!fs.zone){use(1);grove(cam,fr,-1,cut);if(!fs.book){use(2);pedestrians(false);}}
  if(!fs.zone&&!fs.book&&light.night>.055f){
   glDepthMask(0);glEnable(GL_BLEND);glBlendFuncSeparate(GL_ONE,GL_ONE,GL_ZERO,GL_ONE);
   lightP.use();lightP.set("vp",cam.vp);lightP.set("eye",cam.eye);lightP.set("night",light.night);lightP.set("focal",dst.w*.5f/tanf(.5f*D2R*cam.fov));
   glBindVertexArray(lightVA);glDrawArrays(GL_POINTS,0,int(stage->lamps.size()));glDisable(GL_BLEND);glDepthMask(1);
  }
  glDisable(GL_DEPTH_TEST);glBindFramebuffer(GL_FRAMEBUFFER,0);
 }
 void draw(FrameState state,int width,int height){
  fs=state;sw=width;shh=height;fs.cam.aspect=width/float(height);
  if(fs.cam.aspect>1.8f)fs.cam.fov=2.f*atanf(tanf(fs.cam.fov*D2R*.5f)*fs.cam.aspect/1.8f)/D2R;
  fs.cam.update();
  int tgt=fs.quality==0?612:fs.quality==1?864:1300;
#ifdef CAMPUS_SURVEY
  if(fs.quality==2)tgt=max(tgt,height);
#endif
  float sc=min(1.f,tgt/float(height));int w=max(8,int(width*sc)),h=max(8,int(height*sc));
  if(fs.quality==0){w=min(w,1192);h=int(w/fs.cam.aspect);}
  scene.fit(w,h,false,true);light.choose(fs.phase);
  trianglesDrawn=treesDrawn=peopleDrawn=0;
  if(!dynamic.empty()){glBindBuffer(GL_ARRAY_BUFFER,heroBuffer);glBufferData(GL_ARRAY_BUFFER,dynamic.size()*sizeof(WV),dynamic.data(),GL_STREAM_DRAW);}
  traffic();if(!fs.keepShadow)shadows();
  Camera cam=fs.cam;bool ref=!fs.book&&!fs.zone&&fs.quality>0&&cam.eye.x>139&&cam.eye.z<98&&cam.eye.x<1180;
  if(ref){
   mirror.fit(w/(fs.quality==2?2:3),h/(fs.quality==2?2:3),false,true);
   Camera mc=cam;mc.eye.z=.2f-cam.eye.z;mc.fw.z=-cam.fw.z;mc.up.x=-mc.up.x;mc.up.y=-mc.up.y;mc.update();
   paint(mirror,mc,true,false);btex(0,mirror.col);glGenerateMipmap(GL_TEXTURE_2D);
  }
  paint(scene,cam,false,ref);glViewport(0,0,width,height);
  btex(0,scene.col);glGenerateMipmap(GL_TEXTURE_2D);
  post.use();post.set("size",P2(float(w),float(h)));post.set("brightness",light.exposure*fs.exposure);
  post.set("night",light.night);post.set("sun",light.sun);post.set("quality",float(fs.quality));post.set("fly",fs.boost);
  post.set("clockTime",fs.time);post.set("vignette",fs.book?1.37f:.94f);post.set("fade",fs.fade);post.ray(cam);fulltri();
  glCheck("draw");
 }
};

