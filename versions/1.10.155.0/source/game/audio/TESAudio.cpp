#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bssoundcategoryhandle.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/ui.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayermusicchanger.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/audio/tesaudio.h"
#include "game/audio/tesaudio.local.h"
#include "game/misc/radiomanager.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregiondatasound.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace TESAudio { void SetAcousticSpace(BGSAcousticSpace &arSpace); }
namespace { extern BSPointerHandle<TESObjectREFR> hCurrentSpaceRef; }
namespace { extern BSSpinLock SpaceLock; }
namespace { void UpdateAcousticChildMarkers(BSPointerHandle<TESObjectREFR> aSpaceRef, bool aActivate); }
namespace { void RegisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef); }
namespace { void UnregisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef); }
namespace BGSAudio { BGSSoundCategory *QWeatherSoundCategory(); }
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float afSeconds); }
namespace { extern BGSAcousticSpace *pCurrentSpace; }
namespace { extern BGSReverbParameters *pReverbOverride; }
namespace { extern BSSoundHandle AmbientLoop; }
namespace { extern SettingT<INISettingCollection> fASFadeInTime; }
namespace { extern SettingT<INISettingCollection> fASFadeOutTime; }
namespace { extern SettingT<INISettingCollection> fReverbTransitionTime; }
namespace { extern unsigned short WeatherFadeInMS; }
namespace { extern unsigned short WeatherFadeOutMS; }
namespace { extern BGSSoundDescriptorForm *pNoActivationSound; }
namespace TESAudio { namespace DuckingMgmt { extern BSReadWriteLock DuckingLock; } }
namespace TESAudio { namespace DuckingMgmt { extern bool DialogueMenuDuckingQueued; } }
namespace TESAudio { namespace DuckingMgmt { void AddRemoveCategoryDucking(TESAudio::CategoryDuckingType aParamType, bool aAdd); } }
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;
namespace BSAudioUtil { unsigned short ClampFadeTimeMS(unsigned int auiMilliseconds); }
namespace { extern float flastHealthRatio; }
namespace BGSAudio { BGSSoundCategory *QMasterSoundCategory(); }
namespace { extern bool ESMLoaded; }
namespace { namespace PlayerOPMMgr { void SetSoundFrequencyMult(float afMultiplier); } }
static float flastPlayerMultS = 1.0f;
static float flastTargetMultS = 1.0f;
namespace { extern BSSpinLock AllAudioPauseLock; }
namespace { extern int AllAudioPauseCount; }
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
namespace { extern BSSoundHandle hPlayerStatusSoundHandle; }
namespace { void UpdateHeartbeatSound(float, BSSoundHandle &); }
namespace BSAudioUtil { unsigned short ClampFadeTimeMS(unsigned int); }
namespace TESAudio { void SnapshotSaveGame(BGSSaveGameBuffer *); }
namespace BGSAcousticSpaceListener { void SaveGame(BGSSaveGameBuffer *); }
namespace TESAudio { extern SettingT<INIPrefSettingCollection> fAudioMasterVolume; }
namespace BSAudioUtil { unsigned short ClampFadeTimeSeconds(float); }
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
namespace { namespace MenuModeHandler { extern unsigned int RadioPauseCounter; } }
extern const float fSecondsPerMillisecondC;
void BSmemset(void *, int, unsigned __int64);
namespace { namespace MenuModeHandler { extern MenuModeHandler::MenuModeCounterListener MenuListener; } }
namespace { namespace MenuModeHandler { bool ModifyPauseCounter(unsigned int &arCounter, int aModifier, bool &arIsPaused); } }
#undef BS_FILE
#define BS_FILE "Audio\\TESAudio.cpp"
namespace { namespace MenuModeHandler { extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> AudioIgnoresMenu; } }
namespace { namespace MenuModeHandler { extern BSTSet<BGSSoundCategory *, BSTScatterTableDefaultHashPolicy> PausableUICats; } }
namespace { void PauseUnpauseCategory(bool aPause, BSISoundCategory *apCategory, bool aExclusive, unsigned short aFadeMS); }
namespace { namespace MenuModeHandler { void PauseUnpauseSFXCategories(bool aPause, unsigned short aFadeMS); } }
namespace { namespace MenuModeHandler { extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> PausesRadio; } }
namespace { namespace MenuModeHandler { extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> PlayerIgnoresMenu; } }
namespace { namespace MenuModeHandler { extern unsigned int PlayerPauseCounter; } }
namespace InterfaceStrings { const BSFixedString &QLoadingMenu(); }
namespace BGSAudio { BGSSoundCategory *QPauseDuringLoadingMenuCategory(); }
namespace BGSAudio { BGSSoundCategory *QPlayerVoiceSoundCategory(); }
namespace { namespace MenuModeHandler { extern unsigned int SFXPauseCounter; } }
namespace { bool GetSliderSettingFor(unsigned int auiCategoryID, AudioPrefSetting *&arpSettingsOut); }
namespace { extern BSSpinLock AcousticChildLock; }
namespace { extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> AcousticChildMarkerMap; }
namespace RefrAudioUtils { void ControlParentedMarkers(TESObjectREFR &, bool, bool); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace { void RevertAcousticChildMarkers(); }
namespace TESAudio { namespace { extern BSTPriorityQueue<TESAudio::SnapshotEntry, TESAudio::SnapshotCompareFunctor, BSTDefaultBinaryHeap> SnapQueue; } }
namespace TESAudio { namespace { extern BSSpinLock SnapshotLock; } }
namespace TESAudio { namespace { extern BSTHashMap<BGSSoundCategory *, TESAudio::SnapTransitionData, BSTDefaultScatterTable> SnapTransitionM; } }
namespace TESAudio { namespace { void TransitionActiveSnapshot(const BGSSoundCategorySnapshot *apNewSnap, float afTransitionSecs); } }
namespace TESAudio { namespace { extern const BGSSoundCategorySnapshot * pCurrentSnapshot; } }
namespace TESAudio { namespace { extern unsigned __int64 uiSnapTransitionEnd; } }
namespace TESAudio { namespace { extern unsigned __int64 uiSnapTransitionLastUpdate; } }
namespace TESAudio { namespace VoiceCategoryMgmt { bool RefIsInDialogueWithPlayer(TESObjectREFR &arRef); } }
namespace TESAudio { namespace VoiceCategoryMgmt { bool IsDialogueOPM(const BGSSoundOutput *apOutputModel); } }
namespace TESAudio { namespace DuckingMgmt { extern BSTSet<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy> ActiveDuckingTypes; } }
namespace TESAudio { namespace DuckingMgmt { extern TESAudio::DuckingMgmt::DuckingAttenManager BGFXAttenMgr; } }
namespace TESAudio { namespace DuckingMgmt { void FadeCategory(BSISoundCategory *apCategory, unsigned short ausTarget, unsigned short ausTime, bool aExclusive); } }
namespace TESAudio { namespace DuckingMgmt { extern TESAudio::DuckingMgmt::DuckingAttenManager HLVAttenMgr; } }
namespace { extern NonDialogSubCategory HighlightSpeech; }
namespace TESAudio { namespace DuckingMgmt { extern TESAudio::DuckingMgmt::DuckingAttenManager HolotapeAttenMgr; } }
namespace TESAudio { namespace DuckingMgmt { extern TESAudio::DuckingMgmt::DuckingAttenManager NHLVAttenMgr; } }
namespace { extern NonDialogSubCategory NonHighlightSpeech; }
namespace BGSAudio { BGSSoundCategory *QFadeFXDuringDialogueSoundCategory(); }
namespace BGSAudio { BGSSoundCategory *QHolotapeSoundCategory(); }
namespace BGSAudio { BGSSoundCategory *QMusicCategory(); }
namespace BGSAudio { BGSSoundCategory *QPipboyRadioSoundCategory(); }
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;
namespace InterfaceStrings { const BSFixedString &QBarterMenu(); }
namespace InterfaceStrings { const BSFixedString &QBookMenu(); }
namespace InterfaceStrings { const BSFixedString &QConsoleNativeUIMenu(); }
namespace InterfaceStrings { const BSFixedString &QContainerMenu(); }
namespace InterfaceStrings { const BSFixedString &QCreationClubMenu(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InterfaceStrings { const BSFixedString &QFaderMenu(); }
namespace InterfaceStrings { const BSFixedString &QLevelUpMenu(); }
namespace InterfaceStrings { const BSFixedString &QLockpickingMenu(); }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
namespace InterfaceStrings { const BSFixedString &QMessageBoxMenu(); }
namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }
namespace InterfaceStrings { const BSFixedString &QPipboyOpeningSequenceMenu(); }
namespace InterfaceStrings { const BSFixedString &QSPECIALMenu(); }
namespace InterfaceStrings { const BSFixedString &QSleepWaitMenu(); }
namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
namespace InterfaceStrings { const BSFixedString &QTutorialMenu(); }

namespace {

const float fRegionUpdateTimeSecC = fSecondsPerMillisecondC * 500.0f;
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
BSSpinLock SpaceLock;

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

NonDialogSubCategory::NonDialogSubCategory(const char *apDebugID)
    : pDebugID(apDebugID ? apDebugID : ""), bExclusivePaused(false), bBranchPaused(false), bExclusiveMuted(false), bBranchMuted(false) {
    BSmemset(usAttenuation, 0, sizeof(usAttenuation));
}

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

void UpdateHeartbeatSound(float afHealthRatio, BSSoundHandle &arHandle) {
    if (!(afHealthRatio > 0.0f && afHealthRatio <= fPlayerHealthHeartbeatSlow.uValue.f) && arHandle.IsPlaying()) {
        arHandle.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeMS(iPlayerHealthHeartbeatFadeMS.uValue.i));
    } else {
        TESForm *sound = 0;
        if (afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f && afHealthRatio <= fPlayerHealthHeartbeatSlow.uValue.f
            && (!(flastHealthRatio > fPlayerHealthHeartbeatFast.uValue.f && flastHealthRatio <= fPlayerHealthHeartbeatSlow.uValue.f)
            || !arHandle.IsPlaying())) {
            sound = BGSDefaultObjectManager::GetDefaultObject(DO_HEART_SLOW_SOUND);
        } else if (afHealthRatio > 0.0f && afHealthRatio <= fPlayerHealthHeartbeatFast.uValue.f && (!(flastHealthRatio > 0.0f
            && flastHealthRatio <= fPlayerHealthHeartbeatFast.uValue.f) || !arHandle.IsPlaying()))
            sound = BGSDefaultObjectManager::GetDefaultObject(DO_HEART_FAST_SOUND);
        if (sound) {
            arHandle.Stop();
            arHandle.Release(true);
            BSAudioManager::QInstance().GetSoundHandle(arHandle, *static_cast<BGSSoundDescriptorForm *>(sound), 0.0f, 0, 0);
            arHandle.SetAssumeSuccess(true);
            arHandle.Play();
        }
    }
    flastHealthRatio = afHealthRatio;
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

void InitSDM() {
    AutoMemContext tempMemContext(MC_AUDIO_SOUND, true, BS_FILE, 498);
    PausesRadio.Clear();
    PausesRadio.AddElement(InterfaceStrings::QConsole());
    PausesRadio.AddElement(InterfaceStrings::QConsoleNativeUIMenu());
    PausesRadio.AddElement(InterfaceStrings::QPauseMenu());

    PlayerIgnoresMenu.Clear();
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QBarterMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QBookMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QContainerMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QExamineMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QLevelUpMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QLockpickingMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QSleepWaitMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QSPECIALMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QTerminalMenu());
    PlayerIgnoresMenu.AddElement(InterfaceStrings::QTutorialMenu());

    AudioIgnoresMenu.Clear();
    AudioIgnoresMenu.AddElement(InterfaceStrings::QFaderMenu());
    AudioIgnoresMenu.AddElement(InterfaceStrings::QMainMenu());
    AudioIgnoresMenu.AddElement(InterfaceStrings::QPipboyOpeningSequenceMenu());
    AudioIgnoresMenu.AddElement(InterfaceStrings::QCreationClubMenu());

    SettingHandlerMap::InstallSettingHandler(&fMenuModeFadeOutTime, HandleMenuFadeOutIniChange);
    SettingHandlerMap::InstallSettingHandler(&fMenuModeFadeInTime, HandleMenuFadeInIniChange);

    PausableUICats.Clear();
    TESDataHandler::QInstance().ForEachFormOfType(SNCT_ID, [](TESForm *apForm) -> BSContainer::ForEachResult {
        BGSSoundCategory *pcat = static_cast<BGSSoundCategory *>(apForm);
        if (!pcat->GetDeleted() && pcat->QPauseDuringStartMenu())
            PausableUICats.AddElement(pcat);
        return BSContainer::Continue;
    });

    // Menus that are open already do not send an event any more.
    BSScrapArray<BSFixedString> menusToCheck;
    menusToCheck.Add(InterfaceStrings::QConsole());
    menusToCheck.Add(InterfaceStrings::QConsoleNativeUIMenu());
    menusToCheck.Add(InterfaceStrings::QMessageBoxMenu());
    menusToCheck.ForEach([](const BSFixedString &aMenuName) -> BSContainer::ForEachResult {
        if (UI::QInstance().GetMenuOpen(aMenuName)) {
            MenuModeCounterChangedEvent evt(aMenuName, true);
            MenuListener.ProcessEvent(evt, nullptr);
        }
        return BSContainer::Continue;
    });
    UI::QInstance().BSTEventSource<MenuModeCounterChangedEvent>::RegisterSink(&MenuListener);
}

void KillSDM() {
    UI::QInstance().BSTEventSource<MenuModeCounterChangedEvent>::UnregisterSink(&MenuListener);
}

bool ModifyPauseCounter(unsigned int &arCounter, int aModifier, bool &arIsPaused) {
    const bool wasPaused = arCounter != 0;
    arCounter += aModifier;
    const bool isPaused = arCounter != 0;
    arIsPaused = isPaused;
    return wasPaused != isPaused;
}

BSEventNotifyControl MenuModeCounterListener::ProcessEvent(const MenuModeCounterChangedEvent &aEvt, BSTEventSource<MenuModeCounterChangedEvent> *) {
    AutoMemContext tempMemContext(MC_AUDIO_SOUND, true, BS_FILE, 616);
    if (aEvt.QMenuName() == InterfaceStrings::QLoadingMenu()) {
        const unsigned short fadeMS = aEvt.QIncrementing() ? MenuFadeOutMS : MenuFadeInMS;
        PauseUnpauseCategory(aEvt.QIncrementing(), BGSAudio::QPauseDuringLoadingMenuCategory(), false, fadeMS);
    } else {
        const int counterMod = aEvt.QIncrementing() ? 1 : -1;
        bool isPaused;
        if (PausesRadio.GetIsElement(aEvt.QMenuName()) && ModifyPauseCounter(RadioPauseCounter, counterMod, isPaused)) {
            const bool radioIsPaused = isPaused;
            PausableUICats.ForEach([radioIsPaused](BGSSoundCategory *apCat) -> BSContainer::ForEachResult {
                PauseUnpauseCategory(radioIsPaused, apCat, true, 0);
                return BSContainer::Continue;
            });
        }

        if (!AudioIgnoresMenu.GetIsElement(aEvt.QMenuName())) {
            if (!PlayerIgnoresMenu.GetIsElement(aEvt.QMenuName()) && ModifyPauseCounter(PlayerPauseCounter, counterMod, isPaused))
                PauseUnpauseCategory(isPaused, BGSAudio::QPlayerVoiceSoundCategory(), true, 0);

            if (ModifyPauseCounter(SFXPauseCounter, counterMod, isPaused)) {
                const unsigned short fadeMS = aEvt.QIncrementing() ? MenuFadeOutMS : MenuFadeInMS;
                PauseUnpauseSFXCategories(isPaused, fadeMS);
                BSAudioManager::QInstance().SetAudioThreadSleepTime(isPaused ? uAudioThreadSleepTimeMenuMode.UInt() : uAudioThreadSleepTimeGameMode.UInt());

                // Nobody hears the sounds of the region while a menu is open.
                if (isPaused)
                    TESAudio::RegionSoundUpdateDisabler::LockRegionUpdates();
                else
                    TESAudio::RegionSoundUpdateDisabler::ReleaseRegionUpdates();
            }
        }
    }
    return Continue;
}

}}  // namespace MenuModeHandler

namespace { namespace PlayerOPMMgr {

BSTArray<BSISoundOutputModel *, BSTArrayHeapAllocator> OPMArray;

}}  // namespace PlayerOPMMgr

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

AudioPrefSetting AudioVolumeSettings[8];
BSSpinLock AllAudioPauseLock;

}  // namespace

namespace TESAudio {

SettingT<INIPrefSettingCollection> fAudioMasterVolume("fAudioMasterVolume:AudioMenu", 1.0f);

void AudioThreadPostProc() {
    BSResource::EntryDB<LipSynchAnimDB::DBTraits>::QInstance().LoadIfSameOrBetter(1, true);
}

SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting() {
    return fAudioMasterVolume;
}

bool QRadioCategoryPaused() {
    return MenuModeHandler::RadioPauseCounter > 0;
}

void PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS) {
    unsigned short fadeMS = BSAudioUtil::ClampFadeTimeMS(aFadeMS);
    BSAutoLock<BSSpinLock> lock(AllAudioPauseLock);
    int oldCount = AllAudioPauseCount;
    AllAudioPauseCount += abPause ? 1 : -1;
    if (ESMLoaded) {
        if (oldCount == 1) {
            if (!AllAudioPauseCount) {
                BGSSoundCategory *owner = BGSAudio::QMasterSoundCategory();
                if (owner) {
                    BSISoundCategory *cat = owner;
                    if (cat) {
                        BSSoundCategoryHandle catHandle(cat);
                        catHandle.Unpause(false, fadeMS);
                    }
                }
            }
        } else if (!oldCount && AllAudioPauseCount == 1) {
            BGSSoundCategory *pSoundCategory = BGSAudio::QMasterSoundCategory();
            if (pSoundCategory) {
                BSISoundCategory *pISoundCategory = pSoundCategory;
                if (pISoundCategory) {
                    BSSoundCategoryHandle h(pISoundCategory);
                    h.Pause(false, fadeMS);
                }
            }
        }
    }
}

void ApplyAllCategoryPrefSettings() {
    if (TESDataHandler::QInitialized()) {
        TESDataHandler::QInstance().ForEachFormOfType(SNCT_ID, [](TESForm *apForm) -> BSContainer::ForEachResult {
            BGSSoundCategory *pcategory = static_cast<BGSSoundCategory *>(apForm);
            if (pcategory && !pcategory->GetDeleted() && pcategory->QMenuCategory()) {
                AudioPrefSetting *psliderSetting = nullptr;
                if (!GetSliderSettingFor(pcategory->GetFormID(), psliderSetting))
                    pcategory->SetCategoryVolume(pcategory->QDefaultMenuValue());
                else if (psliderSetting)
                    pcategory->LoadVolumeFromSettings(psliderSetting->QValueSetting());
            }
            return BSContainer::Continue;
        });
    }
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

void UpdateTimeSensitiveAudio() {
    if (!ESMLoaded)
        return;
    float ftargetMult = BSTimer::QGlobalTimeMultiplier();
    float fplayerMult = VATS::QInstance().GetUpdateMult(0) * ftargetMult;
    float playerTimeScale = BSTimer::QGlobalTimeMultiplier();
    float playerMult = VATS::QInstance().GetPlayerUpdateMult() * playerTimeScale;
    BGSSoundCategory *pmasterCat = BGSAudio::QMasterSoundCategory();
    if (fabsf(fplayerMult - flastTargetMultS) > 0.001f) {
        BSSoundCategoryHandle hmasterCat(pmasterCat);
        hmasterCat.SetFrequency(fplayerMult);
        flastTargetMultS = fplayerMult;
    }
    if (fabsf(playerMult - flastPlayerMultS) > 0.001f) {
        PlayerOPMMgr::SetSoundFrequencyMult(playerMult);
        flastPlayerMultS = playerMult;
    }
}

}  // namespace TESAudio

namespace {

ChildMarkerSet::ChildMarkerSet() {}

BSSpinLock AcousticChildLock;

void UpdateAcousticChildMarkers(BSPointerHandle<TESObjectREFR> aSpaceRef, bool aActivate) {
    BSTSmartPointer<ChildMarkerSet> spset;
    BSAutoLock<BSSpinLock> lock(AcousticChildLock);
    if (AcousticChildMarkerMap.GetAt(aSpaceRef, spset)) {
        spset->Data.ForEach([&](BSPointerHandle<TESObjectREFR> aMarkerHndl) -> BSContainer::ForEachResult {
            TESObjectREFRPtr spmarker(aMarkerHndl);
            if (spmarker)
                RefrAudioUtils::ControlParentedMarkers(*spmarker, aActivate, false);
            return BSContainer::Continue;
        });
    }
}

void RevertAcousticChildMarkers() {
    BSAutoLock<BSSpinLock> lock(AcousticChildLock);
    AcousticChildMarkerMap.ClearEach([](BSPointerHandle<TESObjectREFR>, const BSTSmartPointer<ChildMarkerSet> &arspSet) -> BSContainer::ForEachResult {
        arspSet->Data.ForEach([](BSPointerHandle<TESObjectREFR> aMarkerRef) -> BSContainer::ForEachResult {
            TESObjectREFRPtr spmarker(aMarkerRef);
            if (spmarker)
                RefrAudioUtils::ControlParentedMarkers(*spmarker, false, true);
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    });
}

}  // namespace

namespace TESAudio {

bool HandleParentedSoundMarkers(TESObjectREFR &arMarkerRef, bool aAttach) {
    bool cancelAttach = false;
    BSPointerHandle<TESObjectREFR> spaceHndl = arMarkerRef.GetAcousticParent();
    if (spaceHndl != BSUntypedPointerHandle<>::hNull) {
        if (aAttach) {
            RegisterAcousticChildMarker(spaceHndl, arMarkerRef.GetHandle());
            BSAutoLock<BSSpinLock> lock(SpaceLock);
            cancelAttach = spaceHndl != hCurrentSpaceRef;
        } else {
            UnregisterAcousticChildMarker(spaceHndl, arMarkerRef.GetHandle());
        }
    }
    return cancelAttach;
}

void SetAcousticSpace(BGSAcousticSpace &arSpace) {
    BSAutoLock<BSSpinLock> lock(SpaceLock);
    if (pCurrentSpace == &arSpace)
        return;
    if (UI::QInstance().QMenuMode()) {
        AmbientLoop.Stop();
        AmbientLoop.Release(true);
    } else {
        AmbientLoop.FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(fASFadeOutTime.uValue.f));
    }
    BGSReverbParameters *ptr = arSpace.GetReverbType();
    if (ptr && !pReverbOverride)
        BSAudioManager::QInstance().ApplyReverbType(0, ptr, BSAudioUtil::ClampFadeTimeSeconds(fReverbTransitionTime.uValue.f));
    if (arSpace.GetLoopingSound()) {
        BSAudioManager::QInstance().GetSoundHandle(AmbientLoop, *arSpace.GetLoopingSound(), 0.0f, 130, 0);
        AmbientLoop.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fASFadeInTime.uValue.f));
    }
    BGSSoundCategory *pweatherCat = BGSAudio::QWeatherSoundCategory();
    if (pweatherCat) {
        BSSoundCategoryHandle weatherCatHndl(pweatherCat);
        unsigned short weatherAtten = arSpace.QWeatherAttenuation();
        weatherCatHndl.FadeTo(false, weatherAtten, !weatherAtten ? WeatherFadeInMS : WeatherFadeOutMS);
    }
    pCurrentSpace = &arSpace;
}

void EnterAcousticSpaceBound(TESObjectREFR &arSpaceRef) {
    BSAutoLock<BSSpinLock> lock(SpaceLock);
    BSPointerHandle<TESObjectREFR> hnewSpaceRef = arSpaceRef.GetHandle();
    if (hCurrentSpaceRef != hnewSpaceRef && arSpaceRef.GetObjectReference()) {
        SetAcousticSpace(*static_cast<BGSAcousticSpace *>(arSpaceRef.GetObjectReference()));
        hCurrentSpaceRef = hnewSpaceRef;
        unsigned int copy = hnewSpaceRef;
        UpdateAcousticChildMarkers(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&copy), true);
    }
}

BGSSoundDescriptorForm *GetNoActivationSound() {
    if (!pNoActivationSound) {
        pNoActivationSound = static_cast<BGSSoundDescriptorForm *>(BGSDefaultObjectManager::GetDefaultObject(DO_NO_ACTIVATION_SOUND));
        if (pNoActivationSound)
            BSAudioManager::QInstance().PrecacheDescriptor(*pNoActivationSound, 0.0f, 16, 0);
    }
    return pNoActivationSound;
}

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

bool SnapshotCompareFunctor::operator()(const SnapshotEntry &arElement1, const SnapshotEntry &arElement2) {
    return arElement1.pSnapForm->QPriority() > arElement2.pSnapForm->QPriority();
}

SettingT<INISettingCollection> fSnapshotTransitionSecsDefault("fSnapshotTransitionSecsDefault:Audio", 0.5f);
SettingT<INISettingCollection> fSnapshotTransitionSecsQuick("fSnapshotTransitionSecsQuick:Audio", 0.125f);

}}  // namespace TESAudio

namespace TESAudio {

void SnapshotSaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    BSAutoLock<BSSpinLock> lock(SnapshotLock);
    const unsigned int uicount = SnapQueue.QSize();
    apSaveGameBuffer->SaveData(&uicount, sizeof(uicount), 0);
    SnapQueue.ForEach([&](const SnapshotEntry &arEntry) -> BSContainer::ForEachResult {
        apSaveGameBuffer->SaveFormID(arEntry.pSnapForm, 0);
        apSaveGameBuffer->SaveData(&arEntry.fTransitionSecs, sizeof(arEntry.fTransitionSecs), 0);
        return BSContainer::Continue;
    });
}

void UpdateActiveSnapshot() {
    if (SnapshotLock.TryLock()) {
        const unsigned __int64 uitick = BSGetTickCount();

        SnapshotEntry highestPrioritySnap;
        const bool bqueueEmpty = !SnapQueue.Peek(highestPrioritySnap);
        const BGSSoundCategorySnapshot *pdesiredSnap = bqueueEmpty ? nullptr : highestPrioritySnap.pSnapForm;
        const float ftransitionSecs = bqueueEmpty ? fSnapshotTransitionSecsDefault : highestPrioritySnap.fTransitionSecs;
        if (pCurrentSnapshot != pdesiredSnap)
            TransitionActiveSnapshot(pdesiredSnap, ftransitionSecs);

        if (uiSnapTransitionEnd && uitick > uiSnapTransitionLastUpdate) {
            if (uitick >= uiSnapTransitionEnd) {
                SnapTransitionM.ForEach([](BGSSoundCategory *apCat, const SnapTransitionData &arTransData) -> BSContainer::ForEachResult {
                    apCat->SetSnapshotMultiplier(arTransData.fDesiredMult);
                    return BSContainer::Continue;
                });
                uiSnapTransitionEnd = 0;
            } else {
                const float fticks = static_cast<float>(uitick - uiSnapTransitionLastUpdate);
                SnapTransitionM.ForEach([&](BGSSoundCategory *apCat, const SnapTransitionData &arTransData) -> BSContainer::ForEachResult {
                    const float fdelta = fticks * arTransData.fTransitionQuantum;
                    const float fnewMult = fdelta + apCat->QSnapshotMultiplier();
                    apCat->SetSnapshotMultiplier(fnewMult);
                    return BSContainer::Continue;
                });
                uiSnapTransitionLastUpdate = uitick;
            }
            BSAudioManager::QInstance().VolumeChanged();
        }
        SnapshotLock.Unlock();
    }
}

}  // namespace TESAudio

namespace TESAudio { namespace VoiceCategoryMgmt {

bool RefIsInDialogueWithPlayer(TESObjectREFR &arRef) {
    Actor *pactor = arRef.IsActor();
    return pactor && pactor->IsInDialoguewithPlayer();
}

bool IsDialogueOPM(const BGSSoundOutput *apOutputModel) {
    return apOutputModel && ((apOutputModel->QHasSpeakerBias() && !apOutputModel->QAttenuatesWithDistance()) || apOutputModel->QVoiceCausesDucking());
}

}}  // namespace TESAudio::VoiceCategoryMgmt

bool TESAudio::VoiceCategoryMgmt::SpeechEntry::CheckExpired() {
    unsigned __int64 uiValue = GetTickCount64() - GraceEndTime;
    if (!VoiceSound.IsValid()) {
        if (static_cast<__int64>(uiValue) >= 0)
            return true;
    }
    return false;
}

namespace TESAudio { namespace VoiceCategoryMgmt {

DuckingModeManager::DuckingModeManager(CategoryDuckingType aType) : CooldownStartTick(0xFFFFFFFFFFFFFFFF), CooldownMS(1000),
                                       DuckingType(aType), CurrentlyDucking(false) {}

void DuckingModeManager::SetCooldownMS(unsigned int aMillisecs) {
    CooldownMS = aMillisecs;
}

}}  // namespace TESAudio::VoiceCategoryMgmt

void TESAudio::VoiceCategoryMgmt::DuckingModeManager::Update(unsigned int aVoiceCount) {
    bool shouldDuck = aVoiceCount != 0;
    if (shouldDuck) {
        if (CooldownStartTick)
            CooldownStartTick = 0;
    } else if (!CooldownStartTick) {
        CooldownStartTick = GetTickCount64();
        shouldDuck = true;
    } else if (CurrentlyDucking) {
        unsigned __int64 elapsed = GetTickCount64() - CooldownStartTick;
        if (elapsed < CooldownMS)
            shouldDuck = true;
    }
    if (CurrentlyDucking == shouldDuck)
        return;
    if (shouldDuck) {
        if (DuckingType == DIALOGUE_MENU) {
            TESAudio::DuckingMgmt::DuckingLock.LockForWrite();
            TESAudio::DuckingMgmt::DialogueMenuDuckingQueued = true;
            TESAudio::DuckingMgmt::DuckingLock.UnlockWrite();
        } else {
            TESAudio::DuckingMgmt::AddRemoveCategoryDucking(DuckingType, true);
        }
    } else {
        CategoryDuckingType mode = DuckingType;
        if (mode == DIALOGUE_MENU) {
            TESAudio::DuckingMgmt::DuckingLock.LockForWrite();
            TESAudio::DuckingMgmt::DialogueMenuDuckingQueued = false;
            TESAudio::DuckingMgmt::DuckingLock.UnlockWrite();
        }
        TESAudio::DuckingMgmt::AddRemoveCategoryDucking(mode, false);
    }
    CurrentlyDucking = shouldDuck;
}

namespace TESAudio { namespace VoiceCategoryMgmt {

SettingT<INISettingCollection> fInterestingHighlightRadius("fInterestingHighlightRadius:Audio", 875.0f);
SettingT<INISettingCollection> fNearbyHighlightRadius("fNearbyHighlightRadius:Audio", 250.0f);
SettingT<INISettingCollection> fVoiceCategoryChangeFadeSecs("fVoiceCategoryChangeFadeSecs:Audio", 1.0f);
SettingT<INISettingCollection> fDialogueDuckingCooldownSecs("fDialogueDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fInterestingDuckingCooldownSecs("fInterestingDuckingCooldownSecs:Audio", 0.3f);
SettingT<INISettingCollection> fNearbyDuckingCooldownSecs("fNearbyDuckingCooldownSecs:Audio", 0.25f);
BSSpinLock SpeechLock;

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

const char *InstancedIni::BuildSettingName(char *apDest, const char *apPrefix, const char *apSuffix, const char *apSection) {
    if (apPrefix && apSuffix && apSection && strlen(apPrefix) + strlen(apSuffix) + strlen(apSection) < 64)
        BSsprintf(apDest, 64, "%s%s%s", apPrefix, apSuffix, apSection);
    return apDest;
}

}}  // namespace TESAudio::DuckingMgmt

TESAudio::DuckingMgmt::InstancedIni::InstancedIni(const char *apPrefix, const char *apSuffix, const char *apSection,
    float aDefault) : TheINI(BuildSettingName(SettingNameBuf, apPrefix, apSuffix, apSection), aDefault) {
    CachedVal = 0;
}

namespace TESAudio { namespace DuckingMgmt {

unsigned short InstancedIni::QCachedVal() const {
    return CachedVal;
}

void InstancedIni::InitSettingHandler() {
    RegisterII(&TheINI, this);
    SettingHandlerMap::InstallSettingHandler(&TheINI, HandleINIChange);
}

BSSpinLock TESAudio::DuckingMgmt::InstancedIni::IILookupLock;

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

BSReadWriteLock DuckingLock;
DuckingAttenSettings DialogueAttenSettings("fDialogue", -12.0f, -12.0f, -12.0f, -12.0f);
DuckingAttenSettings InterestingAttenSettings("fInteresting", -6.0f, 0.0f, -6.0f, 0.0f);
DuckingAttenSettings HighlightAttenSettings("fHighlight", -3.0f, 0.0f, -6.0f, 0.0f);
DuckingAttenSettings HolotapeAttenSettings("fHolotape", -12.0f, 0.0f, -12.0f, -12.0f);

void FadeCategory(BSISoundCategory *apCategory, unsigned short ausTarget, unsigned short ausTime, bool aExclusive) {
    if (apCategory) {
        BSSoundCategoryHandle hSoundCategoryHandle(apCategory);
        hSoundCategoryHandle.FadeTo(aExclusive, ausTarget, ausTime);
    }
}

void AddRemoveCategoryDucking(CategoryDuckingType aParamType, bool aAdd) {
    BSAutoWriteLock lock(DuckingLock);
    if (aAdd)
        ActiveDuckingTypes.AddElement(aParamType);
    else
        ActiveDuckingTypes.RemoveElement(aParamType);

    unsigned short attenBGFX = 0;
    unsigned short attenHolo = 0;
    unsigned short attenNHLVoices = 0;
    unsigned short attenHLVoices = 0;
    ActiveDuckingTypes.ForEach([&](CategoryDuckingType aSetType) -> BSContainer::ForEachResult {
        switch (aSetType) {
        case DIALOGUE_MENU:
        case SEMIDIALOGUE:
        case DIALOGUE_CAM:
            attenBGFX = BSMAX(DialogueAttenSettings.QBGFXAtten(), attenBGFX);
            attenHolo = BSMAX(DialogueAttenSettings.QHoloAtten(), attenHolo);
            attenNHLVoices = BSMAX(DialogueAttenSettings.QNHLVAtten(), attenNHLVoices);
            attenHLVoices = BSMAX(DialogueAttenSettings.QHLVAtten(), attenHLVoices);
            break;
        case INTERESTING_NONDIALOGUE:
            attenBGFX = BSMAX(InterestingAttenSettings.QBGFXAtten(), attenBGFX);
            attenHolo = BSMAX(InterestingAttenSettings.QHoloAtten(), attenHolo);
            attenNHLVoices = BSMAX(InterestingAttenSettings.QNHLVAtten(), attenNHLVoices);
            attenHLVoices = BSMAX(InterestingAttenSettings.QHLVAtten(), attenHLVoices);
            break;
        case HOLOTAPE_PROGRAM:
        case HOLOTAPE_SCENE:
            attenBGFX = BSMAX(HolotapeAttenSettings.QBGFXAtten(), attenBGFX);
            attenHolo = BSMAX(HolotapeAttenSettings.QHoloAtten(), attenHolo);
            attenNHLVoices = BSMAX(HolotapeAttenSettings.QNHLVAtten(), attenNHLVoices);
            attenHLVoices = BSMAX(HolotapeAttenSettings.QHLVAtten(), attenHLVoices);
            break;
        case HIGHLIGHT_NEARBY:
            attenBGFX = BSMAX(HighlightAttenSettings.QBGFXAtten(), attenBGFX);
            attenHolo = BSMAX(HighlightAttenSettings.QHoloAtten(), attenHolo);
            attenNHLVoices = BSMAX(HighlightAttenSettings.QNHLVAtten(), attenNHLVoices);
            attenHLVoices = BSMAX(HighlightAttenSettings.QHLVAtten(), attenHLVoices);
            break;
        }
        return BSContainer::Continue;
    });

    BGFXAttenMgr.Update(attenBGFX, [](unsigned short aAtten, unsigned short aFadeMS) {
        FadeCategory(BGSAudio::QFadeFXDuringDialogueSoundCategory(), aAtten, aFadeMS, false);
        FadeCategory(BGSAudio::QPipboyRadioSoundCategory(), aAtten, aFadeMS, false);
        FadeCategory(BGSAudio::QMusicCategory(), aAtten, aFadeMS, false);
    });
    HolotapeAttenMgr.Update(attenHolo, [](unsigned short aAtten, unsigned short aFadeMS) {
        FadeCategory(BGSAudio::QHolotapeSoundCategory(), aAtten, aFadeMS, false);
    });
    NHLVAttenMgr.Update(attenNHLVoices, [](unsigned short aAtten, unsigned short aFadeMS) {
        FadeCategory(&NonHighlightSpeech, aAtten, aFadeMS, false);
        FadeCategory(NonDialogSubCategory::pNonDialogVoiceCategory, aAtten, aFadeMS, true);
    });
    HLVAttenMgr.Update(attenHLVoices, [](unsigned short aAtten, unsigned short aFadeMS) {
        FadeCategory(&HighlightSpeech, aAtten, aFadeMS, false);
    });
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
