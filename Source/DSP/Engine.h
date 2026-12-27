#pragma once
#include <cmath>
#include <algorithm>
#include <array>
#include "FetCompressor.h"
#include "DeEsser.h"
#include "OptoCompressor.h"
#include "DissonanceCompressor.h"
#include "SaturationEngine.h"
#include "TransientShaper.h"
#include "TruePeakLimiter.h"
namespace triada {
struct Engine {TruePeakLimiter truePeak;TransientShaper transient;SaturationEngine saturation;DissonanceCompressor dissonance; float dissonanceBlend=0;FetCompressor fet; OptoCompressor opto; float optoBlend=0; float fetBlend=0;float sr=48000,env=0,gateGain=1,compGain=1; std::array<float,2> low{}; DeEsser deEsser; std::array<std::array<EqCascade,24>,2> eq{}; Params p{}; int soloBand=-1; float soloBlend=0; std::array<Bell,2> soloFilter{}; void configureSolo(int band){soloBand=band;if(band<0||band>=24)return;int t=p.type[band];int monitor=t==1||t==6?1:t==2||t==5?2:4;for(auto& f:soloFilter)f.set(p.frequency[band],0,sr,p.q[band],monitor,false);} float gateGr=0,gr=0,essGr=0,limGr=0,limGain=1; std::array<float,6> wet{1,1,1,1,1,1}; void prepare(float rate){*this=Engine{};sr=rate;dissonance.prepare(rate);saturation.prepare(rate);transient.prepare(rate);truePeak.prepare(rate);} float coef(float ms) const{return std::exp(-1000.f/(sr*std::max(ms,.1f)));} float smooth(float old,float target,float ms)const{return target+coef(ms)*(old-target);} void configure(const Params& v){p=v;truePeak.configure(p.truePeakMode&&p.enabled[5],p.ceiling,p.limRelease);transient.configure(p.transientEnabled,p.transientAttack,p.transientSustain,p.transientMix);saturation.configure(p.satMode,p.drive,p.satBalance,p.satOutput,p.satMix);deEsser.configure(p,sr);for(auto& ch:eq)for(int i=0;i<24;++i)ch[i].set(p.frequency[i],p.gain[i],sr,p.q[i],p.type[i],p.bypass[i],p.slope[i]);} void process(float* const* channels,int n,int count){
 const float in=db(p.input),out=db(p.output),ceil=db(p.ceiling),drive=db(p.drive),makeup=db(p.makeup),satOut=db(p.satOutput),gateFloor=db(-p.gateRange),fade=coef(3);
 for(int i=0;i<count;++i){float x[2]{},dry[2]{},monitor[2]{},peak=0;soloBlend=smooth(soloBlend,soloBand>=0?1.f:0.f,8.f);for(int j=0;j<6;++j)wet[j]=float(p.enabled[j])+fade*(wet[j]-float(p.enabled[j]));
 for(int c=0;c<n;++c){dry[c]=std::isfinite(channels[c][i])?channels[c][i]:0;x[c]=dry[c]*in;peak=std::max(peak,std::abs(x[c]));}
 env=smooth(env,peak,peak>env?2:80);bool shut=level(env)<p.gate;gateGain=smooth(gateGain,shut?gateFloor:1,shut?p.gateRelease:p.gateAttack);gateGr=p.enabled[0]?-level(1+wet[0]*(gateGain-1)):0.f;peak=0;
 for(int c=0;c<n;++c){if(p.enabled[0])x[c]*=1+wet[0]*(gateGain-1);if(soloBand>=0||soloBlend>.0001f)monitor[c]=soloFilter[c].run(x[c]);float y=x[c];for(auto& b:eq[c])y=b.run(y);x[c]+=wet[1]*(y-x[c]);peak=std::max(peak,std::abs(x[c]));}
 transient.process(x,n);peak=0;for(int c=0;c<n;++c)peak=std::max(peak,std::abs(x[c]));
 float over=level(peak)-p.threshold;float k=p.knee;float r=k>0&&std::abs(over)<k*.5f?(over+k*.5f)*(over+k*.5f)/(2*k):std::max(0.f,over);float target=db(-r*(1-1/std::max(1.f,p.ratio)));compGain=smooth(compGain,target,target<compGain?p.attack:p.release);float fy[2]{};fet.process(x,fy,n,sr,p.fetInput,p.fetOutput,p.fetAttack,p.fetRelease,p.fetRatio,p.fetMix);fetBlend=float(p.fetMode)+fade*(fetBlend-float(p.fetMode));float oy[2]{};opto.process(x,oy,n,sr,p.optoReduction,p.optoGain,p.optoMix,p.optoLimit);optoBlend=float(p.optoMode)+fade*(optoBlend-float(p.optoMode));gr=(((-level(compGain))*(1-fetBlend)-fet.gainDb*fetBlend)*(1-optoBlend)-opto.gainDb*optoBlend)*wet[2];
 float dy[2]{};dissonanceBlend=smooth(dissonanceBlend,p.dissonanceMode?1.f:0.f,8.f);if(p.dissonanceMode||dissonanceBlend>1e-5f)dissonance.process(x,dy,n);else {dissonanceBlend=0;for(int c=0;c<n;++c)dy[c]=x[c];}gr=gr*(1-dissonanceBlend)+dissonance.reductionDb*wet[2]*dissonanceBlend;
 for(int c=0;c<n;++c){float clean=x[c]*p.compMix*(compGain*makeup-1);float legacy=(clean*(1-fetBlend)+(fy[c]-x[c])*fetBlend)*(1-optoBlend)+(oy[c]-x[c])*optoBlend;x[c]+=wet[2]*(legacy*(1-dissonanceBlend)+(dy[c]-x[c])*dissonanceBlend);}
 deEsser.analyze(x,n,p,sr,wet[3]);essGr=deEsser.essGr;peak=0;
 for(int c=0;c<n;++c){float removed=deEsser.removed(x[c],c,p,wet[3]);if(p.essListen&&p.enabled[3]){channels[c][i]=removed;continue;}x[c]-=removed;}
 if(!(p.essListen&&p.enabled[3])){float sy[2]{};saturation.process(x,sy,n);for(int c=0;c<n;++c){x[c]+=wet[4]*(sy[c]-x[c]);x[c]*=out;peak=std::max(peak,std::abs(x[c]));}}
 if(p.essListen&&p.enabled[3])continue;target=std::min(1.f,ceil/std::max(peak,1e-9f));limGain=target<limGain?target:smooth(limGain,target,p.limRelease);limGr=-level(limGain)*wet[5];float result[2]{};for(int c=0;c<n;++c){float y=x[c]+(p.truePeakMode?0.f:wet[5])*(x[c]*limGain-x[c]);result[c]=dry[c]+p.mix*(y-dry[c]);}truePeak.process(result,n);if(p.truePeakMode)limGr=truePeak.reductionDb;for(int c=0;c<n;++c){result[c]+=soloBlend*(std::clamp(monitor[c],-1.f,1.f)-result[c]);channels[c][i]=std::isfinite(result[c])?result[c]:0;}
 }} };
}
