#pragma once
#include <algorithm>
#include <cmath>
namespace triada {
// Linked, broadband envelope-difference shaper; no lookahead or allocation.
struct TransientShaper {
 double fast=0,slow=0,body=0,attack=0,sustain=0,mix=0,gainDb=0;
 double af=0,rf=0,as=0,rs=0,ab=0,rb=0,control=0,ag=0,rg=0;
 double targetAttack=0,targetSustain=0,targetMix=0;
 static double follow(double old,double x,double c) noexcept{return x+c*(old-x);}
 static double env(double old,double x,double a,double r) noexcept{return follow(old,x,x>old?a:r);}
 void prepare(double rate) noexcept{
  *this=TransientShaper{};double sr=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);
  auto c=[sr](double ms){return std::exp(-1000./(sr*ms));};
  af=c(.5);rf=c(18);as=c(25);rs=c(90);ab=c(60);rb=c(220);control=c(10);ag=c(1);rg=c(12);
 }
 void configure(bool enabled,float a,float s,float m) noexcept{
  targetAttack=std::clamp(std::isfinite(a)?double(a):0.,-1.,1.);
  targetSustain=std::clamp(std::isfinite(s)?double(s):0.,-1.,1.);
  targetMix=enabled?std::clamp(std::isfinite(m)?double(m):0.,0.,1.):0.;
 }
 void process(float* x,int n) noexcept{
  if(!x||n<1||n>2)return;
  double pk=0;for(int c=0;c<n;++c)pk=std::max(pk,std::isfinite(x[c])?std::abs(double(x[c])):0.);
  fast=env(fast,pk,af,rf);slow=env(slow,pk,as,rs);body=env(body,pk,ab,rb);
  attack=follow(attack,targetAttack,control);sustain=follow(sustain,targetSustain,control);mix=follow(mix,targetMix,control);
  double activity=std::clamp((20.*std::log10(std::max(fast,1e-9))+60.)/20.,0.,1.);
  double onset=std::clamp(std::log2((fast+1e-6)/(slow+1e-6))/3.,0.,1.);
  double tail=std::clamp(body/(fast+1e-6),0.,1.)*(1.-onset);
  double target=activity*std::clamp(12.*attack*onset+9.*sustain*tail,-15.,12.);
  gainDb=env(gainDb,target,ag,rg);
  if(targetMix==0&&mix<1e-8){mix=0;return;}
  double g=1.+mix*(std::pow(10.,gainDb/20.)-1.);
  for(int c=0;c<n;++c)x[c]=float(double(x[c])*g);
 }
};
}
