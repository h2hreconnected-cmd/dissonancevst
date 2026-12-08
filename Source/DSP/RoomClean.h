#pragma once
#include <array>
#include <complex>
#include <cmath>
#include <algorithm>
namespace triada {
// Fixed-size causal overlap-add STFT, 1024 samples latency, no allocations.
struct RoomClean {
 static constexpr int N=1024,H=256;
 using C=std::complex<float>;
 struct Channel {std::array<float,N> in{},out{},noise{},gain{}; std::array<C,N> f{};};
 std::array<Channel,2> ch{}; std::array<float,N> win{}; int pos=0,frames=0; bool learning=false;
 void reset(){ch={};pos=frames=0;learning=false;for(int i=0;i<N;++i)win[i]=std::sqrt(.5f-.5f*std::cos(6.283185307f*i/N));for(auto& c:ch)c.gain.fill(1);}
 static void fft(std::array<C,N>& a,bool inv){for(int i=1,j=0;i<N;++i){int b=N>>1;for(;j&b;b>>=1)j^=b;j^=b;if(i<j)std::swap(a[i],a[j]);}for(int l=2;l<=N;l*=2){C w0=std::polar(1.f,(inv?1.f:-1.f)*6.283185307f/l);for(int i=0;i<N;i+=l){C w(1,0);for(int j=0;j<l/2;++j){auto u=a[i+j],v=a[i+j+l/2]*w;a[i+j]=u+v;a[i+j+l/2]=u-v;w*=w0;}}}if(inv)for(auto& x:a)x/=N;}
 void clearProfile(){frames=0;for(auto& c:ch){c.noise.fill(0);c.gain.fill(1);}}
 void process(float* const* b,int channels,int count,bool learn,float reduction,float sensitivity,float smoothing,float mix,bool listen){if(learn&&!learning)clearProfile();learning=learn;for(int s=0;s<count;++s){for(int k=0;k<channels;++k){auto& c=ch[k];float x=b[k][s];b[k][s]=c.out[pos];c.out[pos]=0;c.in[pos]=x;}pos=(pos+1)%N;if(pos%H)continue;for(int k=0;k<channels;++k){auto& c=ch[k];for(int i=0;i<N;++i)c.f[i]=c.in[(pos+i)%N]*win[i];fft(c.f,false);for(int i=0;i<N;++i){float power=std::norm(c.f[i]);if(learn)c.noise[i]+=(power-c.noise[i])/float(frames+1);float target=frames&&!learn?std::sqrt(std::max(std::pow(10.f,-reduction/10.f),1.f-sensitivity*c.noise[i]/std::max(power,1e-12f))):1.f;c.gain[i]=smoothing*c.gain[i]+(1-smoothing)*target;float g=learn?1.f:1.f-mix+mix*c.gain[i];c.f[i]*=listen&&!learn?1.f-g:g;}fft(c.f,true);for(int i=0;i<N;++i)c.out[(pos+i)%N]+=c.f[i].real()*win[i]*.5f;}if(learn)++frames;}}
};}
