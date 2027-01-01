#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);
