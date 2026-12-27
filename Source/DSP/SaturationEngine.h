#pragma once
#include "HarmonicEngine.h"
namespace triada {
// Character models, not circuit or tape emulations. One state per model.
struct SaturationEngine {
 std::array<HarmonicEngine,5> engines{};
 std::array<double,7> weights{1,0,0,0,0,0,0};
 std::array<double,2> clipPrevious{},clipDcIn{},clipDcOut{};
 std::array<bool,2> clipPrimed{};
 double sr=48000,fade=0,dc=0,drive=1,output=1,mix=1,clipDrive=1,clipOut=1,clipMix=1;
 float driveDb=0;int mode=0;
 void prepare(double rate) noexcept {
  *this=SaturationEngine{};sr=std::clamp(HarmonicEngine::finite(rate,48000),8000.,384000.);
  fade=std::exp(-1./(.010*sr));dc=std::exp(-6.283185307179586*5./sr);
  for(auto& e:engines)e.prepare(sr);
 }
 void configure(int m,float d,float b,float o,float wet) noexcept {
  mode=std::clamp(m,0,6);driveDb=d;drive=HarmonicEngine::gain(d);output=HarmonicEngine::gain(o);mix=std::clamp(wet,0.f,1.f);
  const float bias[]={-.65f,0.f,.55f,0.f,-.3f};
  const float knee[]={.65f,.4f,1.4f,.9f,.8f};
  const float adapt[]={0.f,.15f,0.f,0.f,.65f};
  for(int i=0;i<5;++i)engines[i].configure({d,std::clamp(b+bias[i],-1.f,1.f),float(mix),o,adapt[i],knee[i]});
 }
 static double clipIntegral(double z) noexcept {double a=std::abs(z);return a<=1?.5*a*a:a-.5;}
 void process(const float* x,float* y,int n) noexcept {
  if(!x||!y||n<1||n>2)return;
  for(int i=0;i<7;++i)weights[i]=HarmonicEngine::follow(weights[i],i==mode?1.:0.,fade);
  for(int c=0;c<n;++c){double z=x[c];double legacy=driveDb>0?std::tanh(z*drive)/std::sqrt(drive):z;y[c]=float(weights[0]*(z+mix*(legacy*output-z)));}
  constexpr int ids[]={1,2,3,4,6};
  for(int i=0;i<5;++i){
   if(weights[ids[i]]<1e-8&&mode!=ids[i]){weights[ids[i]]=0;continue;}
   float wet[2]{};engines[i].process(x,wet,n);
   for(int c=0;c<n;++c)y[c]+=float(weights[ids[i]]*wet[c]);
  }
  clipDrive=HarmonicEngine::follow(clipDrive,drive,fade);clipOut=HarmonicEngine::follow(clipOut,output,fade);clipMix=HarmonicEngine::follow(clipMix,mix,fade);
  if(weights[5]>1e-8||mode==5)for(int c=0;c<n;++c){
   double z=std::clamp(double(x[c])*clipDrive,-64.,64.),prev=clipPrevious[c],diff=z-prev;
   double v=clipPrimed[c]&&std::abs(diff)>1e-7?(clipIntegral(z)-clipIntegral(prev))/diff:std::clamp(clipPrimed[c]?(z+prev)*.5:z,-1.,1.);
   clipPrevious[c]=z;clipPrimed[c]=true;
   double hp=v-clipDcIn[c]+dc*clipDcOut[c];clipDcIn[c]=v;clipDcOut[c]=std::abs(hp)<1e-20?0:hp;
   y[c]+=float(weights[5]*(x[c]+clipMix*(hp*clipOut-x[c])));
  }
 }
};
}
