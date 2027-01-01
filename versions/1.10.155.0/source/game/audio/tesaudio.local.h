#pragma once
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/audio/tesaudio.h"

class BGSScene;
class BGSSoundCategorySnapshot;
class BGSSoundOutput;
class BSSoundHandle;
class BSSpinLock;
class BSTArrayHeapAllocator;
class INIPrefSettingCollection;
class INISettingCollection;
class MenuModeCounterChangedEvent;
class Setting;
class TESObjectREFR;
class TESSound;
class TESTopic;
struct BGSActorCellEvent;
struct BGSHotloadCompletedEvent;
struct TESRegionSound;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSSoundCategoryUtils { struct MenuCategoryVolumeChangedEvent; }
namespace MainStatus { struct StageEvent; }
namespace TESAudio { namespace DuckingMgmt { class InstancedIni; }}
namespace TESAudio { namespace VoiceCategoryMgmt { class DuckingModeManager; }}

namespace {

struct KillEmAll {
private:
    KillEmAll(const KillEmAll &);
    KillEmAll();
public:
    KillEmAll(bool);
    void operator()(unsigned int, BSSoundHandle *);
private:
    KillEmAll & operator=(const KillEmAll &);
public:
    bool bFadeEmOut;
};

struct RegionSoundIDMatch {
    bool operator()(const TESRegionSound *, const unsigned int) const;
};

struct NotInRegionFinder {
private:
    NotInRegionFinder(const NotInRegionFinder &);
    NotInRegionFinder();
public:
    NotInRegionFinder(const BSTArray<TESRegionSound *> *);
    BSContainer::ForEachResult operator()(unsigned int, BSSoundHandle *);
private:
    NotInRegionFinder & operator=(const NotInRegionFinder &);
public:
    BSScrapArray<unsigned int> SoundIDArray;
    const BSTArray<TESRegionSound *> *pRegionSoundsA;
};

struct NonDialogSubCategory : public BSISoundCategory {
    NonDialogSubCategory(const char *);
    virtual bool Matches(const BSISoundCategory *, bool) const;
    virtual float GetCategoryVolume() const;
    virtual float GetCategoryFrequency() const;
    virtual float GetMinFrequencyMult() const;
    virtual bool GetBlockSpeedChange() const;
    virtual bool GetSkipOPMOverrides() const;
    virtual void SetCategoryVolume(float);
    virtual void SetCategoryFrequency(float);
    virtual void SetCategoryPaused(bool, bool);
    virtual bool CategoryPaused() const;
    virtual void SetCategoryMute(bool, bool);
    virtual bool CategoryMute() const;
    virtual void SetCategoryAttenuation(BSISoundCategoryUtils::FadeType, unsigned short);
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType) const;
    virtual const char *GetDebugID() const;
    static BSISoundCategory *pNonDialogVoiceCategory;
    const char *pDebugID;
    unsigned short usAttenuation[6];
    bool bExclusivePaused;
    bool bBranchPaused;
    bool bExclusiveMuted;
    bool bBranchMuted;
};

class CellAcousticSpaceListener : public BSTEventSink<BGSActorCellEvent> {
public:
    enum LAST_CELL_TYPE {
        UNINITIALIZED,
        WAS_INTERIOR,
        WAS_EXTERIOR,
    };
    CellAcousticSpaceListener();
private:
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    CellAcousticSpaceListener::LAST_CELL_TYPE eLastCell;
};

namespace MenuModeHandler {

class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent &, BSTEventSource<MenuModeCounterChangedEvent> *);
};

}  // namespace MenuModeHandler

namespace PlayerOPMMgr {

struct HotloadRefresher : public BSTEventSink<BGSHotloadCompletedEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BGSHotloadCompletedEvent &, BSTEventSource<BGSHotloadCompletedEvent> *);
};

}  // namespace PlayerOPMMgr

class AudioPrefSetting {
    static const char *BuildSettingName(char *, unsigned int, const char *, unsigned int, const char *);
public:
    AudioPrefSetting();
    SettingT<INIPrefSettingCollection> &QIDSetting();
    SettingT<INIPrefSettingCollection> &QValueSetting();
private:
    static unsigned int uiCount;
    static const char *pIDPrefixC;
    static const char *pValPrefixC;
    static const char *pCategoryNameC;
    static const unsigned int uiIDKeyStringSize;
    static const unsigned int uiValKeyStringSize;
    SettingT<INIPrefSettingCollection> uIDSetting;
    SettingT<INIPrefSettingCollection> fValueSetting;
    char pIDKey[15];
    char pValKey[16];
};

class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent &,
                                              BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *);
};

class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

class ChildMarkerSet : public BSIntrusiveRefCounted {
    ChildMarkerSet(const ChildMarkerSet &);
public:
    ChildMarkerSet();
private:
    ChildMarkerSet & operator=(const ChildMarkerSet &);
public:
    BSTSet<BSPointerHandle<TESObjectREFR> > Data;
};

}  // namespace

namespace TESAudio {

namespace {

struct SnapshotEntry {
    const BGSSoundCategorySnapshot *pSnapForm;
    float fTransitionSecs;
};

struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry &, const SnapshotEntry &);
};

struct SnapTransitionData {
    float fTransitionQuantum;
    float fDesiredMult;
};

}  // namespace

namespace VoiceCategoryMgmt {

class SpeechEntry : public BSIntrusiveRefCounted {
public:
    SpeechEntry(TESObjectREFR &arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene *apVoiceScene, TESTopic *apTopic,
                const BGSSoundOutput *apOutputModel);
    bool CheckExpired();
private:
    static const unsigned __int64 SoundInitGracePeriodMS;
public:
    BSPointerHandle<TESObjectREFR> SpeakerRef;
    BSSoundHandle VoiceSound;
    unsigned __int64 GraceEndTime;
    bool TreatAsDialogue;
    bool SceneInteresting;
    bool DoNotHighlight;
    bool AvoidsDucking;
    bool AtListener;
};

class DuckingModeManager {
public:
    DuckingModeManager(TESAudio::CategoryDuckingType aType);
private:
    DuckingModeManager(const TESAudio::VoiceCategoryMgmt::DuckingModeManager &aType);
    TESAudio::VoiceCategoryMgmt::DuckingModeManager & operator=(const TESAudio::VoiceCategoryMgmt::DuckingModeManager &);
public:
    void SetCooldownMS(unsigned int aMillisecs);
    void Update(unsigned int aVoiceCount);
private:
    static const unsigned int DefaultCooldownMSC;
    unsigned __int64 CooldownStartTick;
    unsigned int CooldownMS;
    TESAudio::CategoryDuckingType DuckingType;
    bool CurrentlyDucking;
};

}  // namespace VoiceCategoryMgmt

namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void UpdateCachedVal(const Setting &) = 0;
protected:
    static const char *BuildSettingName(char *apDest, const char *apPrefix, const char *apSuffix, const char *apSection);
    static void RegisterII(const Setting *apINI, TESAudio::DuckingMgmt::InstancedIni *apInstance);
    static void HandleINIChange(const Setting &arSetting);
public:
    InstancedIni(const char *apPrefix, const char *apSuffix, const char *apSection, float aDefault);
    unsigned short QCachedVal() const;
    void InitSettingHandler();
protected:
    static const unsigned int SettingNameSizeC;
    static BSSpinLock IILookupLock;
    static BSTHashMap<const Setting *, TESAudio::DuckingMgmt::InstancedIni *> IILookupMap;
    SettingT<INISettingCollection> TheINI;
    unsigned short CachedVal;
    char SettingNameBuf[64];
};

class AttenInstancedIni : public TESAudio::DuckingMgmt::InstancedIni {
public:
    AttenInstancedIni(const char *apPrefix, const char *apSuffix, const char *apSection, float aDefault);
    virtual void UpdateCachedVal(const Setting &arSetting);
};

class FadeTimeInstancedIni : public TESAudio::DuckingMgmt::InstancedIni {
public:
    FadeTimeInstancedIni(const char *, const char *, const char *, float);
    virtual void UpdateCachedVal(const Setting &);
};

extern unsigned short usDialogDuckingFadeDownMS;
extern unsigned short usDialogDuckingFadeUpMS;

class DuckingAttenManager {
public:
    DuckingAttenManager();

    template <class FadeFunc>
    void Update(unsigned short aNewAtten, const FadeFunc &aFadeFunc) {
        if (aNewAtten != CurrentAtten) {
            aFadeFunc(aNewAtten, aNewAtten > CurrentAtten ? usDialogDuckingFadeDownMS : usDialogDuckingFadeUpMS);
            CurrentAtten = aNewAtten;
        }
    }

private:
    unsigned short CurrentAtten;
};

class DuckingAttenSettings {
public:
    DuckingAttenSettings(const char *apPrefix, float aBGFXDefault, float aHoloDefault, float aNHLVDefault, float aHLVDefault);
    unsigned short QBGFXAtten() const;
    unsigned short QHoloAtten() const;
    unsigned short QNHLVAtten() const;
    unsigned short QHLVAtten() const;
    void InstallSettingHandlers();
private:
    TESAudio::DuckingMgmt::AttenInstancedIni BGFXAttenII;
    TESAudio::DuckingMgmt::AttenInstancedIni HoloAttenII;
    TESAudio::DuckingMgmt::AttenInstancedIni NHLVAttenII;
    TESAudio::DuckingMgmt::AttenInstancedIni HLVAttenII;
};

}  // namespace DuckingMgmt

namespace {

class RepeaterData : public BSIntrusiveRefCounted {
    RepeaterData(const TESAudio::RepeaterData &);
public:
    RepeaterData(const TESSound &, float);
    ~RepeaterData();
private:
    TESAudio::RepeaterData & operator=(const TESAudio::RepeaterData &);
public:
    BSSoundHandle CurrSound;
    const TESSound &rSoundBase;
    float Countdown;
};

}  // namespace

}  // namespace TESAudio
