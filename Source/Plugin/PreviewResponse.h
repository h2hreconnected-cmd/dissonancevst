#pragma once
#include "../DSP/Engine.h"

namespace dissonance_ui {
struct Response {
 std::array<float,480> dry{},wet{};
 static Response render(triada::Params settings,int page){
   Response out;
   triada::Engine engine;
   engine.prepare(48000.f);
   if(page!=6){
     settings.enabled.fill(false);
     if(page>=2&&page<=5)settings.enabled[page]=true;
     settings.input=settings.output=0;
     settings.mix=1;
     settings.transientEnabled=page==8;
   }
   engine.configure(settings);
   for(int i=0;i<6;++i)engine.wet[i]=settings.enabled[i]?1.f:0.f;
   // Warm up smoothers before measuring the selected module.
   std::array<float,9600> data{};
   float* channel=data.data();
   engine.process(&channel,1,4800);
   for(int i=0;i<9600;++i){
     const float t=i/48000.f;
     float x=std::sin(6.2831853f*500*t)*(i<480?.035f:i<3000?1.45f:i<6900?.15f:.045f);
     // The default optical threshold is +15 dB. Exercise its knee without changing audio parameters.
     if(page==2&&settings.optoMode&&!settings.dissonanceMode&&i>=480&&i<3000)x*=8.f;
     if(page==3)x=.12f*std::sin(6.2831853f*250*t)+(.1f+.8f*t*5)*std::sin(6.2831853f*(200*t+48000*t*t));
     if(page==4)x=std::sin(6.2831853f*500*t);
     data[i]=x;
     if(page!=4)out.dry[i/20]=std::max(out.dry[i/20],std::abs(x));
   }
   engine.process(&channel,1,9600);
   for(int i=0;i<9600;++i){
     const float y=std::isfinite(data[i])?data[i]:0.f;
     if(page==4){
       if(i>=9120){out.dry[i-9120]=std::sin(6.2831853f*500*(i/48000.f));out.wet[i-9120]=y;}
     }else out.wet[i/20]=std::max(out.wet[i/20],std::abs(y));
   }
   return out;
 }
};
}
