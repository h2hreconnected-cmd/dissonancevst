#pragma once
#include <array>
#include <atomic>
#include <complex>
#include <cmath>
#include <algorithm>
namespace triada {
// Fixed-size causal overlap-add STFT, 2048 samples latency, no allocations.
struct RoomClean {
 static constexpr int N=2048,H=512;
 using C=std::complex<float>;
 struct Channel {std::array<float,N> in{},out{},noise{},gain{},smooth{},minimum{},previous{}; std::array<C,N> f{};};
 std::array<Channel,2> ch{}; std::array<float,N> win{}; int pos=0,frames=0; bool learning=false; int adaptiveFrames=0; float sampleRate=48000.f; float removedDb=0; std::array<std::atomic<float>,N/2+1> inputSpec{}, outputSpec{}, noiseSpec{};
 void reset(){ch={};pos=frames=adaptiveFrames=0;learning=false;for(int i=0;i<N;++i)win[i]=std::sqrt(.5f-.5f*std::cos(6.283185307f*i/N));for(auto& c:ch)c.gain.fill(1);}
 static void fft(std::array<C,N>& a,bool inv){for(int i=1,j=0;i<N;++i){int b=N>>1;for(;j&b;b>>=1)j^=b;j^=b;if(i<j)std::swap(a[i],a[j]);}for(int l=2;l<=N;l*=2){C w0=std::polar(1.f,(inv?1.f:-1.f)*6.283185307f/l);for(int i=0;i<N;i+=l){C w(1,0);for(int j=0;j<l/2;++j){auto u=a[i+j],v=a[i+j+l/2]*w;a[i+j]=u+v;a[i+j+l/2]=u-v;w*=w0;}}}if(inv)for(auto& x:a)x/=N;}
 void resetStream(){pos=0;learning=false;for(auto& c:ch){c.in.fill(0);c.out.fill(0);c.gain.fill(1);}}
 void clearProfile(){frames=adaptiveFrames=0;for(auto& c:ch){c.noise.fill(0);c.gain.fill(1);c.smooth.fill(0);c.minimum.fill(0);c.previous.fill(0);}}
 void process(float* const* b,int channels,int count,bool learn,float reduction,float sensitivity,float smoothing,float mix,bool listen,bool adaptive=false){if(learn&&!learning)clearProfile();learning=learn;for(int s=0;s<count;++s){for(int k=0;k<channels;++k){auto& c=ch[k];float x=std::isfinite(b[k][s])?b[k][s]:0.f;b[k][s]=c.out[pos];c.out[pos]=0;c.in[pos]=x;}pos=(pos+1)%N;if(pos%H)continue;float before=0,after=0; const float dt=H/sampleRate; const float floor=std::pow(10.f,-std::clamp(reduction,0.f,24.f)/20.f);for(int k=0;k<channels;++k){auto& c=ch[k];for(int i=0;i<N;++i)c.f[i]=c.in[(pos+i)%N]*win[i];fft(c.f,false);for(int i=0;i<N;++i){float power=std::norm(c.f[i]);if(learn)c.noise[i]+=(power-c.noise[i])/float(frames+1);
 else if(adaptive){
 // Minimum-statistics tracker with soft signal-presence protection (IMCRA-inspired).
 if(adaptiveFrames==0){c.smooth[i]=power;c.minimum[i]=power;if(!frames)c.noise[i]=power*.35f;}
 const float a=std::exp(-dt/.08f);c.smooth[i]=a*c.smooth[i]+(1-a)*power;
 c.minimum[i]=std::min(c.smooth[i],c.minimum[i]+(c.smooth[i]-c.minimum[i])*(1-std::exp(-dt/8.f)));
 const float local=c.smooth[i]/std::max(c.minimum[i],1e-12f);
 const float snr=power/std::max(c.noise[i],1e-12f);
 const float presence=std::clamp(std::max((local-1.5f)/3.f,(snr-2.f)/8.f),0.f,1.f);
 const float rate=(1-std::exp(-dt/.35f))*(.025f+.975f*(1-presence)*(1-presence));
 const float candidate=std::min(power,2.f*c.minimum[i]);
 c.noise[i]+=rate*(candidate-c.noise[i]);
 }
 const float ratio=power/std::max(c.noise[i],1e-12f);
 const float prior=.85f*c.previous[i]+.15f*std::max(0.f,ratio-1.f);
 const float keep=prior/(1.f+prior);
 const float target=(frames||adaptiveFrames||adaptive)&&!learn?std::max(floor,keep):1.f;
 const float alpha=target>c.gain[i]?std::exp(-dt/.025f):std::exp(-dt/.12f);
 c.gain[i]=alpha*c.gain[i]+(1-alpha)*target;c.previous[i]=c.gain[i]*c.gain[i]*ratio;
 }for(int i=0;i<N;++i){float power=std::norm(c.f[i]);float g=learn||(!frames&&!adaptiveFrames&&!adaptive)?1.f:.25f*c.gain[(i+N-1)%N]+.5f*c.gain[i]+.25f*c.gain[(i+1)%N];if(k==0 && i<=N/2){inputSpec[i].store(power,std::memory_order_relaxed);outputSpec[i].store(power*g*g,std::memory_order_relaxed);noiseSpec[i].store(c.noise[i],std::memory_order_relaxed);}before+=power;after+=power*g*g;c.f[i]*=listen&&!learn?1.f-g:g;}fft(c.f,true);for(int i=0;i<N;++i)c.out[(pos+i)%N]+=c.f[i].real()*win[i]*.5f;}removedDb=10.f*std::log10(std::max(before,1e-12f)/std::max(after,1e-12f));if(learn){if(frames<1000000000)++frames;}else if(adaptive){if(adaptiveFrames<1000000000)++adaptiveFrames;}}}
};}
