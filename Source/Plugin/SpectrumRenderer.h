#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace SpectrumRenderer {
inline float smooth(float previous,float target) noexcept {
 return previous+(target-previous)*(target>previous?.45f:.18f);
}
template<std::size_t N> float interpolate(const std::array<float,N>& bins,float position) noexcept {
 position=std::clamp(position,0.f,float(N-1));
 auto lo=static_cast<std::size_t>(position);
 auto hi=std::min(lo+1,N-1);
 return bins[lo]+(bins[hi]-bins[lo])*(position-float(lo));
}
}
