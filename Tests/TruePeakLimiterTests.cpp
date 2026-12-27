#include "../Source/DSP/TruePeakLimiter.h"
#include <cmath>
int main(){bool ok=true;for(double sr:{44100.,48000.,96000.,192000.}){
 triada::TruePeakLimiter t;t.prepare(sr);float x[2]{.7f,-.7f};t.process(x,2);ok &= x[0]==.7f&&x[1]==-.7f;
 t.configure(true,-1,60);std::array<double,16> h{};
 for(int i=0;i<int(sr*.2);++i){x[0]=x[1]=float(1.8*std::sin(6.283185307179586*.24*i+.7));t.process(x,2);for(int k=15;k>0;--k)h[k]=h[k-1];h[0]=x[0];ok &= std::isfinite(x[0])&&x[0]==x[1];for(auto& phase:t.kernel){double v=0;for(int k=0;k<16;++k)v+=phase[k]*h[k];ok &= std::abs(v)<=t.ceiling+1e-6;}}
 }return ok?0:1;}
