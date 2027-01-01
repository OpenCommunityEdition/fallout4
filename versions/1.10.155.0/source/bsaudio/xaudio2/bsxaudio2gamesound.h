#pragma once
#include "bsaudio/bsgamesound.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bscore/bstevent.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/directx/include/x3daudio.h"
#include "sdk/directx/include/xaudio2.h"

class BSXAudio2Audio;
class BSXAudio2GameSound;
class BSXAudio2StreamState;
class NiPoint3;
struct BSXAudio2StreamEvent;
struct IXAudio2SourceVoice;
struct X3DAUDIO_LISTENER;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { struct ID; }

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent> {
    BSXAudio2GameSound(const BSXAudio2GameSound & arFile);
public:
    BSXAudio2GameSound(const BSResource::ID & arFile);
    virtual ~BSXAudio2GameSound();
    virtual bool SyncOpen();
    virtual bool StartAsyncOpen();
    virtual bool TestAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void Copy(BSGameSound * apToCopy, bool abPlayable);
    virtual void UpdateEmitterPosition();
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int auiMilliseconds);
    void SeekInSamples(unsigned int auiSamples);
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound & arSrcSound);
    virtual bool IsSeeking() const;
    unsigned int GetCurrentPlaybackSamples() const;
    virtual unsigned int GetCurrentPlaybackPosition() const;
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent &, BSTEventSource<BSXAudio2StreamEvent> *);
#ifdef BETAVERSION
    virtual void GetOutputMatrix(BSScrapArray<float> & arOutputMatrixA) const;
    virtual unsigned int GetChannels() const;
#endif
    static void SetAudioImplementation(BSXAudio2Audio * apAudioImplementation) { pAudioImplementation = apAudioImplementation; }
    static void SetXAudioListener(X3DAUDIO_LISTENER * apXAudioListener) { pXAudioListener = apXAudioListener; }
    static void SetupDefaultOutputMatrices();
    static void ClearDefaultOutputMatrices();
private:
    void InitialSubmit();
    void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket & arPacket);
    bool QSeeking() const { return iSeekSampleOffset != -1; }
    bool QStreamDriver() const;
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool abImmediate);
    virtual void StartSyncedPlaybackImpl(BSGameSound & arBossSound);
    virtual void StopSyncedPlaybackImpl(BSGameSound &);
    virtual void SetVolumeImpl();
    virtual void OutputModelChangedImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3 & arPosition);
    virtual void GetEmitterPositionImpl(NiPoint3 & arPosition) const;
    long StartXAudio2Voice(unsigned int auiCurrSampleOffset);
    const BSXAudio2DataSrc * QSrc() const;
    BSXAudio2DataSrc * QSrc();
    virtual void OnVoiceProcessingPassStart(unsigned int);
    virtual void OnVoiceProcessingPassEnd();
    virtual void OnStreamEnd();
    virtual void OnBufferStart(void *);
    virtual void OnBufferEnd(void * apContext);
    virtual void OnLoopEnd(void *);
    virtual void OnVoiceError(void *, long);
    BSXAudio2GameSound & operator=(const BSXAudio2GameSound &);
    static const int iNotSeekingC;
    static const unsigned int uiMaxSourceChannelsSC;
    static float EmitterAzimuths[6];
    static BSXAudio2Audio * pAudioImplementation;
    static X3DAUDIO_LISTENER * pXAudioListener;
    static const unsigned int uiXAudioCurvePointsC;
    X3DAUDIO_DISTANCE_CURVE Curve;  // 0xd8
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];  // 0xe4
    X3DAUDIO_DSP_SETTINGS DSPSettings;  // 0x144
    X3DAUDIO_EMITTER Emitter;  // 0x17c
    X3DAUDIO_CONE Cone;  // 0x1fc
    IXAudio2SourceVoice * pSourceVoice;  // 0x220
    BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState;  // 0x228
    unsigned __int64 uiLastPositionUpdate;  // 0x230
    int iNetSamplesAtStart;  // 0x238
    int iSeekSampleOffset;  // 0x23c
    unsigned int uiPacketsSubmitted;  // 0x240
    unsigned short usPacketsInQueue;  // 0x244
};
