#pragma once
#include "bscore/bscoretypes.h"

class BSFixedString;
class BSIAudioEffectParameters;
class BSIAudioEffectVisitorBase;
class BSStorage;

class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
    virtual unsigned int GetKey() const = 0;
    virtual const BSFixedString & GetName() const = 0;
    virtual BSIAudioEffectParameters * Clone() const = 0;
    virtual bool IsEqual(const BSIAudioEffectParameters &) const = 0;
    virtual unsigned int QSerializationSize() const = 0;
    virtual bool Serialize(BSStorage &) const = 0;
    virtual bool Deserialize(const BSStorage &) = 0;
};

class BSIAudioEffectVisitorBase {
public:
    virtual BSContainer::ForEachResult operator()(const BSIAudioEffectParameters *) const = 0;
};

// Passes the effects of a chain to a functor.
template <class Functor>
class BSIAudioEffectVisitor : public BSIAudioEffectVisitorBase {
public:
    BSIAudioEffectVisitor(const Functor &aFunctor) : rFunctor(aFunctor) {}
    virtual BSContainer::ForEachResult operator()(const BSIAudioEffectParameters *apParameters) const { return rFunctor(apParameters); }

private:
    const Functor &rFunctor;
};

class BSIAudioEffectChain {
public:
    virtual ~BSIAudioEffectChain();
    virtual unsigned int QEffectCount() const = 0;
    virtual const char * GetDebugID() const = 0;

    template <class Functor>
    void ForEachEffect(const Functor &aFunctor) const {
        ForEachEffectImpl(BSIAudioEffectVisitor<Functor>(aFunctor));
    }

protected:
    virtual void ForEachEffectImpl(const BSIAudioEffectVisitorBase &) const = 0;
};

namespace BSAudioEffects {

class BSAudioEffectTypeVisitorBase {
public:
    virtual BSContainer::ForEachResult operator()(const BSFixedString &, unsigned int) const = 0;
};

class BSOverdriveParams : public BSIAudioEffectParameters {
public:
    BSOverdriveParams() : fInGain(1.0f), fOutGain(1.0f), fLowThresh(0.25f), fHighThresh(0.75f) {}
    virtual ~BSOverdriveParams();
    static unsigned int GetKeyS();
    virtual unsigned int GetKey() const;
    static const BSFixedString & GetNameS();
    virtual const BSFixedString & GetName() const;
    virtual BSIAudioEffectParameters * Clone() const;
    virtual bool IsEqual(const BSIAudioEffectParameters & arOther) const;
    virtual unsigned int QSerializationSize() const;
    virtual bool Serialize(BSStorage & arBuffer) const;
    virtual bool Deserialize(const BSStorage & arBuffer);
    static const float fInGainMinC;
    static const float fInGainMaxC;
    static const float fOutGainMinC;
    static const float fOutGainMaxC;
    static const float fLowThreshMinC;
    static const float fLowThreshMaxC;
    static const float fHighThreshMinC;
    static const float fHighThreshMaxC;
    float fInGain;  // 0x8
    float fOutGain;  // 0xc
    float fLowThresh;  // 0x10
    float fHighThresh;  // 0x14
};

class BSStateVariableFilterParams : public BSIAudioEffectParameters {
public:
    enum FILTER_MODE {
        FM_HIGHPASS,
        FM_LOWPASS,
        FM_BANDPASS,
        FM_NOTCH,
        FILTER_MODE_COUNT,
    };
    BSStateVariableFilterParams() : fCenterFreq(1000.0f), fQValue(1.0f), eFilterMode(FM_HIGHPASS) {}
    virtual ~BSStateVariableFilterParams();
    static const char * GetFilterModeName(BSAudioEffects::BSStateVariableFilterParams::FILTER_MODE aeMode);
    static float CalculateMaxCenterFreq(float afSampleRate, float afQValue);
    static unsigned int GetKeyS();
    virtual unsigned int GetKey() const;
    static const BSFixedString & GetNameS();
    virtual const BSFixedString & GetName() const;
    virtual BSIAudioEffectParameters * Clone() const;
    virtual bool IsEqual(const BSIAudioEffectParameters & arOther) const;
    virtual unsigned int QSerializationSize() const;
    virtual bool Serialize(BSStorage & arBuffer) const;
    virtual bool Deserialize(const BSStorage & arBuffer);
    static const float fCenterFreqMinC;
    static const float fCenterFreqMaxC;
    static const float fQValueMinC;
    static const float fQValueMaxC;
    float fCenterFreq;  // 0x8
    float fQValue;  // 0xc
    BSAudioEffects::BSStateVariableFilterParams::FILTER_MODE eFilterMode;  // 0x10
};

class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    BSDelayEffectParams();
    virtual ~BSDelayEffectParams();
    static unsigned int GetKeyS();
    virtual unsigned int GetKey() const;
    static const BSFixedString & GetNameS();
    virtual const BSFixedString & GetName() const;
    virtual BSIAudioEffectParameters * Clone() const;
    virtual bool IsEqual(const BSIAudioEffectParameters & arOther) const;
    virtual unsigned int QSerializationSize() const;
    virtual bool Serialize(BSStorage & arBuffer) const;
    virtual bool Deserialize(const BSStorage & arBuffer);
    static const unsigned int MaxDelayMSC;
    float WetPct;  // 0x8
    float FeedbackPct;  // 0xc
    unsigned int DelayMS;  // 0x10
};

}  // namespace BSAudioEffects
