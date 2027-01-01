#include "bsaudio/bssoundhandle.h"
#include "bscore/bstset.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/audio/tesaudio.local.h"
#include "game/misc/radiomanager.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/tessound.h"

extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;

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

KillEmAll::KillEmAll(bool abFadeOut) : bFadeEmOut(abFadeOut) {}

bool RegionSoundIDMatch::operator()(const TESRegionSound *arRgnSnd, unsigned int auiID) const {
    return arRgnSnd->pSound->GetFormID() == auiID;
}

bool HeartbeatOffRange(float afRatio) {
    return afRatio <= 0.0f || afRatio > fPlayerHealthHeartbeatSlow.Float();
}

bool HeartbeatSlowRange(float afRatio) {
    return afRatio > fPlayerHealthHeartbeatFast.Float() && afRatio <= fPlayerHealthHeartbeatSlow.Float();
}

bool HeartbeatFastRange(float afRatio) {
    return afRatio > 0.0f && afRatio <= fPlayerHealthHeartbeatFast.Float();
}

CellAcousticSpaceListener::CellAcousticSpaceListener() : eLastCell(UNINITIALIZED) {}

SettingT<INIPrefSettingCollection> &AudioPrefSetting::QIDSetting() {
    return uIDSetting;
}

SettingT<INIPrefSettingCollection> &AudioPrefSetting::QValueSetting() {
    return fValueSetting;
}

}  // namespace

namespace TESAudio {

SettingT<INIPrefSettingCollection> fAudioMasterVolume("fAudioMasterVolume:AudioMenu", 1.0f);

}  // namespace TESAudio

namespace {

ChildMarkerSet::ChildMarkerSet() {}

}  // namespace

namespace TESAudio { namespace {

SettingT<INISettingCollection> fSnapshotTransitionSecsDefault("fSnapshotTransitionSecsDefault:Audio", 0.5f);
SettingT<INISettingCollection> fSnapshotTransitionSecsQuick("fSnapshotTransitionSecsQuick:Audio", 0.125f);

}}  // namespace TESAudio

namespace TESAudio { namespace VoiceCategoryMgmt {

DuckingModeManager::DuckingModeManager(CategoryDuckingType aType) : CooldownStartTick(0xFFFFFFFFFFFFFFFF), CooldownMS(1000), DuckingType(aType), CurrentlyDucking(false) {}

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

unsigned short InstancedIni::QCachedVal() const {
    return CachedVal;
}

DuckingAttenManager::DuckingAttenManager() : CurrentAtten(0) {}

unsigned short DuckingAttenSettings::QBGFXAtten() const {
    return BGFXAttenII.QCachedVal();
}

unsigned short DuckingAttenSettings::QHoloAtten() const {
    return HoloAttenII.QCachedVal();
}

unsigned short DuckingAttenSettings::QNHLVAtten() const {
    return NHLVAttenII.QCachedVal();
}

unsigned short DuckingAttenSettings::QHLVAtten() const {
    return HLVAttenII.QCachedVal();
}

}}  // namespace TESAudio::DuckingMgmt

namespace TESAudio { namespace {

RepeaterData::RepeaterData(const TESSound &arSoundBase, float aCountdown) : rSoundBase(arSoundBase), Countdown(aCountdown) {}

RepeaterData::~RepeaterData() {
    if (CurrSound.GetID() != 0xFFFFFFFF)
        CurrSound.FadeOutAndRelease(500);
}

}}  // namespace TESAudio
