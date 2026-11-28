#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  targetDbfs = 0,
  rangeDb = 1,
  response = 2,
  activityThresholdDbfs = 3,
  sensitivity = 4,
  outputDb = 5,
  bypass = 6,
  paramCount = 7
};
inline constexpr std::array<const char*, paramCount> paramIds{"targetDbfs", "rangeDb", "response", "activityThresholdDbfs", "sensitivity", "outputDb", "bypass"};
}
