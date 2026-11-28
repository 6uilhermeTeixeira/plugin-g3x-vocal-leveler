#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main() {
  g3x::Engine e; e.prepare(48000,512,1);
  std::array<float,g3x::paramCount> p{};
  p[g3x::targetDbfs]=-20; p[g3x::rangeDb]=9; p[g3x::response]=2;
  p[g3x::activityThresholdDbfs]=-55; p[g3x::sensitivity]=0.5F;
  e.setParameters(p);
  std::vector<float> audio(48000,0.02F); float* ch[]{audio.data()};
  e.process(ch,1,static_cast<int>(audio.size()));
  if (!(audio.back()>0.04F && audio.back()<0.06F)) return 1;
  audio.assign(48000,0.0F); ch[0]=audio.data();
  e.process(ch,1,static_cast<int>(audio.size()));
  for(float x:audio) if(x!=0.0F) return 2;
  e.reset(); p[g3x::bypass]=1; e.setParameters(p);
  audio.assign(128,0.1F); ch[0]=audio.data(); e.process(ch,1,128);
  return audio[0]==0.1F ? 0 : 3;
}
