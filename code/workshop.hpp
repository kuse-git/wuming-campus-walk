#pragma once
// The workshop is a temporary play layer, never serialized in the player's save.
constexpr int EXCAVATOR=4, NUMBER_RIDES=4;
enum Tool {FREE_HANDS,ROCKET,PACK};
struct ModelTag { int id;V p,n; };
struct ToyShot {V from,end,point;int id;float age,duration;};
struct Chip {V p,v;float scale,age,duration;int color;float floor;int seed;};
struct Workshop{
 bool enabled=false;
 Tool tool=FREE_HANDS;
 float swivel=0,cycle=0,cool=0,shake=0,flash=0,restore=0;
 float track[2]={};
 bool fired=false,waitRelease=false;
 SurveyHit focus;
 vector<ModelTag> tags;
 vector<ToyShot> shots;
 vector<Chip> chips;
 static constexpr int limit=6;
 bool has(int key)const{for(auto&v:tags)if(v.id==key)return true;return false;}
 void resetEffects(){tags.clear();shots.clear();chips.clear();cool=shake=flash=cycle=0;waitRelease=false;fired=false;focus={};}
 void emit(V pos,int count,float kick,float scale,float floor,int tag){
  if(chips.size()>=640)return;
  count=min(count,640-int(chips.size()));
  const int col[]={SAND,CREAM,TANGERINE,RUBY,CHROME,STEEL,AXLE,AMBER};
  for(int k=0;k<count;k++){
   int si=(k+27)*83+tag*127+int(chips.size());
   float a=rand01(si+3)*TAU,h=rand01(si+7);
   V v=V(dir(a)*(.7f+rand01(si)*kick),(.17f+h)*kick*.89f);
   chips.push_back({pos,v,scale*(.225f+.855f*rand01(si+1)),0,.62f+rand01(si+2)*1.24f,col[si&7],floor,si});
  }
 }
};
// All members of the excavator use this shared 3D linkage. Art, reticle and
// contact all turn about the same slew bearing, including in cab view.
struct Linkage {
 V pivot,knee,tip,teeth;float bite,reach;
 explicit Linkage(float t){
  float stretch=sstep(.03f,.46f,t)*(1-sstep(.7f,1.f,t));
  float sweep=sstep(.40f,.68f,t)*(1-sstep(.74f,.995f,t));
  float lift=sstep(0.f,.22f,t)*(1-sstep(.22f,.54f,t));
  pivot={.34f,.26f,1.43f};
  float a=.89f-.38f*stretch+.32f*lift-.31f*sweep;
  float b=-1.75f+1.024f*stretch-.15f*sweep;
  knee=pivot+V(0,2.82f*cosf(a),2.82f*sinf(a));
  bite=-.26f+.87f*stretch-1.09f*sweep;
  float clear=.08f-.654f*sinf(bite)+.73f*cosf(bite);
  if(knee.z+2.33f*sinf(b)<clear)b=asinf(clamp((clear-knee.z)/2.33f,-1.f,1.f));
  tip=knee+V(0,2.33f*cosf(b),2.33f*sinf(b));
  teeth=tip+X(bite).lin({0,.654f,-.73f});
  reach=teeth.y;
 }
};
