#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
