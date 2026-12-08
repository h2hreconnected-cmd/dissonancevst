#pragma once
#include <cmath>
#include <algorithm>
#include <array>
namespace triada {
inline float db(float x){return std::pow(10.f,x/20.f);} inline float level(float x){return 20.f*std::log10(std::max(x,1e-9f));}
struct Params {std::array<bool,6> enabled{true,true,true,true,true,true}; float gateAttack=5,gateRelease=150,gateRange=22,compMix=1,knee=0,essFreq=5500,essRange=18,essAttack=1,essRelease=60,satMix=1,satOutput=0,limRelease=60; float input=0,output=0,mix=1,gate=-65,threshold=-18,ratio=3,attack=10,release=100,makeup=0,deess=-22,drive=0,ceiling=-1; std::array<float,24> gain{}; std::array<float,24> frequency{80,160,320,640,1250,2500,5000,10000,100,200,400,800,1600,3200,6400,12800,50,150,300,600,1200,2400,4800,9600}; std::array<float,24> q = []{std::array<float,24> a{}; a.fill(1); return a;}();};
struct Bell {double z1=0,z2=0,b0=1,b1=0,b2=0,a1=0,a2=0; void set(float f,float g,float sr,float q=1){double w=6.283185307179586*std::min(f,sr*.49f)/sr,A=std::pow(10.,g/40.),a=std::sin(w)/(2*std::max(q,.025f)),c=std::cos(w),d=1+a/A;b0=(1+a*A)/d;b1=-2*c/d;b2=(1-a*A)/d;a1=b1;a2=(1-a/A)/d;} float run(float x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}};
struct Engine {float sr=48000,env=0,gateGain=1,compGain=1,essGain=1; std::array<float,2> low{}; std::array<std::array<Bell,24>,2> eq{}; Params p{}; float gateGr=0,gr=0,essGr=0,limGr=0,limGain=1; std::array<float,6> wet{1,1,1,1,1,1}; void prepare(float rate){*this=Engine{};sr=rate;} float coef(float ms) const{return std::exp(-1000.f/(sr*std::max(ms,.1f)));} float smooth(float old,float target,float ms)const{return target+coef(ms)*(old-target);} void configure(const Params& v){p=v;for(auto& ch:eq)for(int i=0;i<24;++i)ch[i].set(p.frequency[i],p.gain[i],sr,p.q[i]);} void process(float* const* channels,int n,int count){
 const float in=db(p.input),out=db(p.output),ceil=db(p.ceiling),drive=db(p.drive),a=1-std::exp(-6.2831853f*std::min(p.essFreq,sr*.45f)/sr),makeup=db(p.makeup),satOut=db(p.satOutput),gateFloor=db(-p.gateRange),fade=coef(3);
 for(int i=0;i<count;++i){float x[2]{},dry[2]{},peak=0,high=0;for(int j=0;j<6;++j)wet[j]=float(p.enabled[j])+fade*(wet[j]-float(p.enabled[j]));
 for(int c=0;c<n;++c){dry[c]=std::isfinite(channels[c][i])?channels[c][i]:0;x[c]=dry[c]*in;peak=std::max(peak,std::abs(x[c]));}
 env=smooth(env,peak,peak>env?2:80);bool shut=level(env)<p.gate;gateGain=smooth(gateGain,shut?gateFloor:1,shut?p.gateRelease:p.gateAttack);gateGr=-level(1+wet[0]*(gateGain-1));peak=0;
 for(int c=0;c<n;++c){x[c]*=1+wet[0]*(gateGain-1);float y=x[c];for(auto& b:eq[c])y=b.run(y);x[c]+=wet[1]*(y-x[c]);peak=std::max(peak,std::abs(x[c]));}
 float over=level(peak)-p.threshold;float k=p.knee;float r=k>0&&std::abs(over)<k*.5f?(over+k*.5f)*(over+k*.5f)/(2*k):std::max(0.f,over);float target=db(-r*(1-1/std::max(1.f,p.ratio)));compGain=smooth(compGain,target,target<compGain?p.attack:p.release);gr=-level(compGain)*wet[2];
 for(int c=0;c<n;++c){x[c]*=1+wet[2]*p.compMix*(compGain*makeup-1);low[c]+=a*(x[c]-low[c]);high=std::max(high,std::abs(x[c]-low[c]));}
 target=db(-std::min(p.essRange,std::max(0.f,level(high)-p.deess)*.75f));essGain=smooth(essGain,target,target<essGain?p.essAttack:p.essRelease);essGr=-level(essGain)*wet[3];peak=0;
 for(int c=0;c<n;++c){float y=low[c]+(x[c]-low[c])*essGain;x[c]+=wet[3]*(y-x[c]);y=p.drive>0?std::tanh(x[c]*drive)/std::sqrt(drive):x[c];x[c]+=wet[4]*p.satMix*(y*satOut-x[c]);x[c]*=out;peak=std::max(peak,std::abs(x[c]));}
 target=std::min(1.f,ceil/std::max(peak,1e-9f));limGain=target<limGain?target:smooth(limGain,target,p.limRelease);limGr=-level(limGain)*wet[5];for(int c=0;c<n;++c){float y=x[c]+wet[5]*(x[c]*limGain-x[c]);float result=dry[c]+p.mix*(y-dry[c]);channels[c][i]=std::isfinite(result)?result:0;}
 }} };
}
