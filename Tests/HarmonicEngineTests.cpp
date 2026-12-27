#include "../Source/DSP/HarmonicEngine.h"
#include <cmath>
#include <iostream>
using triada::HarmonicEngine;
int main(){
 auto check=[](bool ok,const char* msg){if(!ok)std::cerr<<msg<<"\n";return ok;};
 bool ok=true;
 for(double rate:{44100.,48000.,96000.,192000.}){
  HarmonicEngine e;e.prepare(rate);
  float x[2]={.25f,-.25f},y[2]{};
  e.process(x,y,2);ok &= check(y[0]==x[0]&&y[1]==x[1],"dry identity");
  e.configure({18.f,-1.f,1.f,0.f,.5f});
  for(int i=0;i<int(rate);++i){
   x[0]=x[1]=float(.5*std::sin(2*3.141592653589793*1000*i/rate));
   e.process(x,y,2);
   ok &= check(std::isfinite(y[0])&&std::isfinite(y[1]),"finite");
   if(i>rate*.5)ok &= check(std::abs(y[0]-y[1])<1e-5,"stereo equality");
  }
 }
 for(double z:{-2.,-.1,0.,.1,2.}){
  double derivative=(HarmonicEngine::primitive(z+1e-6,.5,.2)-HarmonicEngine::primitive(z-1e-6,.5,.2))/2e-6;
  ok &= check(std::abs(derivative-HarmonicEngine::shape(z,.5,.2))<1e-6,"primitive derivative");
 }
 return ok?0:1;
}
