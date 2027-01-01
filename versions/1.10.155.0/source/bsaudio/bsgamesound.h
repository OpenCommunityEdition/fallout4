#pragma once
#include "bsaudio/bsaudio.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSAudioDataSrcBase;
class BSFixedString;
class BSGameSound;
class BSIAudioEffectChain;
class BSISoundCategory;
class BSISoundOutputModel;
class BSSoundMessage;
class BSTArrayHeapAllocator;
template <class T, class U> class BSTArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSAudioMonitor { class Request; }

class BSGameSound {
public:
    enum STATE_FLAGS {
        GSF_OPENING = 1,
        GSF_ASYNC_OPENING,
        GSF_OPENED = 4,
        GSF_VALID = 8,
        GSF_PREPARED = 16,
        GSF_POSITION_SET = 32,
        GSF_BEAM_POINT_SET = 64,
        GSF_PLAYING = 128,
        GSF_HAS_PLAYED = 256,
        GSF_PAUSED = 512,
        GSF_FINISHED = 0x400,
        GSF_FADING = 0x800,
        GSF_DECAY = 0x1000,
        GSF_INAUDIBLE_STOP = 0x2000,
        GSF_SEEKING = 0x4000,
        GSF_FREQ_DIRTY = 0x8000,
        GSF_STREAM_READING = 0x10000,
        GSF_STREAM_IN_USE = 0x20000,
        GSF_OWNS_STREAM = 0x40000,
        GSF_EXPLICIT_PAUSE = 0x80000,
    };
protected:
    virtual void OutputModelChangedImpl();
public:
    virtual ~BSGameSound();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound * apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound *, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound &) = 0;
private:
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound &) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound &) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3 &) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3 &) const = 0;
protected:
    bool OpenResult(bool abResult);
    float CalcEffectiveVolumeAmplitude() const;
    short CalcEffectiveVolumeMillibels() const;
    float CalcEffectiveDistance(const NiPoint3 & arActualPosition, NiPoint3 & arEffectivePosition) const;
    float UpdateFrequencyModifier();
    static unsigned int CalcEnvFastSeekSample(unsigned int auiCurrSample, unsigned int auiTotalSamples, unsigned int auiLoopStartSample, unsigned int auiLoopEndSample, const BSTArray<unsigned int, BSTArrayHeapAllocator> & arCuePointA, const char * apDebugID);
    void Set2DAttenuation();
private:
    BSGameSound(const BSGameSound & arFile);
public:
    BSGameSound(const BSResource::ID & arFile);
    void QueueMessage(BSSoundMessage * apMsgToQueue);
    SoundMessageList & GetMessageQueue();
    bool HasQueuedMessages() const;
    const BSFixedString & QDebugIdentifier() const;
    const char * QDebugIDCString() const;
    void SetID(unsigned int aiNewID);
    unsigned int GetID() const;
    bool HasBeenOpened() const;
    void SetOpened(bool abIn);
    bool IsOpening() const;
    void SetOpening(bool abIn);
    bool IsAsyncOpening() const;
    void SetAsyncOpening(bool abIn);
    void OpenCanceled();
    bool IsPlayable() const;
    void SetPlayable(bool abIn);
    bool IsValid() const;
    void SetValid(bool abIn);
    bool IsPlaying() const;
    void SetPlaying(bool abIn);
    bool IsInDecay() const;
    void SetIsInDecay(bool abIn);
    bool QPositionSet() const;
    void SetPositionSet(bool abIn);
    bool QFreqDirty() const;
    void SetFreqDirty(bool abIn);
    bool IsPaused() const;
    void SetPaused(bool abIn);
    float GetVolume() const;
    bool IsInaudible() const;
    void SetInaudible(bool abIn);
    void VolumeChanged();
    bool IsFading() const;
    void SetFading(bool abIn);
    bool IsSoundFinished() const;
    void SetSoundFinished(bool abIn);
    void SetHasPlayed(bool abIn);
    bool HasPlayed() const;
    void SetStreamReading(bool);
    bool QStreamReading() const;
    void SetStreamInUse(bool abIn);
    bool QStreamInUse() const;
    void SetOwnsStream(bool abIn);
    bool QOwnsStream() const;
    void SetExplicitPause(bool abIn);
    bool QExplicitPause() const;
    unsigned int GetSize() const;
    bool IsSimpleLoop() const;
    bool IsLoopingSound() const;
    bool IsEnvelopeLoop() const;
    bool IsEnvelopeLoopFast() const;
    bool IsEnvelopeLoopSlow() const;
    bool IsMusic() const;
    bool IsOneShot() const;
    void MakeOneShot();
    void SetFreqVariance(unsigned char aucVary);
    unsigned char GetFreqVariance() const;
    void SetForcedAtListener(bool abIn);
    bool QForcedAtListener() const;
    bool QExternalLoad() const;
    bool QProtectedOutput() const;
    bool Is3DSound() const;
    bool Is2DRadiusSound() const;
    unsigned int GetSoundType() const;
    void SetSoundType(unsigned int aiNew);
    void SetSourceID(unsigned int auiSourceID);
    unsigned int QSourceID() const;
    void SetAlternateID(unsigned int auiAlternateID);
    unsigned int QAlternateID() const;
    unsigned int GetDuration() const;
    unsigned int GetDecayMS() const;
    void SetStaticAttenuation(unsigned short aiNewAtt);
    unsigned short GetStaticAttenuation() const;
    void SetLastPositionSetTime(unsigned __int64 auiLastTime);
    unsigned __int64 QLastPositionSetTime() const;
    void SetSystemAttenuation(unsigned short aiNewAtt);
    unsigned short GetSystemAttenuation() const;
    void SetFaderAttenuation(unsigned short);
    unsigned short GetFaderAttenuation() const;
    void SetDistanceAttenuation(unsigned short aiNewAtt);
    unsigned short GetDistanceAttenuation() const;
    float GetLastDistanceToListener() const;
    void SetDistanceToListener(float afnewDistance);
    void SetBeamEnd(const NiPoint3 & arvIn);
    const NiPoint3 & GetBeamEnd() const;
    bool IsValidBeam() const;
    void SetValidBeam(bool abIn);
    void SetPriority(unsigned char aucNewPriority);
    unsigned char GetPriority() const;
    bool PriorityTest(unsigned char apToCompare) const;
    bool IsFinishedOneShot() const;
    void Play();
    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);
    void Stop(bool abImmediate);
    void StartSyncedPlayback(BSGameSound & arBossSound);
    void StopSyncedPlayback(BSGameSound & arBossSound);
    void SetVolume(float afNewVolume);
    void SetEmitterPosition(const NiPoint3 & arPosition);
    void GetEmitterPosition(NiPoint3 & arPosition) const;
    void SaveBackupPosition(const NiPoint3 & arPosition);
    const NiPoint3 & QBackupPosition() const;
    void RecalcAttenuationCurve();
    float GetMaxDistance() const;
    void SetFrequency(float afNewFrequency);
    float GetFrequency() const;
    void CalcInitialFrequency();
    bool IsInCategory(const BSISoundCategory * apCategory, bool abExclusive) const;
    const BSISoundCategory * QCategory() const;
    void SetCategory(const BSISoundCategory * apNewCategory);
    const BSISoundOutputModel * QOutputModel() const;
    void SetOutputModel(const BSISoundOutputModel * apNewModel);
    const BSIAudioEffectChain * QEffectChain() const;
    void SetEffectChain(const BSIAudioEffectChain * apEffectChain);
    BSTSmallArray<BSAudioMonitor::Request, 3> & QMonitors();
    const BSTSmallArray<BSAudioMonitor::Request, 3> & QMonitors() const;
    bool MatchesSoundHash(unsigned __int64 auiSoundHash) const;
    bool MatchesSoundHash(BSGameSound * auiSoundHash) const;
    unsigned __int64 GetSoundHash() const;
    unsigned short Calc2DAttenuation() const;
    void SetReverbIndex(unsigned char aucReverbIndex);
private:
    BSGameSound & operator=(const BSGameSound &);
protected:
    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;  // 0x8
    NiPoint3 vBeamEnd;  // 0x30
    NiPoint3 BackupPosition;  // 0x3c
    BSResource::ID File;  // 0x48
    SoundMessageList QueuedMessages;  // 0x58
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x68
    const BSISoundCategory * pCategory;  // 0x70
    const BSISoundOutputModel * pOutputModel;  // 0x78
    const BSIAudioEffectChain * pEffectChain;  // 0x80
    unsigned __int64 uiLastPositionSetTime;  // 0x88
    unsigned int uiSoundID;  // 0x90
    unsigned int uiSoundTypeFlags;  // 0x94
    unsigned int uiStateFlags;  // 0x98
    unsigned int uiSourceID;  // 0x9c
    unsigned int uiAlternateID;  // 0xa0
    float fCurrentVolume;  // 0xa4
    float fDistanceToListener;  // 0xa8
    float fInitialFrequencyMult;  // 0xac
    float fCurrentFreqModifier;  // 0xb0
    unsigned short usStaticAttenuation;  // 0xb4
    unsigned short usSystemAttenuation;  // 0xb6
    unsigned short usDistanceAttenuation;  // 0xb8
    unsigned short usFaderAttenuation;  // 0xba
    unsigned char ucFreqBase;  // 0xbc
    unsigned char ucFreqVariance;  // 0xbd
    unsigned char ucPriority;  // 0xbe
    unsigned char ucMaxDistCoeff;  // 0xbf
    unsigned char ucReverbIndex;  // 0xc0
};
