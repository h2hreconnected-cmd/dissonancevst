#pragma once
#include "HarmonicEngine.h"
namespace triada {
// Experimental one-button compressor. All controls internal.
struct DissonanceCompressor {
 HarmonicEngine harmonics;
 double sr=48000, peak=0, energy=0, history=0, fast=0, body=0, slow=0, makeup=0;
 double inEnergy=0,outEnergy=0;
 float reductionDb=0;
 double aPeak=0,rPeak=0,aEnergy=0,aHistory=0,aFast=0,rFast=0,aBody=0,rBody=0,aSlow=0,rSlow=0,aMatch=0;
 unsigned tick=0;
 double coef(double ms)const noexcept{return std::exp(-1000./(sr*ms));}
 static double follow(double old,double x,double c)noexcept{return x+c*(old-x);}
 static double level(double x)noexcept{return 20.*std::log10(std::max(x,1e-9));}
 static double smoothReduction(double old,double x,double a,double r)noexcept{return follow(old,x,x>old?a:r);}
 void prepare(double rate)noexcept{
  *this=DissonanceCompressor{};sr=std::clamp(HarmonicEngine::finite(rate,48000),8000.,384000.);
  harmonics.prepare(sr);aPeak=coef(.2);rPeak=coef(35);aEnergy=coef(25);aHistory=coef(700);
  aFast=coef(.6);rFast=coef(45);aBody=coef(12);rBody=coef(150);aSlow=coef(100);rSlow=coef(900);aMatch=coef(600);
 }
 void process(const float* x,float* y,int n)noexcept{
  if(!x||!y||n<1||n>2)return;
  double pk=0;for(int c=0;c<n;++c)pk=std::max(pk,std::min(16.,std::abs(HarmonicEngine::finite(x[c]))));
  peak=smoothReduction(peak,pk,aPeak,rPeak);energy=follow(energy,pk*pk,aEnergy);
  double rms=std::sqrt(std::max(energy,0.)), rmsDb=level(rms), peakDb=level(peak);
  double crest=std::clamp(peakDb-rmsDb,0.,24.);
  double activity=std::clamp((rmsDb+60.)/20.,0.,1.);
  history=follow(history,rms,aHistory);
  double fastTarget=std::clamp((peakDb+10.)*.65,0.,10.)*(.65+.35*crest/24.);
  double bodyTarget=std::clamp((rmsDb+23.)*.55,0.,10.);
  double slowTarget=std::clamp((level(history)+26.)*.35,0.,6.);
  fast=smoothReduction(fast,fastTarget,aFast,rFast);
  body=smoothReduction(body,bodyTarget,aBody,rBody);
  slow=smoothReduction(slow,slowTarget,aSlow,rSlow);
  double gr=std::clamp(std::max(fast,body)+.5*slow,0.,15.);
  reductionDb=float(gr);
  float compressed[2]{},colored[2]{};
  double gain=HarmonicEngine::gain(-gr);
  for(int c=0;c<n;++c)compressed[c]=float(HarmonicEngine::finite(x[c])*gain);
  if((tick++&31u)==0){
   harmonics.configure({float(2.+gr*.35),float(-.2-.25*gr/15.),float(activity*(.12+.18*gr/15.)),0.f,.65f});
  }
  harmonics.process(compressed,colored,n);
  double outPk=0;for(int c=0;c<n;++c)outPk=std::max(outPk,std::abs(double(colored[c])));
  inEnergy=follow(inEnergy,pk*pk,aMatch);outEnergy=follow(outEnergy,outPk*outPk,aMatch);
  double match=activity*std::clamp(10.*std::log10((inEnergy+1e-9)/(outEnergy+1e-9)),0.,6.);
  makeup=follow(makeup,match,aMatch);
  double g=HarmonicEngine::gain(makeup);
  for(int c=0;c<n;++c)y[c]=float(HarmonicEngine::finite(colored[c]*g));
 }
};
}
