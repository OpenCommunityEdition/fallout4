#include "bsmain/xinisetting.h"

namespace BSPrecomputedVisibility {

SettingT<INISettingCollection> bPreCulledObjectsEnabled("bPreCulledObjectsEnabled:General", true);
SettingT<INISettingCollection> fPreVisCameraBufferNear("fPreVisCameraBufferNear:General", 16.0f);
SettingT<INISettingCollection> fPreVisCameraZShift("fPreVisCameraZShift:General", 18.0f);
SettingT<INISettingCollection> DoMultithreadedVisQuery("bDoMultithreadedVisQuery:General", true);
SettingT<INISettingCollection> fAccurateOcclusionThresholdDefault("fAccurateOcclusionThreshold:General", 768.0f);

}  // namespace BSPrecomputedVisibility
