#pragma once
#include <cmath>
#include <algorithm>
#include <array>
namespace triada {
inline float db(float x){return std::pow(10.f,x/20.f);} inline float level(float x){return 20.f*std::log10(std::max(x,1e-9f));}
struct Params {bool truePeakMode=false;bool transientEnabled=false;float transientAttack=0,transientSustain=0,transientMix=1;int satMode=0;float satBalance=0;bool dissonanceMode=false;bool optoMode=false,optoLimit=false; float optoReduction=35,optoGain=0,optoMix=1; bool fetMode=false; int fetRatio=0; float fetInput=0,fetOutput=0,fetAttack=.2f,fetRelease=100,fetMix=1;std::array<bool,6> enabled{true,true,true,true,true,true}; bool essAdaptive=true,essWide=false,essListen=false; float gateAttack=5,gateRelease=150,gateRange=22,compMix=1,knee=0,essFreq=5500,essQ=.8f,essRange=18,essAttack=1,essRelease=60,satMix=1,satOutput=0,limRelease=60; float input=0,output=0,mix=1,gate=-65,threshold=-18,ratio=3,attack=10,release=100,makeup=0,deess=-22,drive=0,ceiling=-1; std::array<int,24> type{}; std::array<int,24> slope=[] {std::array<int,24> a{};a.fill(1);return a;}(); std::array<bool,24> bypass{}; std::array<float,24> gain{}; std::array<float,24> frequency{80,160,320,640,1250,2500,5000,10000,100,200,400,800,1600,3200,6400,12800,50,150,300,600,1200,2400,4800,9600}; std::array<float,24> q = []{std::array<float,24> a{}; a.fill(1); return a;}();};
struct Bell {double z1=0,z2=0,b0=1,b1=0,b2=0,a1=0,a2=0; void set(float f,float g,float sr,float q=1,int type=0,bool bypass=false){if(bypass){b0=1;b1=b2=a1=a2=0;return;}double w=6.283185307179586*std::min(f,sr*.49f)/sr,A=std::pow(10.,g/40.),a=std::sin(w)/(2*std::max(q,.025f)),c=std::cos(w),d=1+a/A;b0=(1+a*A)/d;b1=-2*c/d;b2=(1-a*A)/d;a1=b1;a2=(1-a/A)/d;if(type==0)return;double B0=1,B1=0,B2=0,D0=1,D1=0,D2=0;if(type>=1&&type<=4){D0=1+a;D1=-2*c;D2=1-a;if(type==1){B0=(1+c)/2;B1=-(1+c);B2=B0;}if(type==2){B0=(1-c)/2;B1=1-c;B2=B0;}if(type==3){B0=1;B1=-2*c;B2=1;}if(type==4){B0=a;B1=0;B2=-a;}}else{double k=2*std::sqrt(A)*a;if(type==5){B0=A*((A+1)-(A-1)*c+k);B1=2*A*((A-1)-(A+1)*c);B2=A*((A+1)-(A-1)*c-k);D0=(A+1)+(A-1)*c+k;D1=-2*((A-1)+(A+1)*c);D2=(A+1)+(A-1)*c-k;}else{B0=A*((A+1)+(A-1)*c+k);B1=-2*A*((A-1)+(A+1)*c);B2=A*((A+1)+(A-1)*c-k);D0=(A+1)-(A-1)*c+k;D1=2*((A-1)-(A+1)*c);D2=(A+1)-(A-1)*c-k;}}b0=B0/D0;b1=B1/D0;b2=B2/D0;a1=D1/D0;a2=D2/D0;} float run(float x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}};
 // Shared cascade for audio processing and frequency-response rendering.
 struct EqCascade {
 std::array<Bell,8> sections{};
 int count=1;
 void set(float f,float g,float sr,float q,int type,bool bypass,int slope=1){
 int previous=count; count=1;
 if(bypass){sections[0].set(f,0,sr,1,0,true);}
 else if(type==1||type==2){
 count=std::clamp(slope,1,4);
 for(int i=0;i<count;++i){
 float poleQ=count==1?q:float(1.0/(2.0*std::cos(3.141592653589793*(2*i+1)/(4*count))));
 sections[i].set(f,g,sr,poleQ,type,false);
 }
 }else if(type==7){
 count=2;sections[0].set(f,-g*.5f,sr,.70710678f,5);sections[1].set(f,g*.5f,sr,.70710678f,6);
 }else if(type==8){
 count=8;for(int i=0;i<count;++i){float hz=std::clamp(f*std::pow(2.f,float(i)-3.5f),10.f,sr*.49f);sections[i].set(hz,g/8.f,sr,.70710678f,6);}
 }else sections[0].set(f,g,sr,q,type,false);
 for(int i=previous;i<count;++i){sections[i].z1=0;sections[i].z2=0;}
 }
 float run(float x){for(int i=0;i<count;++i)x=sections[i].run(x);return x;}
 };

}
