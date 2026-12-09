#pragma once
#include <algorithm>
#include <cmath>
namespace triada {
// Stereo-linked feedback compressor. Detector observes previous wet output,
// before makeup; independent of the dry/wet blend.
struct FetCompressor {
 float gainDb=0, detector=0, feedback=0, memory=0, input=1, output=1, mix=1;
 static float coefficient(float ms,float sr){return std::exp(-1000.f/(sr*ms));}
 static float follow(float x,float y,float a){return y+a*(x-y);}
 void process(const float* x,float* y,int n,float sr,float inputDb,float outputDb,float attack,float release,int mode,float blend){
  const float a=coefficient(std::clamp(attack,.02f,.8f),sr), slow=coefficient(150.f,sr), fade=coefficient(5.f,sr);
  input=follow(input,std::pow(10.f,inputDb/20.f),fade);output=follow(output,std::pow(10.f,outputDb/20.f),fade);mix=follow(mix,blend,fade);
  memory=follow(memory,-gainDb,slow);
  const float r=coefficient(std::clamp(release,50.f,1100.f)*(1.f+std::min(memory/24.f,1.f)*.65f),sr);
  detector=follow(detector,feedback,feedback>detector?a:r);
  constexpr float ratios[]={4,8,12,20,12}; mode=std::clamp(mode,0,4);
  const float over=20.f*std::log10(std::max(detector,1e-9f))+18.f;
  const float knee=mode==4?2.f:4.f;
  const float excess=over<=-knee*.5f?0.f:over>=knee*.5f?over:(over+knee*.5f)*(over+knee*.5f)/(2*knee);
  const float target=-std::min(48.f,excess*(ratios[mode]-1.f));
  // The detector already supplies attack/release; a short control smoother
  // stabilises the high-ratio feedback loop.
  gainDb=follow(gainDb,target,coefficient(.08f,sr));
  const float gain=std::pow(10.f,gainDb/20.f);feedback=0;
  const float color=(mode==4?.65f:.18f)+std::min(-gainDb/30.f,1.f)*.25f;
  for(int c=0;c<n;++c){const float z=x[c]*input*gain;const float shaped=std::tanh(z*(1.f+color))/(1.f+color);const float wet=z+color*(shaped-z);feedback=std::max(feedback,std::abs(wet));y[c]=x[c]+mix*(wet*output-x[c]);}
 }
};
}
