#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bssoundcategoryhandle.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/bgsplayermusicchanger.h"
#include "game/audio/tesaudio.h"
#include "game/audio/tesaudio.local.h"
#include "game/misc/radiomanager.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/objects/bgsaddonnode.h"

extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
namespace TESAudio { void UpdateTimeSensitiveAudio(); }
namespace TESAudio { void UpdateVoiceCategories(); }
namespace TESAudio { void UpdateRegionSounds(); }
namespace RadioManager { void Update(); }
namespace TESAudio { void UpdateActiveSnapshot(); }
namespace TESAudio { void UpdateCategoryDucking(); }
namespace BGSAcousticSpaceListener { void Update(); }
namespace TESAudio { void UpdateRepeaterRefs(); }
namespace RefrAudioUtils { void UpdateRefrLoopingSounds(); }
namespace BGSAnimSoundStateManager { void Update(); }
namespace TESAudio { namespace DuckingMgmt { extern BSReadWriteLock DuckingLock; } }
namespace TESAudio { namespace DuckingMgmt { extern bool DialogueMenuDuckingQueued; } }
namespace TESAudio { namespace DuckingMgmt { void AddRemoveCategoryDucking(CategoryDuckingType, bool); } }
namespace TESAudio { namespace DuckingMgmt { extern SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeOut; } }
namespace TESAudio { namespace DuckingMgmt { void HandleDuckingFadeOutIniChange(const Setting &); } }
namespace SettingHandlerMap { void InstallSettingHandler(Setting *, void (*)(const Setting &)); }
namespace TESAudio { namespace DuckingMgmt { extern SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeIn; } }
namespace TESAudio { namespace DuckingMgmt { void HandleDuckingFadeInIniChange(const Setting &); } }
namespace TESAudio { namespace DuckingMgmt { extern DuckingAttenSettings DialogueAttenSettings; } }
namespace TESAudio { namespace DuckingMgmt { extern DuckingAttenSettings InterestingAttenSettings; } }
namespace TESAudio { namespace DuckingMgmt { extern DuckingAttenSettings HolotapeAttenSettings; } }
namespace TESAudio { namespace DuckingMgmt { extern DuckingAttenSettings HighlightAttenSettings; } }
namespace { extern BGSSoundDescriptorForm *pNoActivationSound; }
namespace { extern BSSoundHandle hPlayerStatusSoundHandle; }
namespace { void UpdateHeartbeatSound(float, BSSoundHandle &); }
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;
namespace BSAudioUtil { unsigned short ClampFadeTimeMS(unsigned int); }
namespace TESAudio { void SnapshotSaveGame(BGSSaveGameBuffer *); }
namespace BGSAcousticSpaceListener { void SaveGame(BGSSaveGameBuffer *); }
namespace TESAudio { extern SettingT<INIPrefSettingCollection> fAudioMasterVolume; }
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }
namespace { extern unsigned short WeatherFadeOutMS; }
namespace { extern unsigned short WeatherFadeInMS; }
namespace BGSAudio { BGSSoundCategory *QWeatherSoundCategory(); }
namespace BSRandom { float Float(float, float); }
namespace BSRandom { unsigned int UnsignedInt(); }
namespace { namespace MenuModeHandler { extern unsigned short MenuFadeOutMS; } }
namespace { namespace MenuModeHandler { extern unsigned short MenuFadeInMS; } }
namespace TESAudio { namespace VoiceCategoryMgmt { extern SettingT<INISettingCollection> fVoiceCategoryChangeFadeSecs; } }
namespace TESAudio { namespace VoiceCategoryMgmt { void HandleVoiceCatFadeINI(const Setting &); } }
namespace TESAudio { namespace VoiceCategoryMgmt { extern SettingT<INISettingCollection> fDialogueDuckingCooldownSecs; } }
namespace TESAudio { namespace VoiceCategoryMgmt { void HandleDialogueCtrlrINI(const Setting &); } }
namespace TESAudio { namespace VoiceCategoryMgmt { extern SettingT<INISettingCollection> fInterestingDuckingCooldownSecs; } }
namespace TESAudio { namespace VoiceCategoryMgmt { void HandleInterestingCtrlrINI(const Setting &); } }
namespace TESAudio { namespace VoiceCategoryMgmt { extern SettingT<INISettingCollection> fNearbyDuckingCooldownSecs; } }
namespace TESAudio { namespace VoiceCategoryMgmt { void HandleHighlightCtrlrINI(const Setting &); } }
namespace TESAudio { namespace VoiceCategoryMgmt { extern unsigned short VoiceCategoryChangeFadeMS; } }
namespace TESAudio { namespace DuckingMgmt { extern unsigned short usDialogDuckingFadeDownMS; } }
namespace TESAudio { namespace DuckingMgmt { extern unsigned short usDialogDuckingFadeUpMS; } }
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace BSAudioUtil { unsigned short ClampAttenDecibels(float); }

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

void HandleWeatherFadeOutIniChange(const Setting &arSetting) {
    WeatherFadeOutMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

void HandleWeatherFadeInIniChange(const Setting &arSetting) {
    WeatherFadeInMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

void ApplyWeatherAtten(BGSAcousticSpace *apSpace) {
    BGSSoundCategory *pWeatherSoundCategory = BGSAudio::QWeatherSoundCategory();
    if (pWeatherSoundCategory) {
        BSSoundCategoryHandle hSoundCategoryHandle(pWeatherSoundCategory);
        unsigned short usValue = apSpace ? apSpace->QWeatherAttenuation() : 0;
        hSoundCategoryHandle.FadeTo(false, static_cast<unsigned short>(usValue),
            static_cast<unsigned short>(usValue) == 0 ? WeatherFadeInMS : WeatherFadeOutMS);
    }
}

void RandomizeXZPosition(NiPoint3 &arPosition, float afMinAxisOffset, float afMaxAxisOffset) {
    float fFloat = BSRandom::Float(afMinAxisOffset, afMaxAxisOffset);
    arPosition.x = (BSRandom::UnsignedInt() < 0x7FFFFFFF ? fFloat * -1.0f : fFloat) + arPosition.x;
    float fFloat2 = BSRandom::Float(afMinAxisOffset, afMinAxisOffset);
    arPosition.y = (BSRandom::UnsignedInt() < 0x7FFFFFFF ? fFloat2 * -1.0f : fFloat2) + arPosition.y;
}

KillEmAll::KillEmAll(bool abFadeOut) : bFadeEmOut(abFadeOut) {}

bool RegionSoundIDMatch::operator()(const TESRegionSound *arRgnSnd, unsigned int auiID) const {
    return arRgnSnd->pSound->GetFormID() == auiID;
}

NotInRegionFinder::NotInRegionFinder(const BSTArray<TESRegionSound *, BSTArrayHeapAllocator> *apRegionSoundsA) :
                                     pRegionSoundsA(apRegionSoundsA) {}

bool NonDialogSubCategory::Matches(const BSISoundCategory *apOtherCategory, bool abExclusive) const {
    return apOtherCategory == this || (pNonDialogVoiceCategory && pNonDialogVoiceCategory->Matches(apOtherCategory, abExclusive));
}

float NonDialogSubCategory::GetCategoryVolume() const {
    if (pNonDialogVoiceCategory)
        return pNonDialogVoiceCategory->GetCategoryVolume();
    return 0.0f;
}

float NonDialogSubCategory::GetCategoryFrequency() const {
    if (pNonDialogVoiceCategory)
        return pNonDialogVoiceCategory->GetCategoryFrequency();
    return 1.0f;
}

float NonDialogSubCategory::GetMinFrequencyMult() const {
    if (pNonDialogVoiceCategory)
        return pNonDialogVoiceCategory->GetMinFrequencyMult();
    return 0.1f;
}

bool NonDialogSubCategory::GetBlockSpeedChange() const {
    if (pNonDialogVoiceCategory)
        return pNonDialogVoiceCategory->GetBlockSpeedChange();
    return false;
}

bool NonDialogSubCategory::GetSkipOPMOverrides() const {
    if (pNonDialogVoiceCategory)
        return pNonDialogVoiceCategory->GetSkipOPMOverrides();
    return false;
}

void NonDialogSubCategory::SetCategoryVolume(float afValue) {}

void NonDialogSubCategory::SetCategoryFrequency(float afValue) {}

void NonDialogSubCategory::SetCategoryPaused(bool abPaused, bool abExclusive) {
    if (abExclusive)
        bExclusivePaused = abPaused;
    else
        bBranchPaused = abPaused;
}

bool NonDialogSubCategory::CategoryPaused() const {
    return bExclusivePaused || bBranchPaused || (pNonDialogVoiceCategory && pNonDialogVoiceCategory->CategoryPaused());
}

void NonDialogSubCategory::SetCategoryMute(bool abMuted, bool abExclusive) {
    if (abExclusive)
        bExclusiveMuted = abMuted;
    else
        bBranchMuted = abMuted;
}

bool NonDialogSubCategory::CategoryMute() const {
    return bExclusiveMuted || bBranchMuted || (pNonDialogVoiceCategory && pNonDialogVoiceCategory->CategoryMute());
}

const char *NonDialogSubCategory::GetDebugID() const {
    return pDebugID;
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

void PauseUnpauseCategory(bool aPause, BSISoundCategory *apCategory, bool aExclusive, unsigned short aFadeMS) {
    if (apCategory) {
        BSSoundCategoryHandle hSoundCategoryHandle(apCategory);
        if (aPause)
            hSoundCategoryHandle.Pause(aExclusive, aFadeMS);
        else
            hSoundCategoryHandle.Unpause(aExclusive, aFadeMS);
    }
}

}  // namespace

namespace { namespace MenuModeHandler {

void HandleMenuFadeOutIniChange(const Setting &arSetting) {
    MenuFadeOutMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

void HandleMenuFadeInIniChange(const Setting &arSetting) {
    MenuFadeInMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

}}  // namespace MenuModeHandler

namespace {

const char *AudioPrefSetting::BuildSettingName(char *apDest, unsigned int auiSize, const char *apPrefix, unsigned int uiIndex,
                                               const char *apPostfix) {
    BSsprintf(apDest, auiSize, "%s%u%s", apPrefix, uiIndex, apPostfix);
    return apDest;
}

SettingT<INIPrefSettingCollection> &AudioPrefSetting::QIDSetting() {
    return uIDSetting;
}

SettingT<INIPrefSettingCollection> &AudioPrefSetting::QValueSetting() {
    return fValueSetting;
}

}  // namespace

namespace TESAudio {

SettingT<INIPrefSettingCollection> fAudioMasterVolume("fAudioMasterVolume:AudioMenu", 1.0f);

void AudioThreadPostProc() {
    BSResource::EntryDB<LipSynchAnimDB::DBTraits>::QInstance().LoadIfSameOrBetter(1, true);
}

SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting() {
    return fAudioMasterVolume;
}

void DoUpdates() {
    UpdateTimeSensitiveAudio();
    UpdateVoiceCategories();
    UpdateRegionSounds();
    RadioManager::Update();
    UpdateActiveSnapshot();
    UpdateCategoryDucking();
    BGSAcousticSpaceListener::Update();
    UpdateRepeaterRefs();
    RefrAudioUtils::UpdateRefrLoopingSounds();
    BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds();
    BGSAnimSoundStateManager::Update();
}

}  // namespace TESAudio

namespace {

ChildMarkerSet::ChildMarkerSet() {}

}  // namespace

namespace TESAudio {

void SetNoActivationSound(BGSSoundDescriptorForm *apNoActivateSnd) {
    pNoActivationSound = apNoActivateSnd;
    if (apNoActivateSnd)
        BSAudioManager::QInstance().PrecacheDescriptor(*apNoActivateSnd, 0.0f, 16, 0);
}

void UpdatePlayerHeartbeatSound(float afHealthPct) {
    UpdateHeartbeatSound(afHealthPct, hPlayerStatusSoundHandle);
}

void StopPlayerHeartbeatSound() {
    hPlayerStatusSoundHandle.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeMS(iPlayerHealthHeartbeatFadeMS.Int()));
}

void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pNoActivationSound, 0);
    ScriptedMusicState::QInstance().SaveGame(apSaveGameBuffer);
    BSTSingletonImplicit<BGSPlayerMusicChanger>::QInstance().SaveGame(apSaveGameBuffer);
    SnapshotSaveGame(apSaveGameBuffer);
    BGSAcousticSpaceListener::SaveGame(apSaveGameBuffer);
}

}  // namespace TESAudio

namespace TESAudio { namespace {

SettingT<INISettingCollection> fSnapshotTransitionSecsDefault("fSnapshotTransitionSecsDefault:Audio", 0.5f);
SettingT<INISettingCollection> fSnapshotTransitionSecsQuick("fSnapshotTransitionSecsQuick:Audio", 0.125f);

}}  // namespace TESAudio

namespace TESAudio { namespace VoiceCategoryMgmt {

DuckingModeManager::DuckingModeManager(CategoryDuckingType aType) : CooldownStartTick(0xFFFFFFFFFFFFFFFF), CooldownMS(1000),
                                       DuckingType(aType), CurrentlyDucking(false) {}

void DuckingModeManager::SetCooldownMS(unsigned int aMillisecs) {
    CooldownMS = aMillisecs;
}

SettingT<INISettingCollection> fInterestingHighlightRadius("fInterestingHighlightRadius:Audio", 875.0f);
SettingT<INISettingCollection> fNearbyHighlightRadius("fNearbyHighlightRadius:Audio", 250.0f);
SettingT<INISettingCollection> fVoiceCategoryChangeFadeSecs("fVoiceCategoryChangeFadeSecs:Audio", 1.0f);
SettingT<INISettingCollection> fDialogueDuckingCooldownSecs("fDialogueDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fInterestingDuckingCooldownSecs("fInterestingDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fNearbyDuckingCooldownSecs("fNearbyDuckingCooldownSecs:Audio", 0.25f);

void HandleVoiceCatFadeINI(const Setting &arSetting) {
    VoiceCategoryChangeFadeMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

void InitVoiceCategorizer() {
    SettingHandlerMap::InstallSettingHandler(&fVoiceCategoryChangeFadeSecs, HandleVoiceCatFadeINI);
    SettingHandlerMap::InstallSettingHandler(&fDialogueDuckingCooldownSecs, HandleDialogueCtrlrINI);
    SettingHandlerMap::InstallSettingHandler(&fInterestingDuckingCooldownSecs, HandleInterestingCtrlrINI);
    SettingHandlerMap::InstallSettingHandler(&fNearbyDuckingCooldownSecs, HandleHighlightCtrlrINI);
}

}}  // namespace TESAudio::VoiceCategoryMgmt

namespace TESAudio { namespace DuckingMgmt {

SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeOut("fNonDialogVoiceDuckingFadeOut:Audio", 0.7f);
SettingT<INISettingCollection> fNonDialogVoiceDuckingFadeIn("fNonDialogVoiceDuckingFadeIn:Audio", 2.0f);

void HandleDuckingFadeOutIniChange(const Setting &arSetting) {
    usDialogDuckingFadeDownMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

void HandleDuckingFadeInIniChange(const Setting &arSetting) {
    usDialogDuckingFadeUpMS = BSAudioUtil::ClampFadeTimeSeconds(arSetting.Float());
}

unsigned short InstancedIni::QCachedVal() const {
    return CachedVal;
}

void InstancedIni::InitSettingHandler() {
    RegisterII(&TheINI, this);
    SettingHandlerMap::InstallSettingHandler(&TheINI, HandleINIChange);
}

void AttenInstancedIni::UpdateCachedVal(const Setting &arSetting) {
    CachedVal = BSAudioUtil::ClampAttenDecibels(arSetting.Float() * -1.0f);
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

void FadeCategory(BSISoundCategory *apCategory, unsigned short ausTarget, unsigned short ausTime, bool aExclusive) {
    if (apCategory) {
        BSSoundCategoryHandle hSoundCategoryHandle(apCategory);
        hSoundCategoryHandle.FadeTo(aExclusive, ausTarget, ausTime);
    }
}

void SetDialogueDuckingQueued(bool aQueued) {
    DuckingLock.LockForWrite();
    DialogueMenuDuckingQueued = aQueued;
    DuckingLock.UnlockWrite();
}

void ResolveQueuedDialogueDucking() {
    DuckingLock.LockForWrite();
    if (DialogueMenuDuckingQueued) {
        DialogueMenuDuckingQueued = false;
        AddRemoveCategoryDucking(DIALOGUE_MENU, true);
    }
    DuckingLock.UnlockWrite();
}

}}  // namespace TESAudio::DuckingMgmt

namespace TESAudio {

void ActivateCategoryDucking(CategoryDuckingType aeType) {
    if (aeType == DIALOGUE_MENU) {
        DuckingMgmt::DuckingLock.LockForWrite();
        DuckingMgmt::DialogueMenuDuckingQueued = true;
        DuckingMgmt::DuckingLock.UnlockWrite();
    } else {
        DuckingMgmt::AddRemoveCategoryDucking(aeType, true);
    }
}

void DisableCategoryDucking(CategoryDuckingType aeType) {
    if (aeType == DIALOGUE_MENU) {
        DuckingMgmt::DuckingLock.LockForWrite();
        DuckingMgmt::DialogueMenuDuckingQueued = false;
        DuckingMgmt::DuckingLock.UnlockWrite();
    }
    DuckingMgmt::AddRemoveCategoryDucking(aeType, false);
}

void InitCategoryDucking() {
    SettingHandlerMap::InstallSettingHandler(&DuckingMgmt::fNonDialogVoiceDuckingFadeOut, DuckingMgmt::HandleDuckingFadeOutIniChange);
    SettingHandlerMap::InstallSettingHandler(&DuckingMgmt::fNonDialogVoiceDuckingFadeIn, DuckingMgmt::HandleDuckingFadeInIniChange);
    DuckingMgmt::DialogueAttenSettings.InstallSettingHandlers();
    DuckingMgmt::InterestingAttenSettings.InstallSettingHandlers();
    DuckingMgmt::HolotapeAttenSettings.InstallSettingHandlers();
    DuckingMgmt::HighlightAttenSettings.InstallSettingHandlers();
}

}  // namespace TESAudio

namespace TESAudio { namespace {

RepeaterData::RepeaterData(const TESSound &arSoundBase, float aCountdown) : rSoundBase(arSoundBase), Countdown(aCountdown) {}

RepeaterData::~RepeaterData() {
    if (CurrSound.GetID() != 0xFFFFFFFF)
        CurrSound.FadeOutAndRelease(500);
}

}}  // namespace TESAudio
