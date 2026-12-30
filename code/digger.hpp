// Included in Forms. Articulated miniature construction equipment, +Y forward.
 void digger(const Workshop&w,float t,bool lamps,bool cabView){
  V side={1,0,0};
  box({0,0,.49f},{1.61f,2.41f,.39f},AXLE);
  tire({0,0,.789f},UP,.832f,.0f,.255f,RUBBER,28);
  tire({0,0,.879f},UP,.859f,.622f,.083f,STEEL,30);
  for(int s:{-1,1}){
   float x=s*.867f;
   auto under=local(T(x,0,.408f));
   under.box({},{.476f,2.36f,.605f},RUBBER);
   for(int j=-3;j<=3;j++){
    float r=abs(j)==3?.315f:.192f;
    auto wheel=under.local(T(0,j*.38f,r-.32f)*X(-w.track[s>0]/r));
    wheel.tire({},side,r,.06f,.492f,AXLE,16);
    wheel.tire({s*.256f,0,0},side,r*.79f,.057f,.024f,STEEL,14);
    wheel.rod({s*.26f,0,0},{s*.29f,0,0},r*.325f,INK);
    if(abs(j)==3)for(int k=0;k<5;k++)wheel.local(X(k*TAU/5)).rod({s*.26f,.146f,0},{s*.30f,.146f,0},.028f,HONEY,6);
   }
   // Equal spacing on both straight spans and half circles. The two belts
   // have separate arc-length phases, so a pivot turn reverses one belt.
   constexpr float L=2.28f,R=.356f,A=PI*R,loop=2*(L+A);
   for(int j=0;j<32;j++){
    float u=pmod(loop*j/32+w.track[s>0],loop),y,z,a;
    if(u<L){y=u-L/2;z=R;a=0;}
    else if(u<L+A){a=-(u-L)/R;y=L/2-R*sinf(a);z=R*cosf(a);}
    else if(u<2*L+A){a=-PI;y=1.5f*L+A-u;z=-R;}
    else{a=-PI-(u-2*L-A)/R;y=-L/2-R*sinf(a);z=R*cosf(a);}
    auto pad=under.local(T(0,y,z)*X(a));
    pad.box({},{.551f,.203f,.079f},AXLE);pad.box({0,0,.044f},{.506f,.05f,.035f},RUBBER);
   }
   under.box({s*.279f,0,.116f},{.045f,1.661f,.23f},INK);
   for(int j=0;j<4;j++)under.box({s*.31f,-.65f+j*.44f,.115f},{.02f,.197f,.054f},STEEL);
   for(float z:{.596f,.864f})box({s*1.124f,.22f,z},{.23f,.62f,.062f},STEEL);
  }
  auto deck=local(Z(-w.swivel));
  deck.bevel({0,0,1.074f},{2.286f,2.872f,.361f},.079f,HONEY);
  deck.box({0,0,.968f},{2.31f,2.854f,.092f},INK);
  deck.bevel({0,-.956f,1.51f},{2.279f,1.314f,.842f},.135f,HONEY);
  deck.bevel({.575f,.199f,1.381f},{1.07f,1.205f,.428f},.079f,TANGERINE);
  deck.bevel({0,-1.619f,1.55f},{2.075f,.054f,.412f},.021f,INK);
  for(int s:{-1,1}){
   deck.box({.932f*s,-1.657f,1.568f},{.165f,.033f,.119f},lamps?TAIL:RUBY);
   deck.box({1.15f*s,-.917f,1.52f},{.022f,.838f,.408f},INK);
   deck.badgeN({.0f,-1.66f,1.564f},.144f,HONEY);
   for(int j=0;j<4;j++){
    deck.local(T(s*(.296f+j*.131f),-1.654f,1.53f)*Y(s*.54f)).box({},{.072f,.024f,.249f},HONEY);
    deck.box({s*1.163f,-.937f,1.409f+j*.074f},{.009f,.702f,.023f},STEEL);
   }
  }
  deck.rod({.695f,-.812f,1.83f},{.695f,-.812f,2.28f},.078f,AXLE,12);
  deck.rod({.695f,-.812f,2.28f},{.695f,-.907f,2.363f},.075f,RUBBER);
  for(int k=0;k<6;k++)deck.box({.123f+k*.069f,-1.053f,1.937f},{.031f,.548f,.018f},INK);
  // Open cabin and safety rails; in first person the operator's actual seat
  // is used, not a second camera floating above the roof.
  auto cab=deck.local(T(-.536f,.494f,1.248f));
  cab.bevel({0,.04f,.012f},{1.025f,1.59f,.164f},.048f,AXLE);
  cab.bevel({0,.02f,1.639f},{1.127f,1.702f,.156f},.06f,HONEY);
  cab.box({0,0,1.54f},{1.058f,1.65f,.068f},INK);
  cab.box({0,-.65f,.82f},{.98f,.065f,1.495f},TEAL);
  cab.box({0,-.112f,.335f},{.686f,.567f,.233f},INK);
  cab.box({0,-.42f,.669f},{.661f,.146f,.655f},NAVY);
  for(int s:{-1,1}){
   cab.rod({s*.467f,.75f,.07f},{s*.467f,.603f,1.529f},.045f,INK);
   cab.rod({s*.469f,-.699f,.07f},{s*.469f,-.699f,1.529f},.064f,INK);
   cab.box({s*.469f,0,.312f},{.073f,1.439f,.269f},HONEY);
   cab.rod({s*.476f,-.673f,.978f},{s*.476f,.667f,.978f},.027f,AXLE);
   cab.box({s*.378f,.872f,1.532f},{.279f,.136f,.16f},INK);
   cab.box({s*.378f,.947f,1.537f},{.208f,.028f,.111f},lamps?HEAD:SNOW);
   cab.rod({s*.318f,.236f,.33f},{s*.252f,.325f,.66f},.028f,CHROME);
   cab.ball({s*.252f,.325f,.669f},{.05f,.052f,.074f},RUBBER);
   cab.rod({s*.364f,.656f,1.363f},{s*.66f,.768f,1.271f},.018f,INK);
   cab.bevel({s*.657f,.768f,1.21f},{.129f,.072f,.253f},.023f,AXLE);
  }
  cab.box({0,.648f,.271f},{.918f,.151f,.36f},AXLE);
  cab.box({0,.584f,.445f},{.618f,.145f,.107f},INK);
  for(int i=0;i<5;i++)cab.box({-.21f+i*.108f,.505f,.458f},{.069f,.018f,.026f},i<3?MINT:AMBER);
  cab.rod({-.243f,-.519f,1.686f},{-.243f,-.519f,1.769f},.111f,INK,14);
  cab.cylinder({-.243f,-.519f,1.769f},{-.243f,-.519f,1.945f},.089f,.076f,sinf(t*10.f)>.04f?LIGHT:TANGERINE,14);
  auto hydraulic=[&](V a,V b,float r){
   V c=lerp(a,b,.59f);
   deck.rod(a,c,r,AXLE,12);deck.rod(c,b,r*.63f,CHROME,11);
   deck.rod(lerp(a,b,.541f),c,r*1.077f,HONEY,11);
   for(auto p:{a,b})deck.rod(p-side*r*1.22f,p+side*r*1.22f,r*1.1f,STEEL,10);
  };
  auto section=[&](V a,V b,float w,float h,int col){
   auto d=b-a;auto g=deck.local(T((a+b)*.5f)*X(atan2f(d.z,d.y)));
   g.bevel({},{w,len(d)+.106f,h},.066f,col);
   for(int s:{-1,1}){
    g.box({s*w*.5f,0,0},{.022f,len(d)*.57f,h*.354f},TANGERINE);
    g.box({s*(w*.5f+.014f),0,0},{.016f,len(d)*.38f,h*.226f},INK);
   }
  };
  Linkage k(w.cycle);auto a=k.pivot,b=k.knee,d=k.tip;
  V middle=lerp(a,b,.48f)+UP*.387f;
  section(a,middle,.414f,.495f,HONEY);section(middle,b,.415f,.457f,HONEY);
  section(b,d,.316f,.357f,HONEY);
  for(int s:{-1,1}){
   V off=side*(s*.263f);
   hydraulic(a+off+V(0,.472f,.011f),middle+off-UP*.087f,.087f);
   deck.rod(a+off*.798f,middle+off*.8f+UP*.177f,.022f,INK);
   deck.rod(middle+off*.8f+UP*.177f,b+off*.775f+UP*.146f,.022f,INK);
  }
  hydraulic(middle+UP*.246f,lerp(b,d,.286f)+UP*.196f,.092f);
  hydraulic(b+V(0,.232f,.069f),d+X(k.bite).lin({0,.371f,.091f}),.076f);
  for(V p:{a,b,d}){
   deck.rod(p-side*.229f,p+side*.229f,.161f,AXLE,15);
   deck.rod(p-side*.249f,p+side*.249f,.095f,CHROME,12);
  }
  // Deep open scoop with turned side cheeks, a rolled edge and five teeth.
  auto scoop=deck.local(T(d)*X(k.bite));V lip[]={{0,-.19f,.034f},{0,-.332f,-.361f},{0,-.222f,-.676f},{0,.06f,-.827f},{0,.593f,-.749f},{0,.249f,-.128f}};
  for(int j=0;j<4;j++)scoop.quad(lip[j]-side*.548f,lip[j+1]-side*.548f,lip[j+1]+side*.548f,lip[j]+side*.548f,AXLE);
  for(int s:{-1,1})for(int j=1;j<5;j++){
   V o=side*(s*.549f);scoop.tri(lip[0]+o,lip[j]+o,lip[j+1]+o,STEEL);
   scoop.rod(lip[j-1]+o,lip[j]+o,.029f,RUBBER);
  }
  scoop.rod(lip[4]-side*.58f,lip[4]+side*.58f,.062f,STEEL);
  for(int j=-2;j<=2;j++)scoop.cylinder({j*.231f,.505f,-.776f},{j*.231f,.796f,-.735f},.095f,.034f,TANGERINE,5);
 }
 void toyLauncher(float flash){
  V f(0,1,0);
  cylinder(f*(-.36f),f*.612f,.108f,.116f,TEAL,20);
  cylinder(f*(-.512f),f*(-.314f),.179f,.122f,TANGERINE,18);
  tire(f*(-.512f),f,.175f,.127f,.055f,INK);
  cylinder(f*.601f,f*.787f,.151f,.137f,HONEY,20);
  tire(f*.795f,f,.151f,.087f,.06f,INK);
  rod(f*.802f,f*.807f,.089f,flash>0?LIGHT:DARK,16);
  for(float y:{-.271f,-.07f,.215f,.533f,.7f})tire(f*y,f,.13f,.105f,.045f,y>.4f?HONEY:AXLE);
  for(float y:{.261f,.481f})box({0,y,-.158f},{.089f,.109f,.162f},INK);
  box({0,.255f,.137f},{.118f,.25f,.063f},INK);
  box({0,.242f,.185f},{.085f,.181f,.041f},HONEY);
  for(int i:{-1,1})box({i*.114f,.064f,0},{.016f,.161f,.035f},MINT);
  if(flash>0)ball(f*.874f,V(.149f,.287f,.149f)*sat(flash/.13f),LIGHT);
 }
 void pixelPack(float t,bool marked){
  bevel({},{.347f,.146f,.232f},.034f,TEAL);
  for(int k:{-1,1})box({.132f*k,0,0},{.053f,.159f,.237f},HONEY);
  box({0,-.081f,0},{.172f,.028f,.142f},INK);
  // Dot matrix 'C4', no real device components.
  int rows[]={0b1110101,0b1000101,0b1000111,0b1000001,0b1110001};
  for(int y=0;y<5;y++)for(int x=0;x<7;x++)if((rows[y]>>(6-x))&1)
    box({(x-3)*.018f,-.103f,(2-y)*.02f},{.016f,.016f,.018f},marked?LIGHT:MINT);
  box({0,0,.126f},{.15f,.051f,.028f},!marked||sinf(7*t)>.09f?AMBER:TAIL);
 }
