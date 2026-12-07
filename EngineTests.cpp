#include "../Source/DSP/Engine.h"
#include <iostream>
#include <limits>
int main(){for(float sr:{44100.f,48000.f,96000.f,192000.f})for(int n:{1,2})for(int size:{1,17,256,1024}){triada::Engine e;e.prepare(sr);triada::Params p;e.configure(p);float a[1024]{},b[1024]{};float* ch[]={a,b};e.process(ch,n,size);for(int i=0;i<size;++i)if(a[i]!=0)return 1;for(int k=0;k<100;++k){for(int i=0;i<size;++i)a[i]=b[i]=2*std::sin(float(i+k*size)*.1f);a[0]=std::numeric_limits<float>::quiet_NaN();e.process(ch,n,size);for(int c=0;c<n;++c)for(int i=0;i<size;++i)if(!std::isfinite(ch[c][i])||std::abs(ch[c][i])>triada::db(p.ceiling)+1e-6f)return 2;}p.mix=0;e.configure(p);a[0]=.123f;e.process(ch,n,1);if(a[0]!=.123f)return 3;}std::cout<<"32 configurations passed\n";}
