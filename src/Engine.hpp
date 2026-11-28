#pragma once
#include <array>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
  void prepare(double sampleRate, int maxBlockSize, int channels) noexcept;
  void reset() noexcept;
  void setParameters(const std::array<float, paramCount>& values) noexcept { params_=values; }
  void process(float* const* channels, int channelCount, int sampleCount) noexcept;
  int latencySamples() const noexcept { return 0; }
private:
  std::array<float,paramCount> params_{};
  double rate_{48000.0}, energy_{}, gainDb_{};
};
}
