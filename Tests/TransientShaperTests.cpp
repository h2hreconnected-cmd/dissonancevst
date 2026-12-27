#include "../Source/DSP/TransientShaper.h"
#include <cmath>
int main(){bool ok=true;for(double sr:{44100.,48000.,96000.,192000.}){
 triada::TransientShaper t;t.prepare(sr);float x[2]{.2f,-.2f};t.process(x,2);ok &= x[0]==.2f&&x[1]==-.2f;
 t.configure(true,0,0,1);for(int i=0;i<1000;++i){x[0]=.2f;x[1]=-.2f;t.process(x,2);ok &= x[0]==.2f&&x[1]==-.2f;}
 t.configure(true,1,0,1);for(int i=0;i<int(sr*.2);++i){x[0]=x[1]=0;t.process(x,2);}
 double peak=0;for(int i=0;i<int(sr*.01);++i){x[0]=x[1]=.5f;t.process(x,2);peak=std::max(peak,double(x[0]));ok &= std::isfinite(x[0])&&x[0]==x[1];}ok &= peak>.5;
 }return ok?0:1;}
