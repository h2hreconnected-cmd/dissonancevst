#include "../Source/Plugin/PreviewResponse.h"
#include <cstdio>
using dissonance_ui::Response;

int main(){
 int checks=0, failures=0;
 auto verify=[&](int page,triada::Params a,triada::Params b,const char* name){
   auto baseline=Response::render(a,page);
   auto modified=Response::render(b,page);
   bool valid=baseline.dry==modified.dry && baseline.wet!=modified.wet;
   for(float sample:modified.wet)valid=valid&&std::isfinite(sample);
   if(!valid){std::printf("No valid response: %s\n",name);++failures;}
   ++checks;
 };
 triada::Params p;
 #define CHECK(page,field,target) do{auto changed=p;changed.field=target;verify(page,p,changed,#field);}while(0)
 CHECK(2,threshold,-33); CHECK(2,ratio,8); CHECK(2,attack,50); CHECK(2,release,250);
 CHECK(2,makeup,4); CHECK(2,compMix,.5f); CHECK(2,knee,24);
 CHECK(2,dissonanceMode,true);
 p.fetMode=true;
 CHECK(2,fetInput,8); CHECK(2,fetOutput,-5); CHECK(2,fetAttack,.75f);
 CHECK(2,fetRelease,550); CHECK(2,fetRatio,4); CHECK(2,fetMix,.2f);
 p.fetMode=false;p.optoMode=true;
 CHECK(2,optoReduction,75); CHECK(2,optoGain,4); CHECK(2,optoMix,.2f); CHECK(2,optoLimit,true);
 p.optoMode=false;
 CHECK(3,essFreq,9000); CHECK(3,essQ,3); CHECK(3,deess,-38); CHECK(3,essRange,3);
 CHECK(3,essWide,true);CHECK(3,essAdaptive,false);
 CHECK(8,transientAttack,.6f); CHECK(8,transientSustain,-.6f);
 p.transientAttack=.6f;CHECK(8,transientMix,.1f);
 p.drive=12;
 for(int i=0;i<7;++i){
   p.satMode=i;
   CHECK(4,drive,20);CHECK(4,satMix,.5f);CHECK(4,satOutput,-3);
   if(i!=0&&i!=5)CHECK(4,satBalance,.4f);
 }
 CHECK(5,truePeakMode,true);
 for(bool mode:{false,true}){
   p.truePeakMode=mode;CHECK(5,ceiling,-10);CHECK(5,limRelease,300);
 }
 CHECK(6,input,5);CHECK(6,output,-6);CHECK(6,mix,.4f);
 #undef CHECK
 std::printf("%d response checks, %d failures\n",checks,failures);
 return failures?1:0;
}
