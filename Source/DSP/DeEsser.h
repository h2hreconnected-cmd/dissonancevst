#pragma once
#include "DspTypes.h"
namespace triada {
struct DeEsser {
 std::array<float,2> band{}; std::array<Bell,2> detector{}; float essEnv=0,essBroad=0,essSlow=0,essGain=1,essGr=0;
 void configure(const Params& p,float sr){for(auto& d:detector)d.set(p.essFreq,6.0206f,sr,p.essQ);}
 void analyze(const float* x,int n,const Params& p,float sr,float wet){float high=0;for(int c=0;c<n;++c){band[c]=detector[c].run(x[c])-x[c];high=std::max(high,std::abs(band[c]));}auto smooth=[sr](float old,float target,float ms){return target+std::exp(-1000.f/(sr*std::max(ms,.1f)))*(old-target);}; float broad=0;for(int c=0;c<n;++c)broad=std::max(broad,std::abs(x[c]));essEnv=smooth(essEnv,high,high>essEnv?0.7f:15.f);essBroad=smooth(essBroad,broad,broad>essBroad?1.f:35.f);essSlow=smooth(essSlow,broad,250.f);float threshold=p.deess;if(p.essAdaptive)threshold+=std::clamp(level(essSlow)+24.f,-12.f,12.f);float selectivity=std::clamp((level(essEnv)-level(essBroad)+20.f)/12.f,0.f,1.f);float target=db(-std::min(p.essRange,std::max(0.f,level(essEnv)-threshold)*.75f*selectivity));essGain=smooth(essGain,target,target<essGain?1.f:45.f+85.f*(1.f-essGain));essGr=-level(essGain)*wet;}
 float removed(float x,int c,const Params& p,float wet)const{return wet*(1-essGain)*(p.essWide?x:band[c]);}
};
}
