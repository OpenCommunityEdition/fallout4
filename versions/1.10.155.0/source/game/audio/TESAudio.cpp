#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bRegionSoundsEnabled("bRegionSoundsEnabled:Audio", true);
SettingT<INISettingCollection> fRegionSoundPlacementBase("fRegionRandomSoundPlacementBase:Audio", 100.0f);
SettingT<INISettingCollection> fRegionSoundPlacementRandomOffset("fRegionSoundPlacementRandomOffset:Audio", 650.0f);
SettingT<INISettingCollection> fRegionSoundPlacementZOffset("fRegionSoundPlacementZOffset:Audio", 256.0f);
SettingT<INISettingCollection> uRegionSoundsAllowedPerUpdate("uRegionSoundsAllowedPerUpdate:Audio", 1u);
SettingT<INISettingCollection> fASFadeInTime("fASFadeInTime:Audio", 1.5f);
SettingT<INISettingCollection> fASFadeOutTime("fASFadeOutTime:Audio", 6.0f);
SettingT<INISettingCollection> fASWeatherFadeOutSecs("fASWeatherFadeOutSecs:Audio", 2.0f);
SettingT<INISettingCollection> fASWeatherFadeInSecs("fASWeatherFadeInSecs:Audio", 2.0f);
SettingT<INISettingCollection> fRegionLoopFadeInTime("fRegionLoopFadeInTime:Audio", 6.0f);
SettingT<INISettingCollection> fRegionLoopFadeOutTime("fRegionLoopFadeOutTime:Audio", 8.0f);
SettingT<INISettingCollection> uWeaponSoundOverlapFadeMSecs("uWeaponSoundOverlapFadeMSecs:Audio", 500u);
SettingT<INISettingCollection> fReverbTransitionTime("fReverbTransitionTime:Audio", 0.5f);
SettingT<INISettingCollection> fMenuModeFadeOutTime("fMenuModeFadeOutTime:Audio", 3.0f);
SettingT<INISettingCollection> fMenuModeFadeInTime("fMenuModeFadeInTime:Audio", 1.0f);
SettingT<INISettingCollection> uAudioThreadSleepTimeMenuMode("uAudioThreadSleepTimeMenuMode:Audio", 1u);
SettingT<INISettingCollection> uAudioThreadSleepTimeGameMode("uAudioThreadSleepTimeGameMode:Audio", 33u);

}  // namespace

namespace TESAudio {

SettingT<INIPrefSettingCollection> fAudioMasterVolume("fAudioMasterVolume:AudioMenu", 1.0f);

}  // namespace TESAudio

namespace TESAudio { namespace {

SettingT<INISettingCollection> fSnapshotTransitionSecsDefault("fSnapshotTransitionSecsDefault:Audio", 0.5f);
SettingT<INISettingCollection> fSnapshotTransitionSecsQuick("fSnapshotTransitionSecsQuick:Audio", 0.125f);

}}  // namespace TESAudio

namespace TESAudio { namespace VoiceCategoryMgmt {

SettingT<INISettingCollection> fInterestingHighlightRadius("fInterestingHighlightRadius:Audio", 875.0f);
SettingT<INISettingCollection> fNearbyHighlightRadius("fNearbyHighlightRadius:Audio", 250.0f);
SettingT<INISettingCollection> fVoiceCategoryChangeFadeSecs("fVoiceCategoryChangeFadeSecs:Audio", 1.0f);
SettingT<INISettingCollection> fDialogueDuckingCooldownSecs("fDialogueDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fInterestingDuckingCooldownSecs("fInterestingDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fNearbyDuckingCooldownSecs("fNearbyDuckingCooldownSecs:Audio", 0.25f);

}}  // namespace TESAudio::VoiceCategoryMgmt

namespace TESAudio { namespace DuckingMgmt {

SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeOut("fNonDialogVoiceDuckingFadeOut:Audio", 0.7f);
SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeIn("fNonDialogVoiceDuckingFadeIn:Audio", 2.0f);

}}  // namespace TESAudio::DuckingMgmt
