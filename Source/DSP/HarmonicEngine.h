#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace triada {
// Independent, allocation-free mono/stereo nonlinear processor.
// ADAA1 for a piecewise rational soft clipper with asymmetric knees.
struct HarmonicEngine {
 struct Settings {
  float driveDb=0.f, balance=0.f, mix=0.f, outputDb=0.f, adaptive=0.f, kneeScale=1.f;
 };
 struct Channel { double previous=0, dcInput=0, dcOutput=0; bool primed=false; };
 std::array<Channel,2> channels{};
 double sr=48000, drive=1, balance=0, mix=0, output=1, adaptive=0, envelope=0, kneeScale=1;
 double smoothCoef=0, attackCoef=0, releaseCoef=0, dcCoef=0;
 Settings target{};
 static double finite(double x,double fallback=0) noexcept {return std::isfinite(x)?x:fallback;}
 static double gain(double db) noexcept {return std::pow(10.,db/20.);}
 static double follow(double old,double next,double c) noexcept {return next+c*(old-next);}
 void prepare(double rate) noexcept {
  *this=HarmonicEngine{};
  sr=std::clamp(finite(rate,48000),8000.,384000.);
  smoothCoef=std::exp(-1./(.010*sr));
  attackCoef=std::exp(-1./(.005*sr));
  releaseCoef=std::exp(-1./(.150*sr));
  dcCoef=std::exp(-2.*3.141592653589793*5./sr);
 }
 void configure(Settings s) noexcept {
  target.driveDb=float(std::clamp(finite(s.driveDb),0.,24.));
  target.balance=float(std::clamp(finite(s.balance),-1.,1.));
  target.mix=float(std::clamp(finite(s.mix),0.,1.));
  target.outputDb=float(std::clamp(finite(s.outputDb),-24.,12.));
  target.adaptive=float(std::clamp(finite(s.adaptive),0.,1.));target.kneeScale=float(std::clamp(finite(s.kneeScale,1),.2,4.));
 }
 // f(z)=z/(1+k*abs(z)); F is its continuous antiderivative.
 static double shape(double z,double kp,double kn) noexcept {
  double k=z>=0?kp:kn; return z/(1.+k*std::abs(z));
 }
 static double primitive(double z,double kp,double kn) noexcept {
  double k=z>=0?kp:kn, a=std::abs(z), t=k*a;
  if(t<1e-4) return a*a*(.5-t/3.+t*t/4.-t*t*t/5.);
  return (t-std::log1p(t))/(k*k);
 }
 static double adaa(double z,double prev,double kp,double kn) noexcept {
  double d=z-prev;
  if(std::abs(d)<1e-5*(1.+std::max(std::abs(z),std::abs(prev))))
   return shape((z+prev)*.5,kp,kn);
  return (primitive(z,kp,kn)-primitive(prev,kp,kn))/d;
 }
 // One call per sample frame; linked detector, independent channel history.
 // Caller must prepare before use; configure on the audio thread or while stopped.
 void process(const float* in,float* out,int count) noexcept {
  if(!in||!out||count<1||count>2)return;
  double peak=0; for(int c=0;c<count;++c)peak=std::max(peak,std::abs(finite(in[c])));
  envelope=follow(envelope,peak,peak>envelope?attackCoef:releaseCoef);
  drive=follow(drive,gain(target.driveDb),smoothCoef);
  balance=follow(balance,target.balance,smoothCoef);
  mix=follow(mix,target.mix,smoothCoef);
  output=follow(output,gain(target.outputDb),smoothCoef);
  adaptive=follow(adaptive,target.adaptive,smoothCoef);kneeScale=follow(kneeScale,target.kneeScale,smoothCoef);
  // Reduce drive on loud material, never boost quiet/noisy material.
  double d=1.+(drive-1.)/(1.+adaptive*4.*envelope);
  // Negative balance increases asymmetry; positive favours odd symmetry.
  double asym=.8*std::max(0.,-balance);
  double k=(.35+.35*std::max(0.,balance))*kneeScale;
  double kp=k*(1.+asym),kn=k*(1.-asym);
  for(int c=0;c<count;++c){
   auto& st=channels[c]; double x=finite(in[c]), z=std::clamp(x*d,-64.,64.);
   double wet=st.primed?adaa(z,st.previous,kp,kn):shape(z,kp,kn);
   st.previous=z; st.primed=true;
   // Approximate half-sample dry alignment for the ADAA path is not
   // applied to bypass: preserve exact dry signal when mix is zero.
   double hp=wet-st.dcInput+dcCoef*st.dcOutput;
   st.dcInput=wet; st.dcOutput=std::abs(hp)<1e-20?0.:hp;
   out[c]=float(x+mix*(hp*output-x));
  }
 }
};
}
