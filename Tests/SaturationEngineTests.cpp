#include "../Source/DSP/SaturationEngine.h"
#include <cmath>
int main(){
 bool ok=true;
 for(double sr:{44100.,48000.,96000.,192000.}){
  triada::SaturationEngine s;s.prepare(sr);float x[2]{.3f,-.2f},y[2]{};
  s.configure(0,12,0,-3,.7f);s.process(x,y,2);
  for(int c=0;c<2;++c){double d=std::pow(10.,12./20.);double ref=x[c]+.7*(std::tanh(x[c]*d)/std::sqrt(d)*std::pow(10.,-3./20.)-x[c]);ok &= std::abs(y[c]-ref)<1e-6;}
  for(int m=1;m<=6;++m){s.configure(m,12,-.4f,0,1);for(int i=0;i<int(sr*.2);++i){x[0]=x[1]=float(.5*std::sin(6.283185307179586*440*i/sr));s.process(x,y,2);ok &= std::isfinite(y[0])&&std::isfinite(y[1]);}}
 }
 return ok?0:1;
}
