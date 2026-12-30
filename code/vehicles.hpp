// Included in Forms. Axles use +X, nose +Y, metres (shared with the rider rig).
 void trailBike(float spin,float steer,float crank,bool brake,bool lamps){
  V dx={1,0,0},bb={0,-.029f,.307f},saddle={0,-.159f,.897f},fork={0,.429f,.869f};
  V rear={0,-.538f,.344f};
  auto front=local(T(0,.558f,.344f)*Z(-steer));
  for(int k:{0,1}){
   auto g=k?front.local(X(spin)):local(T(rear)*X(spin));
   g.tire({},dx,.341f,.298f,.056f,RUBBER,36);
   g.tire({},dx,.306f,.281f,.038f,AXLE,32);
   g.tire({},dx,.318f,.311f,.058f,SAND,36);
   g.rod(dx*(-.088f),dx*.088f,.024f,STEEL,10);
   g.tire(dx*(-.051f),dx,.108f,.073f,.006f,CHROME,18);
   for(int j=0;j<24;j++){
    float a=TAU*j/24.f;V spoke={0,sinf(a),cosf(a)};
    g.rod(dx*(j%2?.041f:-.041f),spoke*.288f,.0025f,STEEL,4);
    if(j%12==1)g.rod(spoke*.194f,spoke*.259f,.009f,AMBER,4);
   }
  }
  for(int j:{-1,1}){
   V side=dx*(j*.071f);
   rod(bb+side,rear+side,.018f,TEAL);
   rod({j*.025f,-.133f,.756f},rear+side,.015f,JADE);
   front.rod(side,{j*.066f,-.065f,.301f},.026f,AXLE);
   front.rod({j*.066f,-.064f,.290f},{j*.061f,-.101f,.425f},.019f,CHROME);
   front.rod({j*.061f,-.101f,.425f},{0,-.117f,.432f},.033f,AXLE);
   front.rod({j*.066f,-.04f,.147f},{j*.066f,-.053f,.241f},.028f,HONEY);
  }
  rod(bb,saddle,.025f,AXLE);rod(bb,{0,-.13f,.757f},.037f,JADE,10);
  rod(bb,{0,.442f,.759f},.043f,JADE,10);
  rod({0,.084f,.414f},{0,.245f,.569f},.045f,HONEY,10);
  rod({0,-.12f,.723f},fork,.028f,JADE);
  rod({0,.46f,.747f},fork,.044f,TEAL);
  rod(fork,{0,.389f,1.058f},.02f,AXLE);
  rod({0,.39f,1.045f},{0,.517f,1.074f},.018f,STEEL);
  rod({0,.134f,.535f},{0,.047f,.659f},.042f,CREAM,12);
  rod({0,.05f,.656f},{0,.032f,.683f},.027f,CORAL);
  ball(saddle,{.1f,.133f,.041f},INK);ball({0,-.069f,.894f},{.06f,.113f,.031f},AXLE);
  bevel({0,-.27f,.872f},{.087f,.042f,.037f},.011f,brake||lamps?TAIL:RED);
  rod(bb-dx*.112f,bb+dx*.112f,.048f,AXLE);
  tire(bb+dx*.085f,dx,.108f,.064f,.019f,STEEL,20);
  tire(rear+dx*.085f,dx,.056f,.017f,.02f,CHROME,18);
  auto bar=local(T(0,.517f,1.074f)*Z(-steer));
  for(int j:{-1,1}){
   rod(bb+V(.087f,0,j*.108f),rear+V(.087f,0,j*.056f),.008f,INK,5);
   V end=bb+V(.105f*j,j*.162f*cosf(crank),j*.162f*sinf(crank));
   rod(bb+dx*(.105f*j),end,.018f,AXLE);
   bevel(end+dx*(.054f*j),{.104f,.105f,.023f},.008f,INK);
   box(end+V(.055f*j,-.053f,0),{.074f,.005f,.013f},AMBER);
   bar.rod({},{.241f*j,-.113f,0},.017f,STEEL);
   bar.rod({.235f*j,-.113f,0},{.369f*j,-.118f,0},.023f,INK);
   bar.rod({.233f*j,-.098f,0},{.337f*j,-.063f,-.024f},.008f,CHROME);
   bar.rod({.228f*j,-.096f,0},{.173f*j,.102f,-.11f},.005f,INK,4);
   bar.rod({.173f*j,.102f,-.11f},{.034f*j,-.077f,-.283f},.005f,INK,4);
  }
  bar.bevel({0,.015f,0},{.093f,.098f,.06f},.019f,INK);
  bar.box({0,.065f,0},{.079f,.009f,.046f},lamps?HEAD:CREAM);
 }

 // Two-seat open-top roadster. Separate fenders leave real space for the moving wheels.
 void roadster(float spin,float steer,bool brake,bool lamps){
  int paint=HONEY;
  bevel({0,-.021f,.301f},{1.482f,3.508f,.247f},.091f,AXLE);
  bevel({0,0,.453f},{1.324f,3.54f,.381f},.103f,paint);
  bevel({0,-.117f,.641f},{1.38f,1.775f,.084f},.037f,INK);
  bevel({0,-1.353f,.692f},{1.681f,1.024f,.341f},.11f,paint);
  bevel({0,1.189f,.627f},{1.615f,1.274f,.254f},.083f,paint);
  bevel({0,1.678f,.384f},{1.713f,.366f,.331f},.091f,paint);
  bevel({0,-1.7f,.424f},{1.769f,.351f,.347f},.102f,paint);
  bevel({0,-1.876f,.565f},{1.546f,.084f,.176f},.036f,INK);
  bevel({0,-1.882f,.264f},{1.426f,.079f,.138f},.024f,AXLE);
  bevel({0,1.869f,.356f},{1.106f,.045f,.219f},.018f,INK);
  for(int j=0;j<4;j++)box({0,1.895f,.277f+j*.045f},{.89f+.044f*j,.018f,.01f},STEEL);
  bevel({0,-1.932f,.495f},{.407f,.031f,.13f},.009f,INDIGO);
  badgeN({0,-1.952f,.495f},.075f,SNOW);
  local(T(0,1.843f,.609f)*Z(PI)).badgeN({},.054f,STEEL);
  box({0,-1.929f,.618f},{1.113f,.018f,.023f},brake||lamps?TAIL:RUBY);
  for(int j:{-1,1}){
   float sign=float(j);
   for(int k:{-1,1}){
    float axle=k*1.124f;
    auto g=local(T(sign*.763f,axle,.318f)*Z(k>0?-steer:0));
    g.wheel(.312f,.213f,spin,false);
    g.tire({.116f*sign,0,0},{1,0,0},.236f,.214f,.021f,STEEL,22);
    g.rod({.133f*sign,0,0},{.151f*sign,0,0},.056f,paint,12);
    for(int i=0;i<14;i++){
     float a=(i-1)*PI/12.f,b=a+PI/12.f;
     auto pt=[&](float u,float r,float x){return V(sign*x,axle+cosf(u)*r,.318f+r*sinf(u));};
     quad(pt(a,.347f,.898f),pt(b,.347f,.898f),pt(b,.454f,.875f),pt(a,.454f,.875f),paint);
     quad(pt(a,.454f,.875f),pt(b,.454f,.875f),pt(b,.459f,.567f),pt(a,.459f,.567f),paint);
     quad(pt(a,.341f,.897f),pt(b,.341f,.897f),pt(b,.34f,.602f),pt(a,.34f,.602f),INK);
    }
   }
   bevel({sign*.761f,-.04f,.522f},{.226f,1.446f,.576f},.088f,paint);
   bevel({sign*.827f,-.065f,.24f},{.155f,1.471f,.118f},.037f,INK);
   bevel({sign*.794f,-.883f,.611f},{.177f,.363f,.231f},.072f,paint);
   box({sign*.866f,-.536f,.67f},{.026f,.21f,.033f},STEEL);
   local(T(sign*.874f,-.488f,.429f)*X(.48f)).bevel({},{.034f,.306f,.125f},.013f,TEAL);
   rod({sign*.78f,.454f,.813f},{sign*.968f,.396f,.899f},.022f,INK);
   bevel({sign*.963f,.392f,.899f},{.207f,.155f,.121f},.042f,paint);
   box({sign*.963f,.316f,.899f},{.149f,.016f,.074f},STEEL);
   bevel({.354f*sign,-.227f,.527f},{.555f,.566f,.227f},.086f,INK);
   auto seat=local(T(.354f*sign,-.528f,.788f)*X(.158f));
   seat.bevel({},{.574f,.189f,.679f},.073f,INK);
   seat.bevel({0,.051f,0},{.436f,.104f,.484f},.046f,COCOA);
   seat.bevel({0,-.021f,.382f},{.324f,.202f,.236f},.061f,INK);
   seat.box({0,-.124f,.392f},{.253f,.007f,.024f},paint);
   for(int k:{-1,1})rod({sign*.354f+.176f*k,-.817f,.825f},{sign*.354f+.176f*k,-.855f,1.107f},.029f,STEEL);
   rod({sign*.177f,-.855f,1.107f},{sign*.528f,-.855f,1.107f},.029f,STEEL);
   rod({.749f*sign,.625f,.737f},{.65f*sign,.291f,1.352f},.033f,INK);
   rod({.764f*sign,.628f,.747f},{.665f*sign,.292f,1.347f},.016f,paint);
   bevel({sign*.639f,1.771f,.618f},{.382f,.19f,.158f},.041f,INK);
   rod({sign*.476f,1.868f,.601f},{sign*.781f,1.869f,.652f},.021f,lamps?HEAD:SNOW,8);
   rod({sign*.686f,1.868f,.571f},{sign*.791f,1.868f,.597f},.012f,AMBER,6);
   bevel({sign*.568f,-1.93f,.569f},{.372f,.041f,.104f},.018f,brake||lamps?TAIL:RUBY);
   tire({sign*.576f,-1.91f,.244f},{0,1,0},.071f,.052f,.09f,STEEL,14);
   box({sign*.132f,-1.359f,.866f},{.182f,.862f,.011f},TEAL);
   box({sign*.132f,1.188f,.759f},{.182f,1.059f,.01f},TEAL);
   box({sign*.556f,-1.716f,.902f},{.069f,.114f,.192f},STEEL);
  }
  bevel({0,-1.729f,1.002f},{1.681f,.212f,.064f},.021f,INK);
  rod({-.664f,.291f,1.352f},{.664f,.291f,1.352f},.027f,INK);
  bevel({0,.473f,.776f},{1.503f,.394f,.276f},.062f,INK);
  bevel({-.354f,.297f,.914f},{.402f,.144f,.106f},.046f,AXLE);
  box({-.354f,.222f,.921f},{.314f,.012f,.062f},COOL);
  box({0,.257f,.861f},{.174f,.075f,.154f},STEEL);
  rod({-.354f,.369f,.716f},{-.354f,.128f,.941f},.034f,AXLE);
  auto wheel0=local(T(-.354f,.128f,.941f)*X(-.43f)*Y(-steer*2.14f));
  wheel0.ring({},.149f,.026f,RUBBER,24);
  for(int j=0;j<3;j++)wheel0.rod({},{.143f*sinf(j*TAU/3),0,-.143f*cosf(j*TAU/3)},.015f,STEEL);
  wheel0.rod({0,-.041f,0},{0,.041f,0},.052f,INK,12);
  wheel0.badgeN({0,-.044f,0},.036f,paint);
 }

