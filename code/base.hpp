#pragma once
#define SDL_MAIN_HANDLED
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include "SDL.h"
#include "SDL_opengl.h"
#include "stb_image.h"
#include "stb_image_write.h"
extern "C" { int stb_vorbis_decode_filename(const char*,int*,int*,short**); }
#include <cstdio>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <memory>
#include <numeric>
#include <vector>
#include <map>
#include <array>
#include <unordered_map>
#include <cmath>
#include <limits>
#include <chrono>
#include <string>
#include <stdexcept>
#include <cstdarg>
#include <random>
#include <cstdint>
#include <utility>
#include <set>
#include <cstring>
#include <filesystem>
#undef near
#undef far
#undef small
#undef interface
using namespace std;
namespace fs=std::filesystem;
static ofstream logf3;
static void say(const string &s){if(logf3)logf3<<s<<"\n"<<flush;}
static string fmt(const char* s,...){char a[2048];va_list l;va_start(l,s);vsnprintf(a,sizeof a,s,l);va_end(l);return a;}
static void check(bool b,const string&s){if(!b){say("ERROR "+s);throw runtime_error(s);}}
static string readText(string path){ifstream in(fs::u8path(path),ios::binary);check(in.good(),"Missing "+path);return string(istreambuf_iterator<char>(in),{});}
static double nowS(){return double(SDL_GetPerformanceCounter())/double(SDL_GetPerformanceFrequency());}
constexpr float PI=3.14159265358979323846f,TAU=2*PI,D2R=PI/180.f;
inline float sat(float a){return clamp(a,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float mix(float a,float b,float v){return a+(b-a)*v;}
inline float sstep(float a,float b,float t){float x=sat((t-a)/(b-a));return x*x*(3.f-2.f*x);}
inline float damp(float k,float dt){return 1.f-expf(-k*dt);}
inline float turn(float a,float b,float t){return a+remainderf(b-a,TAU)*t;}
inline float approach(float old,float target,float diff){return old+clamp(target-old,-diff,diff);}
inline float pmod(float a,float b){return a-floorf(a/b)*b;}
inline float rand01(int seed){uint32_t h=seed*0x9e3779b9u+0x811c9dc5u;h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;return (h>>8)*(1.0f/16777216.0f);}
struct P2{
 float x=0,y=0;
 constexpr P2()=default;constexpr P2(float X,float Y):x(X),y(Y){}
 P2 operator+(P2 b)const{return{x+b.x,y+b.y};}P2 operator-(P2 b)const{return{x-b.x,y-b.y};}P2 operator-()const{return{-x,-y};}
 P2 operator*(float t)const{return{x*t,y*t};}P2 operator/(float t)const{return *this*(1.f/t);}
 P2& operator+=(P2 p){return *this=*this+p;} P2& operator-=(P2 p){return *this=*this-p;}P2& operator*=(float t){return *this=*this*t;}
};
struct V{
 float x=0,y=0,z=0;
 constexpr V()=default;constexpr V(float X,float Y,float Z=0):x(X),y(Y),z(Z){}
 constexpr V(P2 p,float Z=0):x(p.x),y(p.y),z(Z){}
 P2 xy()const{return{x,y};}
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};} V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator-()const{return{-x,-y,-z};}V operator*(float t)const{return{x*t,y*t,z*t};}
 V operator/(float t)const{return *this*(1.f/t);}
 V& operator+=(V p){return *this=*this+p;} V& operator-=(V p){return *this=*this-p;} V& operator*=(float t){return *this=*this*t;}
 float&operator[](int i){return (&x)[i];}
};
struct V4{float x=0,y=0,z=0,w=0;V4()=default;V4(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}V4(V v,float a):x(v.x),y(v.y),z(v.z),w(a){} };
static_assert(sizeof(V)==12&&sizeof(V4)==16);
inline V operator*(float t,V v){return v*t;}
inline P2 operator*(float t,P2 v){return v*t;}
inline float dot(P2 a,P2 b){return a.x*b.x+a.y*b.y;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float cross(P2 a,P2 b){return a.x*b.y-a.y*b.x;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-a.y*b.x};}
template<typename T> inline float l2(T a){return dot(a,a);}
template<typename T> inline float len(T a){return sqrtf(l2(a));}
template<typename T> inline T unit(T a){return a*(1.f/max(len(a),1e-8f));}
template<typename T> inline T lerp(T a,T b,float t){return a+(b-a)*t;}
inline V vmin(V a,V b){return{min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V vmax(V a,V b){return{max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline V vmul(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
inline V vabs(V a){return {fabsf(a.x),fabsf(a.y),fabsf(a.z)};}
inline P2 dir(float a){return{sinf(a),cosf(a)};}
inline P2 rightward(float a){return{cosf(a),-sinf(a)};}
constexpr V UP(0,0,1);
inline V look(float a,float b){return {dir(a)*cosf(b),sinf(b)};}
inline float face(P2 p){return atan2f(p.x,p.y);}
struct Box3{
 V lo={1e9f,1e9f,1e9f},hi={-1e9f,-1e9f,-1e9f};
 void add(V p){lo=vmin(lo,p);hi=vmax(hi,p);} V mid()const{return (lo+hi)*.5f;}V half()const{return (hi-lo)*.5f;}
};
struct M{
 float a[16]={};
 float &at(int row,int col){return a[col*4+row];}
 float at(int row,int col)const{return a[col*4+row];}
 static M I(){M m;m.a[0]=m.a[5]=m.a[10]=m.a[15]=1;return m;}
 static M scale(V s){M m=I();m.a[0]=s.x;m.a[5]=s.y;m.a[10]=s.z;return m;}
 static M tr(V p){M m=I();m.a[12]=p.x;m.a[13]=p.y;m.a[14]=p.z;return m;}
 static M rot(int axis,float angle){M m=I();int i=(axis+1)%3,j=(axis+2)%3;m.at(i,i)=m.at(j,j)=cosf(angle);m.at(j,i)=sinf(angle);m.at(i,j)=-sinf(angle);return m;}
 M operator*(const M &b)const{M r;for(int j=0;j<4;j++)for(int k=0;k<4;k++)for(int i=0;i<4;i++)r.at(i,j)+=at(i,k)*b.at(k,j);return r;}
 V lin(V p)const{return{a[0]*p.x+a[4]*p.y+a[8]*p.z,a[1]*p.x+a[5]*p.y+a[9]*p.z,a[2]*p.x+a[6]*p.y+a[10]*p.z};}
 V operator*(V p)const{return lin(p)+V(a[12],a[13],a[14]);}
 V4 project(V p)const{return{*this*p,a[3]*p.x+a[7]*p.y+a[11]*p.z+a[15]};}
};
inline M X(float a){return M::rot(0,a);}inline M Y(float a){return M::rot(1,a);}inline M Z(float a){return M::rot(2,a);}inline M T(V p){return M::tr(p);}
inline M S(float s){return M::scale({s,s,s});}inline M T(float x,float y,float z=0){return T(V(x,y,z));}
inline M basis(V r,V f,V u){M m=M::I();for(int i=0;i<3;i++){m.at(i,0)=r[i];m.at(i,1)=f[i];m.at(i,2)=u[i];}return m;}
inline M view(V pos,V f,V up=UP){
 f=unit(f);V r=unit(cross(f,up)),u=cross(r,f);M m=M::I();
 for(int i=0;i<3;i++){m.at(0,i)=r[i];m.at(1,i)=u[i];m.at(2,i)=-f[i];}
 m.a[12]=-dot(pos,r);m.a[13]=-dot(pos,u);m.a[14]=dot(pos,f);return m;
}
inline M perspective(float hf,float aspect,float z0,float z1){
 M m;float s=1.f/tanf(hf*.5f);m.a[0]=s;m.a[5]=aspect*s;m.a[10]=-(z1+z0)/(z1-z0);m.a[11]=-1;m.a[14]=-2*z1*z0/(z1-z0);return m;
}
inline M orth(float side,float farplane){M m=M::I();m.a[0]=m.a[5]=1.f/side;m.a[10]=-1.f/farplane;return m;}
struct Frustum{
 V n[6],an[6];float d[6];
 Frustum(const M&v){for(int i=0;i<6;i++){float s=(i&1)?-1:1;for(int k=0;k<3;k++)n[i][k]=v.at(3,k)+v.at(i/2,k)*s;d[i]=v.at(3,3)+v.at(i/2,3)*s;an[i]=vabs(n[i]);}}
 bool has(V p,V b)const{for(int i=0;i<6;i++)if(dot(n[i],p)+dot(an[i],b)+d[i]<-.001f)return false;return true;}
};
struct Reader{
 char* data=nullptr,*ptr=nullptr,*end=nullptr;
 explicit Reader(string path){
  string blob=readText(path);check(blob.size()>=4,"Truncated data");int bytes=0,orig=0;memcpy(&orig,blob.data(),4);
  check(orig>0&&orig<256*1024*1024,"Unsupported data");
  ptr=data=stbi_zlib_decode_malloc_guesssize(blob.data()+4,int(blob.size()-4),orig,&bytes);
  check(data&&bytes==orig,"Corrupted data "+path);end=data+bytes;
 }
 ~Reader(){if(data)stbi_image_free(data);}
 const char*take(size_t n){check(n<=size_t(end-ptr),"Corrupt segment");char*p=ptr;ptr+=n;return p;}
 template<class U> U get(){U x;memcpy(&x,take(sizeof x),sizeof x);return x;}
 int count(){return get<int>();}
 string text(){int n=count();return string(take(n),n);}
 template<class U> vector<U> arrayOf(){int n=count();vector<U> out(n);if(n)memcpy(out.data(),take(sizeof(U)*n),sizeof(U)*n);return out;}
 void done(){check(end==ptr,"Mismatched data version");}
};
struct Camera{
 V eye,fw={0,1,0},up=UP;float fov=78,aspect=16.f/9,near=.09f;
 M vp;
 void update(){fw=unit(fw);vp=perspective(fov*D2R,aspect,near,14800)*view(eye,fw,up);}
 V right()const{return unit(cross(fw,up));}V u()const{return cross(right(),fw);}
};

