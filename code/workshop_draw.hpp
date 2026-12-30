// Game drawing methods, geometry in the same world as the avatar and vehicles.
 void drawWorkshop(Forms&root,const FrameState&view){
  auto&cam=view.cam;
  if(equipped()){
   bool launch=work.tool==ROCKET;
   M hand;
   if(playFirst()){
    V f=cam.fw,u=cam.u(),r=cam.right();
    float rise=.014f*sinf(stepClock*2)*move+.007f*sinf(time*2.4f);
    V shift=launch?V(.279f,.537f,-.234f):V(.299f,.672f,-.162f);
    shift.z+=rise+.042f*sat(work.flash/.13f);
    shift.y-=(launch?.066f:.024f)*sat(work.flash/.13f);
    hand=T(cam.eye)*basis(r,f,u)*T(shift);
    auto arms=root.local(hand);
    for(int i:{-1,1}){
     V palm=launch?V(i<0?-.046f:.033f,i<0?.451f:.223f,-.159f):V(.132f*i,-.008f,-.067f);
     V elbow={i*.225f-.18f,-.306f,-.371f};
     arms.cylinder(elbow,palm,.08f,.051f,pref.suit==0?RED:pref.suit==1?JADE:INDIGO,12);
     arms.ball(palm,{.073f,.062f,.069f},SKIN,12,7);
    }
   }else{
    M torso=T(player)*Z(-facing);
    if(launch)hand=torso*T(.271f,0,1.491f)*X(pitch)*T(0,-work.flash*.242f,.019f);
    else hand=torso*T(0,.45f,1.29f+.36f*sinf(pitch))*X(.2f);
   }
   auto equipment=root.local(hand);
   if(launch)equipment.toyLauncher(work.flash);else equipment.pixelPack(time,false);
  }
  for(auto&tag:work.tags){
   V front=-tag.n;V right=unit(cross(front,abs(front.z)>.91f?V(0,1,0):UP));
   auto plate=root.local(T(tag.p)*basis(right,front,cross(right,front)));
   plate.pixelPack(time,true);
   if(!cinema){
    float z=.41f+.064f*sinf(time*4.f);
    plate.tire({0,-.12f,0},{0,1,0},z,z-.022f,.016f,AMBER,28);
    plate.tire({0,-.118f,0},{0,1,0},.279f,.264f,.013f,MINT,24);
   }
  }
  for(auto&v:work.shots){
   V f=unit(v.end-v.from),r=unit(cross(f,abs(f.z)>.97f?V(0,1,0):UP));
   auto a=root.local(T(v.point)*basis(r,f,cross(r,f)));
   a.cylinder({0,-.23f,0},{0,.137f,0},.102f,.127f,SKYBRIGHT,12);
   a.cylinder({0,.137f,0},{0,.342f,0},.13f,.017f,AMBER,12);
   float tail=min(2.6f,len(v.point-v.from));
   a.cylinder({0,-tail,0},{0,-.20f,0},.003f,.092f,LIGHT,10);
   for(int j=0;j<14;j++){
    float q=pmod(time*4.2f+j/14.f,1.f);
    a.ball({sinf(4.f*j)*q*.2f,-q*tail*1.67f,cosf(j*8.f)*q*.205f},V(.048f,.117f,.048f)*(1.f-q),j%2?LIGHT:MINT,5,3);
   }
  }
  if(digging()&&!cinema){
   const auto&v=work.focus;
   V c=v.point;bool ok=sites().available(v.id);
   if(!v.surface)c.z=stage->outside.floor(c.xy(),player.z+.5f).z+.064f;
   root.tire(c+(v.surface?v.normal*.063f:UP*.044f),v.surface?v.normal:UP,.59f,.544f,.015f,ok?AMBER:SKYBRIGHT,30);
   root.tire(c+(v.surface?v.normal*.077f:UP*.046f),v.surface?v.normal:UP,.46f,.452f,.019f,ok?WARM:SKYBRIGHT,30);
  }
  for(auto&f:work.chips){
   if(l2(f.p-cam.eye)>sq(310.f))continue;
   float s=f.scale*(1-sstep(.41f,1.f,f.age/f.duration));
   if(s<.006f)continue;
   root.local(T(f.p)*Z(f.seed+f.age*7.86f)*X(f.age*(4.4f+rand01(f.seed)*8))).box({},V(1,.556f,.782f)*s,f.color);
  }
  // Scattered decorative fragments lie below the player's step height.
  if(sites().changed)for(int id=1;id<SiteMap::count;id++){
   const auto&b=sites().block[id];if(!b.faces)continue;
   if(b.fall<=0){
    if(b.wear>0&&l2(b.contact-cam.eye)<sq(116.f)){
     for(int k=0;k<12;k++){
      float t=TAU*k/12;
      auto n=V(dir(t)*.23f,sinf(t)*.3f);
      root.local(T(b.contact+n)*Z(t)*Y(t*.4f)).box({},{.143f,.143f,.42f},k%3?AXLE:HONEY);
     }
    }
    continue;
   }
   auto m=b.box.mid(),r=b.box.half();if(l2(m-cam.eye)>sq(300.f))continue;
   float f=sstep(.45f,.99f,b.fall);
   if(f>0)for(int j=0;j<62;j++){
    int seed=91*id+j*7;
    V p={m.x+(rand01(seed)-.5f)*r.x*1.85f,m.y+(rand01(seed+1)-.5f)*r.y*1.85f,.109f};
    if(l2(p-cam.eye)>sq(211.f))continue;
    float l=.3f+rand01(seed+2)*1.84f;
    root.local(T(p)*Z(rand01(seed+4)*PI)*X(rand01(seed+6)*.09f)).box({},V(l,.312f*l,.07f+rand01(seed+3)*.152f)*f,j%4==0?RUBY:j%3?SAND:STEEL);
   }
  }
 }
