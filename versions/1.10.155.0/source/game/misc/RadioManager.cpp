#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fRadioPathSearchInterval("fRadioPathSearchInterval:General", 5.0f);
SettingT<INISettingCollection> fRadioRadiusCheckInterval("fRadioRadiusCheckInterval:General", 0.5f);
SettingT<INISettingCollection> fRadioStaleLocInterval("fRadioStaleLocInterval:General", 1.0f);
SettingT<INISettingCollection> fRadioMinSignalLevel("fRadioMinSignalLevel:General", 0.05f);
SettingT<INISettingCollection> uMaxRadioPathSearchesPerFrame("uMaxRadioPathSearchesPerFrame:General", 1u);
SettingT<INISettingCollection> fRadioPathSearchFailTimeMult("fRadioPathSearchFailTimeMult:General", 4.0f);

}  // namespace
