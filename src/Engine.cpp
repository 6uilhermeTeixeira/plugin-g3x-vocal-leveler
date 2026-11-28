#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
void Engine::prepare(double sampleRate, int, int) noexcept {
  rate_ = std::isfinite(sampleRate) ? std::clamp(sampleRate,8000.0,192000.0) : 48000.0;
  reset();
}
void Engine::reset() noexcept { energy_=0.0; gainDb_=0.0; }
void Engine::process(float* const* channels, int count, int samples) noexcept {
  if (!channels || samples<=0) return;
  count=std::clamp(count,0,2);
  const auto response=std::clamp(static_cast<int>(params_[g3x::response]),0,2);
  const double seconds[]={0.30,0.12,0.045};
  const double smooth=1.0-std::exp(-1.0/(rate_*seconds[response]));
  const double detector=1.0-std::exp(-1.0/(rate_*0.08));
  const double range=std::clamp(static_cast<double>(params_[rangeDb]),3.0,18.0);
  const double floor=std::clamp(static_cast<double>(params_[activityThresholdDbfs])
    + (0.5-static_cast<double>(params_[sensitivity]))*12.0,-80.0,-20.0);
  const double target=std::clamp(static_cast<double>(params_[targetDbfs]),-30.0,-12.0);
  const double output=std::pow(10.0,std::clamp(static_cast<double>(params_[outputDb]),-12.0,12.0)/20.0);
  for (int i=0;i<samples;++i) {
    double power=0.0;
    for(int c=0;c<count;++c) {
      if (!channels[c]) continue;
      const auto value=std::isfinite(channels[c][i]) ? channels[c][i] : 0.0F;
      power=std::max(power,static_cast<double>(value)*value);
    }
    energy_ += detector*(power-energy_);
    const double level=10.0*std::log10(std::max(energy_,1.0e-16));
    const double desired=level>floor ? std::clamp(target-level,-range,range) : 0.0;
    gainDb_ += smooth*(desired-gainDb_);
    const double gain=std::pow(10.0,gainDb_/20.0)*output;
    for(int c=0;c<count;++c) {
      if (!channels[c]) continue;
      const auto dry=std::isfinite(channels[c][i]) ? channels[c][i] : 0.0F;
      const auto result=params_[bypass]>0.5F ? dry : dry*gain;
      channels[c][i]=std::isfinite(result) ? static_cast<float>(result) : 0.0F;
    }
  }
}
}
