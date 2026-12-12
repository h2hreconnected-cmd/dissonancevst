#pragma once
#include <cmath>
#include <algorithm>
#include <array>
namespace triada {
inline float db(float x){return std::pow(10.f,x/20.f);} inline float level(float x){return 20.f*std::log10(std::max(x,1e-9f));}
struct Params {bool optoMode=false,optoLimit=false; float optoReduction=35,optoGain=0,optoMix=1; bool fetMode=false; int fetRatio=0; float fetInput=0,fetOutput=0,fetAttack=.2f,fetRelease=100,fetMix=1;std::array<bool,6> enabled{true,true,true,true,true,true}; bool essAdaptive=true,essWide=false,essListen=false; float gateAttack=5,gateRelease=150,gateRange=22,compMix=1,knee=0,essFreq=5500,essQ=.8f,essRange=18,essAttack=1,essRelease=60,satMix=1,satOutput=0,limRelease=60; float input=0,output=0,mix=1,gate=-65,threshold=-18,ratio=3,attack=10,release=100,makeup=0,deess=-22,drive=0,ceiling=-1; std::array<float,24> gain{}; std::array<float,24> frequency{80,160,320,640,1250,2500,5000,10000,100,200,400,800,1600,3200,6400,12800,50,150,300,600,1200,2400,4800,9600}; std::array<float,24> q = []{std::array<float,24> a{}; a.fill(1); return a;}();};
struct Bell {double z1=0,z2=0,b0=1,b1=0,b2=0,a1=0,a2=0; void set(float f,float g,float sr,float q=1){double w=6.283185307179586*std::min(f,sr*.49f)/sr,A=std::pow(10.,g/40.),a=std::sin(w)/(2*std::max(q,.025f)),c=std::cos(w),d=1+a/A;b0=(1+a*A)/d;b1=-2*c/d;b2=(1-a*A)/d;a1=b1;a2=(1-a/A)/d;} float run(float x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}};
}
