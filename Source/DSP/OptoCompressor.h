#pragma once
#include "DspTypes.h"
namespace triada {
struct OptoCompressor {
 float fast=0,slow=0,memory=0,gainDb=0;
 void process(const float* x,float* y,int n,float sr,float reduction,float makeup,float mix,bool limit){
 float peak=0;for(int c=0;c<n;++c)peak=std::max(peak,std::abs(x[c]));
 auto smooth=[sr](float old,float target,float ms){return target+(old-target)*std::exp(-1000.f/(sr*ms));};
 float over=level(peak)+reduction*.6f-36.f;
 float knee=6.f;float r=over<=-knee*.5f?0.f:over>=knee*.5f?over:(over+knee*.5f)*(over+knee*.5f)/(2*knee);
 float target=std::min(40.f,r*(limit?.9f:.67f));
 memory=smooth(memory,target/40.f,target/40.f>memory?700.f:5000.f);
 fast=smooth(fast,target,target>fast?10.f:86.6f);
 slow=smooth(slow,target,target>slow?10.f:1000.f+14000.f*memory);
 gainDb=-(fast+slow)*.5f;
 float g=db(gainDb+makeup);for(int c=0;c<n;++c)y[c]=x[c]*(1.f+mix*(g-1.f));
 }
};
}
