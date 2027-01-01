#pragma once

class BSIAudioEffectChain;
class BSISoundCategory;
class BSISoundOutputModel;
class BSSoundHandle;
class NiAVObject;
class NiPoint3;

class BSSoundHandle {
public:
    enum LOOP_TYPE {
        LT_NONE,
        LT_WHOLE_FILE,
        LT_ENV_FAST,
        LT_ENV_SLOW,
    };
    enum ASSUMED_STATE {
        ASSUMED_STATE_INITIALIZED,
        ASSUMED_STATE_PLAYING,
        ASSUMED_STATE_STOPPED,
        ASSUMED_STATE_PAUSED,
    };
    BSSoundHandle(unsigned int auiID) : iSoundID(auiID), bAssumeSuccess(false), eState(0) {}
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    void Clear() {
        iSoundID = 0xFFFFFFFF;
        bAssumeSuccess = false;
        eState = 0;
    }
    bool Play();
    bool PlayAfter(unsigned __int64 aiDelay);
    bool Pause();
    bool Stop();
    bool IsPlaying() const;
    bool IsPaused() const;
    bool IsValid() const;
    unsigned int GetSoundType() const;
    BSSoundHandle::LOOP_TYPE GetLoopType() const;
    bool IsEnvelopeLoop() const;
    void SetSoundCategory(const BSISoundCategory * apCategory, unsigned short ausTransitionOver);
    void SetOutputModel(const BSISoundOutputModel * apOutputModel);
    void SetEffectChain(const BSIAudioEffectChain * apEffectChain);
    void SetReverbIndex(unsigned char aucDesiredReverb);
    float GetVolume() const;
    bool SetVolume(float aiNewVolume);
    bool FadeVolume(float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS, unsigned short ausReturnDurMS);
    bool SetFrequency(float afNewFrequency);
    bool SetFrequencyVariance(unsigned char aiFreqVariance);
    bool SetStaticAttenuation(unsigned short aiStaticAttenuation);
    unsigned __int64 GetDuration() const;
    bool IsReady() const;
    bool SetPosition(const NiPoint3 & arPos);
    bool SetBeamEnd(const NiPoint3 & arPos);
    unsigned int GetID() const { return iSoundID; }
    void SetObjectToFollow(NiAVObject * apObj);
    void ClearFollowedObject();
    void Seek(unsigned __int64 aiMilliseconds);
    unsigned int GetPlaybackPosition() const;
    void SetFollowsListener(bool abFollowsListener);
    void SetCompletionCallback(void (*apfnCallback)(void *, bool), void * apContext);
    static void SetAddMovingSoundCallback(void (*apfnCallback)(NiAVObject *)) { pfnAddMovingSoundCallback = apfnCallback; }
    bool Release(bool abImmediate);
    bool NonForwardingRelease(bool abImmediate);
    bool FadeTo(unsigned short ausTargetAttenuation, unsigned short ausMilliseconds);
    bool FadeInPlay(unsigned short ausMilliseconds);
    bool FadeOutAndRelease(unsigned short ausMilliseconds);
    void SetPriority(unsigned char aiPriority);
    void SetAssumeSuccess(bool abAssumeSuccess) { bAssumeSuccess = abAssumeSuccess; }
    void CloneState(unsigned int auiIDToClone);
    BSSoundHandle::ASSUMED_STATE QState() const;
    bool operator==(unsigned int) const;
    bool operator==(const BSSoundHandle &) const;
    bool operator!=(unsigned int aCmp);
    bool operator!=(const BSSoundHandle & aCmp) const { return aCmp.iSoundID != iSoundID; }
    static const BSSoundHandle NullHandle;
protected:
    static void (*pfnAddMovingSoundCallback)(NiAVObject *);
    unsigned int iSoundID;  // 0x0
    bool bAssumeSuccess;  // 0x4
    unsigned char eState;  // 0x5
};
