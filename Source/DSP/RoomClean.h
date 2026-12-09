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
 struct Channel {std::array<float,N> in{},out{},noise{},gain{}; std::array<C,N> f{};};
 std::array<Channel,2> ch{}; std::array<float,N> win{}; int pos=0,frames=0; bool learning=false; float removedDb=0; std::array<std::atomic<float>,N/2+1> inputSpec{}, outputSpec{}, noiseSpec{};
 void reset(){ch={};pos=frames=0;learning=false;for(int i=0;i<N;++i)win[i]=std::sqrt(.5f-.5f*std::cos(6.283185307f*i/N));for(auto& c:ch)c.gain.fill(1);}
 static void fft(std::array<C,N>& a,bool inv){for(int i=1,j=0;i<N;++i){int b=N>>1;for(;j&b;b>>=1)j^=b;j^=b;if(i<j)std::swap(a[i],a[j]);}for(int l=2;l<=N;l*=2){C w0=std::polar(1.f,(inv?1.f:-1.f)*6.283185307f/l);for(int i=0;i<N;i+=l){C w(1,0);for(int j=0;j<l/2;++j){auto u=a[i+j],v=a[i+j+l/2]*w;a[i+j]=u+v;a[i+j+l/2]=u-v;w*=w0;}}}if(inv)for(auto& x:a)x/=N;}
 void resetStream(){pos=0;learning=false;for(auto& c:ch){c.in.fill(0);c.out.fill(0);c.gain.fill(1);}}
 void clearProfile(){frames=0;for(auto& c:ch){c.noise.fill(0);c.gain.fill(1);}}
 void process(float* const* b,int channels,int count,bool learn,float reduction,float sensitivity,float smoothing,float mix,bool listen){if(learn&&!learning)clearProfile();learning=learn;for(int s=0;s<count;++s){for(int k=0;k<channels;++k){auto& c=ch[k];float x=std::isfinite(b[k][s])?b[k][s]:0.f;b[k][s]=c.out[pos];c.out[pos]=0;c.in[pos]=x;}pos=(pos+1)%N;if(pos%H)continue;float before=0,after=0;for(int k=0;k<channels;++k){auto& c=ch[k];for(int i=0;i<N;++i)c.f[i]=c.in[(pos+i)%N]*win[i];fft(c.f,false);for(int i=0;i<N;++i){float power=std::norm(c.f[i]);if(learn)c.noise[i]+=(power-c.noise[i])/float(frames+1);float ratio=power/std::max(c.noise[i],1e-12f); float floor=std::pow(10.f,-std::clamp(reduction,0.f,24.f)/20.f); float keep=std::sqrt(std::clamp(1.f-1.f/std::max(ratio,1.f),0.f,1.f)); float target=frames&&!learn?floor+(1.f-floor)*keep:1.f;c.gain[i]=smoothing*c.gain[i]+(1-smoothing)*target;}for(int i=0;i<N;++i){float power=std::norm(c.f[i]);float g=learn||!frames?1.f:.25f*c.gain[(i+N-1)%N]+.5f*c.gain[i]+.25f*c.gain[(i+1)%N];if(k==0 && i<=N/2){inputSpec[i].store(power,std::memory_order_relaxed);outputSpec[i].store(power*g*g,std::memory_order_relaxed);noiseSpec[i].store(c.noise[i],std::memory_order_relaxed);}before+=power;after+=power*g*g;c.f[i]*=listen&&!learn?1.f-g:g;}fft(c.f,true);for(int i=0;i<N;++i)c.out[(pos+i)%N]+=c.f[i].real()*win[i]*.5f;}removedDb=10.f*std::log10(std::max(before,1e-12f)/std::max(after,1e-12f));if(learn)++frames;}}
};}
