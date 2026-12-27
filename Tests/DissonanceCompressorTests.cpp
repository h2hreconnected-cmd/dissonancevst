#include "../Source/DSP/DissonanceCompressor.h"
#include <cmath>
#include <iostream>
int main(){
 bool ok=true;
 for(double sr:{44100.,48000.,96000.,192000.}){
  triada::DissonanceCompressor d;d.prepare(sr);
  float x[2]{},y[2]{};
  for(int i=0;i<int(sr*2);++i){
   x[0]=x[1]=i<sr?float(.8*std::sin(6.283185307179586*440*i/sr)):0.f;
   d.process(x,y,2);
   ok &= std::isfinite(y[0])&&std::isfinite(y[1])&&std::abs(y[0]-y[1])<1e-6f&&d.reductionDb>=0&&d.reductionDb<=15;
   if(i==int(sr*.8))ok &= d.reductionDb>1;
  }
  ok &= std::abs(y[0])<.001f;
 }
 if(!ok)std::cerr<<"Dissonance compressor regression failed\n";
 return ok?0:1;
}
