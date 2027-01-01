#pragma once
#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#endif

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
    virtual bool PriorityTest(BSGameSound * apToCompare) const { return ucPriority < apToCompare->ucPriority; }
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound *, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency() {}
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound &) = 0;
#ifdef BETAVERSION
    virtual unsigned int GetChannels() const;
    virtual void GetOutputMatrix(BSScrapArray<float> &) const;
#endif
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
    SoundMessageList & GetMessageQueue() { return QueuedMessages; }
    bool HasQueuedMessages() const;
    const BSFixedString &QDebugIdentifier() const {
#ifdef BETAVERSION
        return DebugIdentifier;
#else
        return BSFixedString::QEmptyString();
#endif
    }
    const char * QDebugIDCString() const { return ""; }
    void SetID(unsigned int aiNewID) { uiSoundID = aiNewID; }
    unsigned int GetID() const { return uiSoundID; }
    bool HasBeenOpened() const { return ((uiStateFlags >> 2) & 1) != 0; }
    void SetOpened(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_OPENED;
        else
            uiStateFlags &= ~GSF_OPENED;
    }
    bool IsOpening() const { return (uiStateFlags & GSF_OPENING) != 0; }
    void SetOpening(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_OPENING;
        else
            uiStateFlags &= ~GSF_OPENING;
    }
    bool IsAsyncOpening() const { return ((uiStateFlags >> 1) & 1) != 0; }
    void SetAsyncOpening(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_ASYNC_OPENING;
        else
            uiStateFlags &= ~GSF_ASYNC_OPENING;
    }
    void OpenCanceled() { OpenResult(false); }
    bool IsPlayable() const { return ((uiStateFlags >> 4) & 1) != 0; }
    void SetPlayable(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_PREPARED;
        else
            uiStateFlags &= ~GSF_PREPARED;
    }
    bool IsValid() const { return ((uiStateFlags >> 3) & 1) != 0; }
    void SetValid(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_VALID;
        else
            uiStateFlags &= ~GSF_VALID;
    }
    bool IsPlaying() const { return ((uiStateFlags >> 7) & 1) != 0; }
    void SetPlaying(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_PLAYING;
        else
            uiStateFlags &= ~GSF_PLAYING;
    }
    bool IsInDecay() const { return ((uiStateFlags >> 12) & 1) != 0; }
    void SetIsInDecay(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_DECAY;
        else
            uiStateFlags &= ~GSF_DECAY;
    }
    bool QPositionSet() const { return ((uiStateFlags >> 5) & 1) != 0; }
    void SetPositionSet(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_POSITION_SET;
        else
            uiStateFlags &= ~GSF_POSITION_SET;
    }
    bool QFreqDirty() const { return ((uiStateFlags >> 15) & 1) != 0; }
    void SetFreqDirty(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_FREQ_DIRTY;
        else
            uiStateFlags &= ~GSF_FREQ_DIRTY;
    }
    bool IsPaused() const { return ((uiStateFlags >> 9) & 1) != 0; }
    void SetPaused(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_PAUSED;
        else
            uiStateFlags &= ~GSF_PAUSED;
    }
    float GetVolume() const { return fCurrentVolume; }
    bool IsInaudible() const { return ((uiStateFlags >> 13) & 1) != 0; }
    void SetInaudible(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_INAUDIBLE_STOP;
        else
            uiStateFlags &= ~GSF_INAUDIBLE_STOP;
    }
    void VolumeChanged() { SetVolume(fCurrentVolume); }
    bool IsFading() const;
    void SetFading(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_FADING;
        else
            uiStateFlags &= ~GSF_FADING;
    }
    bool IsSoundFinished() const { return ((uiStateFlags >> 10) & 1) != 0; }
    void SetSoundFinished(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_FINISHED;
        else
            uiStateFlags &= ~GSF_FINISHED;
    }
    void SetHasPlayed(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_HAS_PLAYED;
        else
            uiStateFlags &= ~GSF_HAS_PLAYED;
    }
    bool HasPlayed() const { return ((uiStateFlags >> 8) & 1) != 0; }
    void SetStreamReading(bool);
    bool QStreamReading() const { return (uiStateFlags & GSF_STREAM_READING) != 0; }
    void SetStreamInUse(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_STREAM_IN_USE;
        else
            uiStateFlags &= ~GSF_STREAM_IN_USE;
    }
    bool QStreamInUse() const { return ((uiStateFlags >> 17) & 1) != 0; }
    void SetOwnsStream(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_OWNS_STREAM;
        else
            uiStateFlags &= ~GSF_OWNS_STREAM;
    }
    bool QOwnsStream() const { return ((uiStateFlags >> 18) & 1) != 0; }
    void SetExplicitPause(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_EXPLICIT_PAUSE;
        else
            uiStateFlags &= ~GSF_EXPLICIT_PAUSE;
    }
    bool QExplicitPause() const { return ((uiStateFlags >> 19) & 1) != 0; }
    unsigned int GetSize() const;
    bool IsSimpleLoop() const;
    bool IsLoopingSound() const {
        return (uiSoundTypeFlags & GSF_FADING) != 0 || (uiSoundTypeFlags & GSF_INAUDIBLE_STOP) != 0 || (uiSoundTypeFlags & GSF_DECAY) != 0;
    }
    bool IsEnvelopeLoop() const { return (uiSoundTypeFlags & GSF_INAUDIBLE_STOP) != 0 || (uiSoundTypeFlags & GSF_DECAY) != 0; }
    bool IsEnvelopeLoopFast() const { return ((uiSoundTypeFlags >> 12) & 1) != 0; }
    bool IsEnvelopeLoopSlow() const;
    bool IsMusic() const { return ((uiSoundTypeFlags >> 5) & 1) != 0; }
    bool IsOneShot() const { return ((uiSoundTypeFlags >> 4) & 1) != 0; }
    void MakeOneShot() { uiSoundTypeFlags |= GSF_PREPARED; }
    void SetFreqVariance(unsigned char aucVary) { ucFreqVariance = aucVary; }
    unsigned char GetFreqVariance() const { return ucFreqVariance; }
    void SetForcedAtListener(bool abIn) {
        if (abIn)
            uiSoundTypeFlags |= GSF_FINISHED;
        else
            uiSoundTypeFlags &= ~GSF_FINISHED;
    }
    bool QForcedAtListener() const {
        return (uiSoundTypeFlags & GSF_FINISHED) != 0 || ((uiSoundTypeFlags & GSF_ASYNC_OPENING) != 0 && (uiSoundTypeFlags & GSF_OPENED) == 0);
    }
    bool QExternalLoad() const { return ((uiSoundTypeFlags >> 14) & 1) != 0; }
    bool QProtectedOutput() const { return ((uiSoundTypeFlags >> 15) & 1) != 0; }
    bool Is3DSound() const;
    bool Is2DRadiusSound() const;
    unsigned int GetSoundType() const { return uiSoundTypeFlags; }
    void SetSoundType(unsigned int aiNew) { uiSoundTypeFlags = aiNew; }
    void SetSourceID(unsigned int auiSourceID) { uiSourceID = auiSourceID; }
    unsigned int QSourceID() const { return uiSourceID; }
    void SetAlternateID(unsigned int auiAlternateID) { uiAlternateID = auiAlternateID; }
    unsigned int QAlternateID() const { return uiAlternateID; }
    unsigned int GetDuration() const { return spSource && spSource->QIsReady() ? spSource->GetDurationMS() : 0; }
    unsigned int GetDecayMS() const;
    void SetStaticAttenuation(unsigned short aiNewAtt) {
        usStaticAttenuation = aiNewAtt;
        SetVolume(fCurrentVolume);
    }
    unsigned short GetStaticAttenuation() const { return usStaticAttenuation; }
    void SetLastPositionSetTime(unsigned __int64 auiLastTime) { uiLastPositionSetTime = auiLastTime; }
    unsigned __int64 QLastPositionSetTime() const { return uiLastPositionSetTime; }
    void SetSystemAttenuation(unsigned short aiNewAtt) {
        usSystemAttenuation = aiNewAtt;
        SetVolume(fCurrentVolume);
    }
    unsigned short GetSystemAttenuation() const { return usSystemAttenuation; }
    void SetFaderAttenuation(unsigned short);
    unsigned short GetFaderAttenuation() const;
    void SetDistanceAttenuation(unsigned short aiNewAtt) {
        usDistanceAttenuation = aiNewAtt;
        SetVolume(fCurrentVolume);
    }
    unsigned short GetDistanceAttenuation() const { return usDistanceAttenuation; }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    void SetDistanceToListener(float afnewDistance) { fDistanceToListener = afnewDistance; }
    void SetBeamEnd(const NiPoint3 & arvIn) {
        vBeamEnd = arvIn;
        uiStateFlags |= GSF_BEAM_POINT_SET;
    }
    const NiPoint3 & GetBeamEnd() const { return vBeamEnd; }
    bool IsValidBeam() const { return ((uiStateFlags >> 6) & 1) != 0; }
    void SetValidBeam(bool abIn) {
        if (abIn)
            uiStateFlags |= GSF_BEAM_POINT_SET;
        else
            uiStateFlags &= ~GSF_BEAM_POINT_SET;
    }
    void SetPriority(unsigned char aucNewPriority) { ucPriority = aucNewPriority; }
    unsigned char GetPriority() const { return ucPriority; }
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
    void SaveBackupPosition(const NiPoint3 & arPosition) {
        BackupPosition.x = arPosition.x;
        BackupPosition.y = arPosition.y;
        BackupPosition.z = arPosition.z;
    }
    const NiPoint3 & QBackupPosition() const { return BackupPosition; }
    void RecalcAttenuationCurve() { RecalcAttenuationCurveImpl(); }
    float GetMaxDistance() const;
    void SetFrequency(float afNewFrequency);
    float GetFrequency() const { return static_cast<float>(ucFreqBase) * 0.01f; }
    void CalcInitialFrequency();
    bool IsInCategory(const BSISoundCategory * apCategory, bool abExclusive) const;
    const BSISoundCategory * QCategory() const { return pCategory; }
    void SetCategory(const BSISoundCategory * apNewCategory) { pCategory = apNewCategory; }
    const BSISoundOutputModel * QOutputModel() const { return pOutputModel; }
    void SetOutputModel(const BSISoundOutputModel * apNewModel);
    const BSIAudioEffectChain * QEffectChain() const { return pEffectChain; }
    void SetEffectChain(const BSIAudioEffectChain * apEffectChain) {
        if (pEffectChain != apEffectChain) {
            pEffectChain = apEffectChain;
            DoApplyEffectChain();
        }
    }
    BSTSmallArray<BSAudioMonitor::Request, 3> & QMonitors() { return MonitorsA; }
    const BSTSmallArray<BSAudioMonitor::Request, 3> & QMonitors() const { return MonitorsA; }
    bool MatchesSoundHash(unsigned __int64 auiSoundHash) const { return GetSoundHash() == auiSoundHash; }
    bool MatchesSoundHash(BSGameSound *auiSoundHash) const { return GetSoundHash() == auiSoundHash->GetSoundHash(); }
    unsigned __int64 GetSoundHash() const { return (static_cast<unsigned __int64>(File.QDir()) << 32) | File.QFile(); }
    unsigned short Calc2DAttenuation() const;
    void SetReverbIndex(unsigned char aucReverbIndex) {
        if (ucReverbIndex != aucReverbIndex) {
            ucReverbIndex = aucReverbIndex;
            DoApplyReverbIndex();
        }
    }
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
#ifdef BETAVERSION
    BSFixedString DebugIdentifier;  // 0xc8
#endif
#ifdef BETAVERSION
public:
    void SetDebugID(const BSFixedString &arDebugID) { DebugIdentifier = arDebugID; }
    float GetEmitterAngle() const;
#endif
};
