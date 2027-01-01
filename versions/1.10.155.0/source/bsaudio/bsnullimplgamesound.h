#pragma once
#include "bsaudio/bsgamesound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSResource { struct ID; }

class BSNullImplGameSound : public BSGameSound {
    BSNullImplGameSound();
public:
    BSNullImplGameSound(const BSResource::ID & arFile);
    virtual bool SyncOpen();
    virtual bool StartAsyncOpen();
    virtual bool TestAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void UpdateEmitterPosition();
    virtual bool Update();
    virtual void Seek(unsigned int);
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound &);
    virtual bool IsSeeking() const;
    virtual unsigned int GetCurrentPlaybackPosition() const;
private:
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool);
    virtual void StartSyncedPlaybackImpl(BSGameSound &);
    virtual void StopSyncedPlaybackImpl(BSGameSound &);
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3 & aNewPos);
    virtual void GetEmitterPositionImpl(NiPoint3 & aPosition) const;
    NiPoint3 Position;  // 0xc8
};
