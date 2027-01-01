#pragma once
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bscore/bstset.h"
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
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSSoundCategoryUtils { struct MenuCategoryVolumeChangedEvent; }
namespace MainStatus { struct StageEvent; }
namespace TESAudio { namespace DuckingMgmt { class InstancedIni; }}
namespace TESAudio { namespace VoiceCategoryMgmt { class DuckingModeManager; }}

namespace `anonymous-namespace' {

struct KillEmAll {
private:
    KillEmAll(const `anonymous-namespace'::KillEmAll &);
    KillEmAll();
public:
    KillEmAll(bool);
    void operator()(unsigned int, BSSoundHandle *);
private:
    `anonymous-namespace'::KillEmAll & operator=(const `anonymous-namespace'::KillEmAll &);
public:
    bool bFadeEmOut;  // 0x0
};

struct RegionSoundIDMatch {
    bool operator()(const TESRegionSound *, const unsigned int) const;
};

struct NotInRegionFinder {
private:
    NotInRegionFinder(const `anonymous-namespace'::NotInRegionFinder &);
    NotInRegionFinder();
public:
    NotInRegionFinder(const BSTArray<TESRegionSound *, BSTArrayHeapAllocator> *);
    BSContainer::ForEachResult operator()(unsigned int, BSSoundHandle *);
private:
    `anonymous-namespace'::NotInRegionFinder & operator=(const `anonymous-namespace'::NotInRegionFinder &);
public:
    BSScrapArray<unsigned int> SoundIDArray;  // 0x0
    const BSTArray<TESRegionSound *, BSTArrayHeapAllocator> * pRegionSoundsA;  // 0x20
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
    virtual const char * GetDebugID() const;
    static BSISoundCategory * pNonDialogVoiceCategory;
    const char * pDebugID;  // 0x8
    unsigned short usAttenuation[6];  // 0x10
    bool bExclusivePaused;  // 0x1c
    bool bBranchPaused;  // 0x1d
    bool bExclusiveMuted;  // 0x1e
    bool bBranchMuted;  // 0x1f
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
    `anonymous-namespace'::CellAcousticSpaceListener::LAST_CELL_TYPE eLastCell;  // 0x8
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
    static const char * BuildSettingName(char *, unsigned int, const char *, unsigned int, const char *);
public:
    AudioPrefSetting();
    SettingT<INIPrefSettingCollection> & QIDSetting();
    SettingT<INIPrefSettingCollection> & QValueSetting();
private:
    static unsigned int uiCount;
    static const char * pIDPrefixC;
    static const char * pValPrefixC;
    static const char * pCategoryNameC;
    static const unsigned int uiIDKeyStringSize;
    static const unsigned int uiValKeyStringSize;
    SettingT<INIPrefSettingCollection> uIDSetting;  // 0x0
    SettingT<INIPrefSettingCollection> fValueSetting;  // 0x18
    char pIDKey[15];  // 0x30
    char pValKey[16];  // 0x3f
};

class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent &, BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> *);
};

class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

class ChildMarkerSet : public BSIntrusiveRefCounted {
    ChildMarkerSet(const `anonymous-namespace'::ChildMarkerSet &);
public:
    ChildMarkerSet();
private:
    `anonymous-namespace'::ChildMarkerSet & operator=(const `anonymous-namespace'::ChildMarkerSet &);
public:
    BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> Data;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace TESAudio {

namespace `anonymous-namespace' {

struct SnapshotEntry {
    const BGSSoundCategorySnapshot * pSnapForm;  // 0x0
    float fTransitionSecs;  // 0x8
};

struct SnapshotCompareFunctor {
    bool operator()(const TESAudio::`anonymous-namespace'::SnapshotEntry &, const TESAudio::`anonymous-namespace'::SnapshotEntry &);
};

struct SnapTransitionData {
    float fTransitionQuantum;  // 0x0
    float fDesiredMult;  // 0x4
};

}  // namespace `anonymous-namespace'

namespace VoiceCategoryMgmt {

class SpeechEntry : public BSIntrusiveRefCounted {
public:
    SpeechEntry(TESObjectREFR & arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene * apVoiceScene, TESTopic * apTopic, const BGSSoundOutput * apOutputModel);
    bool CheckExpired();
private:
    static const unsigned __int64 SoundInitGracePeriodMS;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerRef;  // 0x4
    BSSoundHandle VoiceSound;  // 0x8
    unsigned __int64 GraceEndTime;  // 0x10
    bool TreatAsDialogue;  // 0x18
    bool SceneInteresting;  // 0x19
    bool DoNotHighlight;  // 0x1a
    bool AvoidsDucking;  // 0x1b
    bool AtListener;  // 0x1c
};

class DuckingModeManager {
public:
    DuckingModeManager(TESAudio::CategoryDuckingType aType);
private:
    DuckingModeManager(const TESAudio::VoiceCategoryMgmt::DuckingModeManager & aType);
    TESAudio::VoiceCategoryMgmt::DuckingModeManager & operator=(const TESAudio::VoiceCategoryMgmt::DuckingModeManager &);
public:
    void SetCooldownMS(unsigned int aMillisecs);
    void Update(unsigned int aVoiceCount);
private:
    static const unsigned int DefaultCooldownMSC;
    unsigned __int64 CooldownStartTick;  // 0x0
    unsigned int CooldownMS;  // 0x8
    TESAudio::CategoryDuckingType DuckingType;  // 0xc
    bool CurrentlyDucking;  // 0x10
};

}  // namespace VoiceCategoryMgmt

namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void UpdateCachedVal(const Setting &) = 0;
protected:
    static const char * BuildSettingName(char * apDest, const char * apPrefix, const char * apSuffix, const char * apSection);
    static void RegisterII(const Setting * apINI, TESAudio::DuckingMgmt::InstancedIni * apInstance);
    static void HandleINIChange(const Setting & arSetting);
public:
    InstancedIni(const char * apPrefix, const char * apSuffix, const char * apSection, float aDefault);
    unsigned short QCachedVal() const;
    void InitSettingHandler();
protected:
    static const unsigned int SettingNameSizeC;
    static BSSpinLock IILookupLock;
    static BSTHashMap<const Setting *, TESAudio::DuckingMgmt::InstancedIni *, BSTDefaultScatterTable> IILookupMap;
    SettingT<INISettingCollection> TheINI;  // 0x8
    unsigned short CachedVal;  // 0x20
    char SettingNameBuf[64];  // 0x22
};

class AttenInstancedIni : public TESAudio::DuckingMgmt::InstancedIni {
public:
    AttenInstancedIni(const char * apPrefix, const char * apSuffix, const char * apSection, float aDefault);
    virtual void UpdateCachedVal(const Setting & arSetting);
};

class FadeTimeInstancedIni : public TESAudio::DuckingMgmt::InstancedIni {
public:
    FadeTimeInstancedIni(const char *, const char *, const char *, float);
    virtual void UpdateCachedVal(const Setting &);
};

class DuckingAttenManager {
public:
    DuckingAttenManager();
private:
    unsigned short CurrentAtten;  // 0x0
};

class DuckingAttenSettings {
public:
    DuckingAttenSettings(const char * apPrefix, float aBGFXDefault, float aHoloDefault, float aNHLVDefault, float aHLVDefault);
    unsigned short QBGFXAtten() const;
    unsigned short QHoloAtten() const;
    unsigned short QNHLVAtten() const;
    unsigned short QHLVAtten() const;
    void InstallSettingHandlers();
private:
    TESAudio::DuckingMgmt::AttenInstancedIni BGFXAttenII;  // 0x0
    TESAudio::DuckingMgmt::AttenInstancedIni HoloAttenII;  // 0x68
    TESAudio::DuckingMgmt::AttenInstancedIni NHLVAttenII;  // 0xd0
    TESAudio::DuckingMgmt::AttenInstancedIni HLVAttenII;  // 0x138
};

}  // namespace DuckingMgmt

namespace `anonymous-namespace' {

class RepeaterData : public BSIntrusiveRefCounted {
    RepeaterData(const TESAudio::`anonymous-namespace'::RepeaterData &);
public:
    RepeaterData(const TESSound &, float);
    ~RepeaterData();
private:
    TESAudio::`anonymous-namespace'::RepeaterData & operator=(const TESAudio::`anonymous-namespace'::RepeaterData &);
public:
    BSSoundHandle CurrSound;  // 0x4
    const TESSound & rSoundBase;  // 0x10
    float Countdown;  // 0x18
};

}  // namespace `anonymous-namespace'

}  // namespace TESAudio
