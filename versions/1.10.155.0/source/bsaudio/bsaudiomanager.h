#pragma once
#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsaudioenums.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlist.h"
#ifdef BETAVERSION
class BSAudioDebugData;
#endif

class BSAudio;
class BSAudioManager;
class BSAudioManagerThread;
class BSGameSound;
class BSIAudioEffectChain;
class BSIReverbType;
class BSISoundCategory;
class BSISoundOutputModel;
class BSMultisound;
class BSSoundHandle;
class BSSoundInfo;
class BSSoundMessage;
class BSSpinLock;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class SoundMessageList;
class SoundMessageStack;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class BSTListHeapAllocator;
template <class T> class NiPointer;
template <class T> struct BSAutoLockDefaultPolicy;
namespace BSAudioUtil { struct MasterVolumeChangedEvent; }
namespace BSResource { struct ID; }

namespace BSAudioUtil {

struct MasterVolumeChangedEvent {
    MasterVolumeChangedEvent(float aNewVolume) : NewVolume(aNewVolume) {}
    float NewVolume;  // 0x0
};

}  // namespace BSAudioUtil

class BSAudioManager {
public:
    class SyncedPlaybackManager {
        BSTSmallArray<unsigned int, 2> * GetSyncFamily(unsigned int auiSoundID);
        BSGameSound * GetSoundForID(unsigned int auiSoundID);
        bool PromoteNextBoss(BSTSmallArray<unsigned int, 2> & arFamily, BSGameSound & arOldBoss);
    public:
        SyncedPlaybackManager() {}
        ~SyncedPlaybackManager();
        void AddToFamily(unsigned int auiExisting, unsigned int auiNewMember);
        void Remove(BSGameSound & arSoundToRemove);
        bool HandlePlayStart(BSGameSound & arSound);
        bool HandlePauseUnpause(BSGameSound & arSound, bool abPausing, bool abFromCategory);
        bool HandleStop(BSGameSound & arSound);
        bool HandleSeek(BSGameSound & arSound, unsigned int auiSeekMS);
    private:
        BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator> SyncFamilies;  // 0x0
    };
    typedef BSTSmallArray<unsigned int, 2> SyncFamily;
    typedef BSSpinLock LockType;
    typedef BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
    static BSAudioManager & QInstance();
    static BSAudio & QPlatformInstance();
    static bool QInitialized();
    static void InitSDM();
    static void KillSDM();
    void Initialize(BSAudioInit & arAudioInitializer);
    void Shutdown();
    bool IsAudioRunningDisabled() const { return ((uiStateFlags >> 5) & 1) != 0; }
    bool IsAudioInitialized() const { return (uiStateFlags & 1) != 0; }
    void SuspendAudioThread();
    void ResumeAudioThread();
    void SetAudioThreadSleepTime(unsigned int auiSleepMilliseconds);
    unsigned int GetAudioThreadSleepTime() const;
    void GetSoundHandleByFile(BSSoundHandle & arHandle, const BSResource::ID & arFile, unsigned int auiUsageFlags, unsigned char aucPriority, const char * apDebugString);
    void GetSoundHandleByName(BSSoundHandle & arHandle, const char * apSoundName, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData * apData);
    bool GetSoundHandle(BSSoundHandle & arHandle, const BSISoundDescriptor & arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData * apData);
    bool GetSoundHandleFromResolution(BSSoundHandle & arHandle, const BSISoundDescriptor::Resolution & arRes, unsigned int auiUsageFlags);
    void GetSyncedPlaybackSoundHandle(BSSoundHandle & arOutHandle, BSSoundHandle & arSourceHandle, unsigned int auiUsageFlags);
    void KillAll(bool abWait, unsigned __int64 auiTimeout);
    void RegisterObjectOutputOverride(const NiAVObject * apObj, const BSISoundOutputModel * apAlternateOutput);
    void UnRegisterObjectOutputOverride(const NiAVObject * apObj);
    void SetOPMFrequencyOverride(const BSISoundOutputModel * apOPM, float afMultiplier);
    bool GetOPMFrequencyOverride(const BSISoundOutputModel * apOPM, float & arfMultiplier);
    void SetLocationOverride(const NiAVObject * apAVObj, const NiPoint3A & arLoc);
    void ClearLocationOverride(const NiAVObject * apAVObj);
    void Play(unsigned int auiSoundID);
    void PlayAfter(unsigned int auiSoundID, unsigned __int64 auiDelay);
    void Pause(unsigned int auiSoundID);
    void UnPause(unsigned int auiSoundID);
    void Stop(unsigned int auiSoundID);
    void FadeTo(unsigned int auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds, unsigned int auiFollowUpAction);
    void FadeInPlay(unsigned int auiID, unsigned short ausMilliseconds);
    bool IsPlaying(unsigned int auiSoundID) const;
    bool IsPaused(unsigned int auiSoundID) const;
    unsigned int GetSoundType(unsigned int auiSoundID) const;
    void CategoryFade(const BSISoundCategory * apCategory, BSISoundCategoryUtils::FadeType aeFadeType, unsigned short ausAttenuation, unsigned short ausMilliseconds);
    bool CategoryAttenOverride(const BSGameSound & arSound, unsigned short & arusAttenuation);
    void SetSoundCategory(unsigned int auiSoundID, const BSISoundCategory * apCategory, unsigned short ausTransitionOver);
    void SetSoundOutputModel(unsigned int auiSoundID, const BSISoundOutputModel * apOutputModel);
    void SetEffectChain(unsigned int auiSoundID, const BSIAudioEffectChain * apEffectChain);
    float GetVolume(unsigned int auiSoundID) const;
    void SetVolume(unsigned int auiSoundID, float afNewVolume);
    void FadeVolume(unsigned int auiSoundID, float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS, unsigned short ausReturnDurMS);
    void VolumeChanged();
    void SetFrequency(unsigned int auiSoundID, float afNewFrequency);
    void SetFrequencyVariance(unsigned int auiSoundID, unsigned char aiFreqVariance);
    unsigned __int64 GetDuration(unsigned int auiSoundID) const;
    void SetPosition(unsigned int auiSoundID, const NiPoint3 & arPos);
    void SetBeamEnd(unsigned int auiSoundID, const NiPoint3 & arPos);
    void SetStaticAttenuation(unsigned int auiSoundID, unsigned short ausStaticAttenutation);
    bool IsValid(unsigned int auiSoundID) const;
    void Release(unsigned int auiSoundID, bool abImmediate);
    void NonForwardingRelease(unsigned int auiSoundID, bool abImmediate);
    void SetCompletionCallback(unsigned int auiSoundID, void (*apfnCallback)(void *, bool), void * apSoundContext);
    void SetObjectToFollow(unsigned int auiSoundID, NiAVObject * apObj);
    void ClearFollowedObject(unsigned int auiSoundID);
    void FollowedObjectSwap(NiAVObject * apWasFollowing, NiAVObject * apNowFollowing);
    void Seek(unsigned int auiSoundID, unsigned __int64 auiMilliseconds);
    unsigned int GetPlaybackPosition(unsigned int auiSoundID) const;
    void SetAtListener(unsigned int auiSoundID, bool abSetAtListener);
    void InvalidateAudioSourceID(unsigned int auiSourceID);
    void SetPriority(unsigned int auiSoundID, unsigned char aucPriority);
    void CloneSound(unsigned int auiSourceID, unsigned int auiDestID);
    void SetReverbIndex(unsigned int auiSourceID, unsigned char aucDesiredReverb);
    void StopMovingSounds(NiAVObject * apObj, float afFadeSeconds, unsigned int auiFlags);
    void PositionListener(const NiPoint3 & arNewPosition);
    void OrientListener(const NiPoint3 & arFront, const NiPoint3 & arTop);
    const NiPoint3 & GetListenerPosition() const;
    const NiPoint3 & GetListenerFront() const;
    const NiPoint3 & GetListenerTop() const;
    float GetListenerDistance(const NiPoint3 & arEmitterPosition) const;
    float GetListenerDistanceSq(const NiPoint3 & arEmitterPosition) const;
    void ApplyReverbType(unsigned char aucReverbIndex, const BSIReverbType * apReverbType, unsigned __int64 auiTransitionMS);
    float GetMasterVolume() const { return fMasterVolume; }
    void SetMasterVolume(float afNewVol);
    void MasterVolumeChangedSinkRegistrar(bool aAdd, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> * apSink);
    void SetAudioCacheSize(unsigned int auiNewSize);
    unsigned int GetAudioCacheSize() const;
    void SetCacheEnabled(bool abEnableCache);
    bool GetCacheEnabled() const;
    void ComposeMessage(SOUND_MSG aMsg, unsigned int aID, __int64 aIntData, void * apPointerData, NiAVObject * apAVOjbData, const NiPoint3 & arVector);
protected:
    bool Precache(BSGameSound * apToCache);
public:
    void Precache(const char * apToCache, float afDistance, unsigned int auiFlags);
    void PrecacheDescriptor(const BSISoundDescriptor & arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData * apData);
    bool IsInCache(unsigned __int64 auiSoundHash) const;
    void SetNumericIDCallback(bool (*)(unsigned int, const BSISoundDescriptor *&));
    bool (*GetNumericIDCallback() const)(unsigned int, const BSISoundDescriptor *&) { return AudioCallbacks.pfnIDCallback; }
    void SetNameIDCallback(bool (*)(const char *, const BSISoundDescriptor *&));
    bool (*GetNameIDCallback() const)(const char *, const BSISoundDescriptor *&) { return AudioCallbacks.pfnNameCallback; }
    void SetAudioCallbacks(BSAudioCallbacks aCallbacks) {
        AudioCallbacks.pfnIDCallback = aCallbacks.pfnIDCallback;
        AudioCallbacks.pfnNameCallback = aCallbacks.pfnNameCallback;
        AudioCallbacks.pPostProcessCallback = aCallbacks.pPostProcessCallback;
    }
    void SetSpeedOfSound(float afSpeedInUnitsPerSecond);
    static unsigned int OutstandingIOTasks();
    const BSAudioInit & QInitSettings() const { return InitSettings; }
    unsigned char QCurrentAsyncThreshold() const;
    void SetAsyncThreshold(unsigned char aucThreshold) { ucAsyncPriorityThreshold = BSMIN(aucThreshold, static_cast<unsigned char>(0xFF)); }
    void SignalSeekComplete(unsigned int auiSoundID);
protected:
    BSAudioManager(const BSAudioManager &);
    BSAudioManager();
    ~BSAudioManager();
    BSAudioManager & operator=(const BSAudioManager &);
    void ProcessMessages();
    PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage * apMsg);
    bool DropOrDeferMessage(BSSoundMessage & arMsg, BSGameSound *& arpExtractedSound, PROCESS_AUDIO_MESSAGE_RESULT & areResult);
    void ProcessSoundUpdates();
    void PostProcessingCallback();
    bool UpdateSound(BSGameSound & arSound);
    void PostPrepareStuff(BSGameSound & arSound);
    void DeleteSound(unsigned int auiSoundKey);
    void HandleRegisterMovingSound(unsigned int auiSoundID, const NiPointer<NiAVObject> & arspObj);
    void HandleUnRegisterMovingSound(unsigned int auiID);
    void HandleStopMovingSoundOnTarget(BSSoundMessage * apMsg);
    void UpdateMovingSounds();
    void DoStartPlayback(BSGameSound & arSound);
    void DoApplySeek(BSGameSound & arSound, unsigned int auiSeekMS);
    BSSoundMessage * GetFreeMessage(BSSoundMessage * apInitializer);
    void FreeMessage(BSSoundMessage * apMsgToFree);
    BSSoundMessage * AcquireMessage(SOUND_MSG aMsg, unsigned int aID, __int64 aIntData, void * apPointerData, NiAVObject * apAVObjData, const NiPoint3 & arVector);
    void StartAudioThread();
    void StopAudioThread();
    void ClearMaps();
    void AddToCache(BSGameSound * apToCache);
    BSGameSound * GetFromCache(unsigned __int64 auiSoundHash, unsigned int auiSourceID, unsigned int auiAlternate, unsigned int auiFlagsToApply);
    void ClearCache();
    bool GetMultisoundHandle(BSSoundHandle & arHandle, const BSISoundDescriptor & arDesc, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData * apData);
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int> & arListToFill) const;
    unsigned int GetMultisoundMasterID(unsigned int auiMultisoundID) const;
    void UpdateMultisounds();
    bool IsInitializationMessage(const SOUND_MSG aMsg) const;
    bool GetFlag(unsigned int auiFlag) const { return (uiStateFlags & auiFlag) != 0; }
    void SetFlag(unsigned int auiFlag) { uiStateFlags |= auiFlag; }
    void ClearFlag(unsigned int auiFlag) { uiStateFlags &= ~auiFlag; }
private:
    static const unsigned int BSAM_MANAGER_INITIALIZED;
    static const unsigned int BSAM_PLATFORM_INITIALIZED;
    static const unsigned int BSAM_PLATFORM_INIT_FAILED;
    static const unsigned int BSAM_CACHE_ENABLED;
    static const unsigned int BSAM_SHUTTING_DOWN;
    static const unsigned int BSAM_RUN_DISABLED;
    static const unsigned int AUDIO_MESSAGE_LIST_COUNT;
protected:
    int iMessageListIndex;  // 0x0
    int iMessageProcessingListIndex;  // 0x4
    SoundMessageList * pMessages[2];  // 0x8
    SoundMessageStack * pFreeMessages;  // 0x18
    SoundMessageStack * pGarbageMessages;  // 0x20
    BSTHashMap<unsigned int, BSGameSound *, BSTDefaultScatterTable> SoundMap;  // 0x28
    BSTHashMap<unsigned int, BSSoundInfo *, BSTDefaultScatterTable> SoundStateMap;  // 0x58
    BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> MovingRefrMap;  // 0x88
    BSTHashMap<const NiAVObject *, const BSISoundOutputModel *, BSTDefaultScatterTable> OutputOverrideMap;  // 0xb8
    BSTHashMap<const BSISoundOutputModel *, float, BSTDefaultScatterTable> OPMFrequencyOverrideMap;  // 0xe8
    BSTHashMap<unsigned int, BSMultisound *, BSTDefaultScatterTable> MultisoundMap;  // 0x118
    BSTHashMap<const NiAVObject *, NiPoint3, BSTDefaultScatterTable> LocationOverrideMap;  // 0x148
    BSAudioManager::SyncedPlaybackManager SyncManager;  // 0x178
    BSTList<BSGameSound *, BSTListHeapAllocator> CachedSoundList;  // 0x190
    unsigned int uiCurrentCacheSize;  // 0x198
    unsigned int uiAudioThreadID;  // 0x19c
    BSAudioManagerThread * pUpdateThread;  // 0x1a0
    unsigned int uiAudioThreadSleepTime;  // 0x1a8
    unsigned int uiAudioHWThread;  // 0x1ac
    BSAudioInit InitSettings;  // 0x1b0
    unsigned int uiAudioCacheSize;  // 0x200
    unsigned int uiMaxAudioCacheSize;  // 0x204
    unsigned int uiMaxSizeForCachedSound;  // 0x208
    unsigned int uiStateFlags;  // 0x20c
    float fMasterVolume;  // 0x210
    unsigned char ucAsyncPriorityThreshold;  // 0x214
    float fInvSpeedInUnitsPerMS;  // 0x218
    BSAudioCallbacks AudioCallbacks;  // 0x220
#ifdef BETAVERSION
    BSAudioDebugData * pDebugData;  // 0x270
#endif
#ifdef BETAVERSION   // only for the debug pages
public:
    void EnableDebugOutput();
    void CollectDebugData(BSAudioDebug::DATA_COLLECT_TYPE aeDataType);
    void DisableDebugOutput();
    bool QDebugDataReady();
    BSAudioDebugData &QDebugData();
    void ResetDebugData();
protected:
    void UpdateDebugData(BSAudioDebug::DATA_COLLECT_TYPE);
#endif
#ifdef BETAVERSION
public:
    void DumpSoundMap();
    static unsigned int GetIOUsageKBytes();
protected:
    void InitDebugData();
    void KillDebugData();
    void DumpSoundMapImpl();
#endif
};
