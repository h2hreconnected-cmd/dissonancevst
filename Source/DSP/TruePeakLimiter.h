#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace triada {
// Zero-lookahead conservative limiter. Bound applies to this finite FIR
// reconstruction, not arbitrary DACs or a certified BS.1770 meter.
struct TruePeakLimiter {
 static constexpr int taps=16, phases=4;
 std::array<std::array<double,taps>,phases> kernel{};
 std::array<std::array<double,taps>,2> history{};
 double sr=48000,bound=1,ceiling=1,gain=1,release=0;
 bool enabled=false;float reductionDb=0;
 void prepare(double rate) noexcept {
  *this=TruePeakLimiter{};sr=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);
  constexpr double pi=3.141592653589793;
  for(int p=0;p<phases;++p){
   double sum=0;
   for(int k=0;k<taps;++k){double t=k-7.-p/4.;double sinc=std::abs(t)<1e-12?1.:std::sin(pi*t)/(pi*t);
    double w=.5+.5*std::cos(pi*t/8.);kernel[p][k]=sinc*w;sum+=kernel[p][k];}
   double norm=0;for(auto& v:kernel[p]){v/=sum;norm+=std::abs(v);}bound=std::max(bound,norm);
  }
  configure(false,-1,60);
 }
 void configure(bool on,float db,float ms) noexcept {
  enabled=on;ceiling=std::pow(10.,std::clamp(std::isfinite(db)?double(db):-1.,-12.,0.)/20.);
  release=std::exp(-1000./(sr*std::clamp(std::isfinite(ms)?double(ms):60.,1.,2000.)));
 }
 void process(float* x,int n) noexcept {
  if(!x||n<1||n>2)return;
  double peak=0;
  for(int c=0;c<n;++c){auto& h=history[c];for(int k=taps-1;k>0;--k)h[k]=h[k-1];h[0]=std::isfinite(x[c])?x[c]:0.;peak=std::max(peak,std::abs(h[0]));
   if(enabled)for(auto& phase:kernel){double v=0;for(int k=0;k<taps;++k)v+=phase[k]*h[k];peak=std::max(peak,std::abs(v));}}
  if(!enabled){gain=1;reductionDb=0;return;}
  // Causal detector alone cannot prevent peaks already emitted. A strict
  // per-sample cap based on the maximum FIR L1 norm supplies the bound.
  double sample=0;for(int c=0;c<n;++c)sample=std::max(sample,std::abs(history[c][0]));
  double target=std::min({1.,ceiling/std::max(peak,1e-12),ceiling*.999/(bound*std::max(sample,1e-12))});
  gain=target<gain?target:target+release*(gain-target);
  reductionDb=float(-20.*std::log10(std::max(gain,1e-12)));
  for(int c=0;c<n;++c)x[c]=float(history[c][0]*gain);
 }
};
}
