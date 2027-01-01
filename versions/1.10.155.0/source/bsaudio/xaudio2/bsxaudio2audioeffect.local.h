#pragma once
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/xaudio2/bsxaudio2audioeffect.h"

class BSCXAPOWrapper;
class BSFixedString;
class BSIAudioEffectParameters;
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_PROCESS_BUFFER_PARAMETERS;

namespace `anonymous-namespace' {

class BSOverdrive_XAPO : public BSCXAPOWrapper {
public:
    BSOverdrive_XAPO();
    virtual ~BSOverdrive_XAPO();
    virtual unsigned int GetKey() const;
    virtual const BSFixedString & GetName() const;
    virtual void ResetState();
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int);
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters &);
public:
    unsigned int uiChannelCount;  // 0x30
    float fInputGain;  // 0x34
    float fOutputGain;  // 0x38
    float fLowThreshold;  // 0x3c
    float fHighThreshold;  // 0x40
    float fInverseThresholdDelta;  // 0x44
    float fThresholdRatio;  // 0x48
};

class BSStateVariableFilter_XAPO : public BSCXAPOWrapper {
public:
    BSStateVariableFilter_XAPO();
    virtual ~BSStateVariableFilter_XAPO();
    virtual unsigned int GetKey() const;
    virtual const BSFixedString & GetName() const;
    virtual void ResetState();
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int);
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters &);
    void SetFrequencyControl(float, float);
public:
    static const unsigned int uiMaxChannelsC;
    float fLowpassDelayA[8];  // 0x30
    float fBandpassDelayA[8];  // 0x50
    float fCenterFrequency;  // 0x70
    float fFrequencyControl;  // 0x74
    float fInverseQ;  // 0x78
    unsigned int uiChannelCount;  // 0x7c
    BSAudioEffects::BSStateVariableFilterParams::FILTER_MODE eFilterMode;  // 0x80
};

class BSDelayEffect_XAPO : public BSCXAPOWrapper {
public:
    BSDelayEffect_XAPO();
    virtual ~BSDelayEffect_XAPO();
    virtual unsigned int GetKey() const;
    virtual const BSFixedString & GetName() const;
    virtual void ResetState();
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int);
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters &);
public:
    static const unsigned int MaxChannelsC;
    static const unsigned int MaxSampleRateC;
    static const unsigned int MaxDelaySamplesC;
    float DelayBuf[9600];  // 0x30
    float * pBufEnd;  // 0x9630
    float * pBufCur;  // 0x9638
    float WetPct;  // 0x9640
    float FeedbackPct;  // 0x9644
    unsigned int DelayMS;  // 0x9648
    unsigned int ChannelCount;  // 0x964c
};

template <class T, int U>
class BSCXAPOCache {
public:
    BSCXAPOCache();
    // TODO QFreeObject: DEPENDENT * QFreeObject()
    // TODO ObjectCacheA: its type differs between instantiations, such as ?
};

struct AutoRegisterBSCXAPOCreator {
    AutoRegisterBSCXAPOCreator(unsigned int, BSCXAPOWrapper * (*)(), const BSFixedString &);
};

}  // namespace `anonymous-namespace'
