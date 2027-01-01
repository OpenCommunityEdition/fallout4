#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fAudioRumbleSmallExponent("fAudioRumbleSmallExponent:Audio", 0.4f);
SettingT<INISettingCollection> fAudioRumbleBigExponent("fAudioRumbleBigExponent:Audio", 0.5f);
SettingT<INISettingCollection> bAudioRumbleEnabled("bAudioRumbleEnabled:Audio", true);
SettingT<INISettingCollection> fSidechainDecayHalflife("fSidechainDecayHalflife:Audio", 0.75f);
SettingT<INISettingCollection> fSmallRumbleDecayHalflife("fSmallRumbleDecayHalflife:Audio", 0.01f);
SettingT<INISettingCollection> fBigRumbleDecayHalflife("fBigRumbleDecayHalflife:Audio", 0.01f);

}  // namespace
