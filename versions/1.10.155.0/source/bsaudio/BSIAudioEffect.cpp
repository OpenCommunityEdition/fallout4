#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsiaudioeffect.local.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsmemstorage.h"
#include "bssystem/bsstorage.h"

extern const char *pFilterNameA[4];
extern const char *pNone;
namespace BSAudioEffects { extern BSFixedString sBSOverdriveParamsNameC; }
namespace BSAudioEffects { extern BSFixedString sBSStateVariableFilterParamsNameC; }
namespace BSAudioEffects { extern BSFixedString sBSDelayEffectParamsNameC; }

BSIAudioEffectParameters::~BSIAudioEffectParameters() {}

BSIAudioEffectChain::~BSIAudioEffectChain() {}

namespace {

BSTArray<EffectIDData *, BSTArrayHeapAllocator> EffectIDA;

}  // namespace

namespace BSAudioEffects {

BSFixedString sBSOverdriveParamsNameC("BSOverdrive");

const BSFixedString &BSOverdriveParams::GetName() const {
    return sBSOverdriveParamsNameC;
}

const BSFixedString &BSOverdriveParams::GetNameS() {
    return sBSOverdriveParamsNameC;
}

BSOverdriveParams::~BSOverdriveParams() {}

}  // namespace BSAudioEffects

bool BSAudioEffects::BSOverdriveParams::IsEqual(const BSIAudioEffectParameters &arOther) const {
    bool bequal = arOther.GetKey() == GetKey();
    if (bequal)
        bequal = fInGain == static_cast<const BSOverdriveParams &>(arOther).fInGain
            && fOutGain == static_cast<const BSOverdriveParams &>(arOther).fOutGain
            && fHighThresh == static_cast<const BSOverdriveParams &>(arOther).fHighThresh
            && fLowThresh == static_cast<const BSOverdriveParams &>(arOther).fLowThresh;
    return bequal;
}

unsigned int BSAudioEffects::BSOverdriveParams::QSerializationSize() const {
    BSCounterStorage sizeCounter;
    const_cast<BSOverdriveParams *>(this)->Serialize(sizeCounter);
    return sizeCounter.GetPosition();
}

namespace BSAudioEffects {

BSFixedString sBSStateVariableFilterParamsNameC("BSStateVariableFilter");

const BSFixedString &BSStateVariableFilterParams::GetName() const {
    return sBSStateVariableFilterParamsNameC;
}

const BSFixedString &BSStateVariableFilterParams::GetNameS() {
    return sBSStateVariableFilterParamsNameC;
}

const char *BSStateVariableFilterParams::GetFilterModeName(BSStateVariableFilterParams::FILTER_MODE aeMode) {
    if (aeMode < FILTER_MODE_COUNT)
        return pFilterNameA[aeMode];
    return pNone;
}

float BSStateVariableFilterParams::CalculateMaxCenterFreq(float afSampleRate, float afQValue) {
    return asinf(1.0f - 1.0f / (afQValue * 2.0f)) * (afSampleRate * 0.31830987f);
}

BSStateVariableFilterParams::~BSStateVariableFilterParams() {}

}  // namespace BSAudioEffects

bool BSAudioEffects::BSStateVariableFilterParams::IsEqual(const BSIAudioEffectParameters &arOther) const {
    bool bequal = arOther.GetKey() == GetKey();
    if (bequal)
        bequal = fCenterFreq == static_cast<const BSStateVariableFilterParams &>(arOther).fCenterFreq
            && fQValue == static_cast<const BSStateVariableFilterParams &>(arOther).fQValue
            && eFilterMode == static_cast<const BSStateVariableFilterParams &>(arOther).eFilterMode;
    return bequal;
}

unsigned int BSAudioEffects::BSStateVariableFilterParams::QSerializationSize() const {
    BSCounterStorage sizeCounter;
    const_cast<BSStateVariableFilterParams *>(this)->Serialize(sizeCounter);
    return sizeCounter.GetPosition();
}

namespace BSAudioEffects {

BSFixedString sBSDelayEffectParamsNameC("BSDelayEffect");

const BSFixedString &BSDelayEffectParams::GetName() const {
    return sBSDelayEffectParamsNameC;
}

const BSFixedString &BSDelayEffectParams::GetNameS() {
    return sBSDelayEffectParamsNameC;
}

BSDelayEffectParams::BSDelayEffectParams() : WetPct(0.0f), FeedbackPct(0.0f), DelayMS(0) {}

BSDelayEffectParams::~BSDelayEffectParams() {}

}  // namespace BSAudioEffects

bool BSAudioEffects::BSDelayEffectParams::IsEqual(const BSIAudioEffectParameters &arOther) const {
    unsigned int otherKey = arOther.GetKey();
    bool equal = otherKey == const_cast<BSDelayEffectParams *>(this)->GetKey();
    if (equal)
        equal = WetPct == static_cast<const BSDelayEffectParams &>(arOther).WetPct
            && FeedbackPct == static_cast<const BSDelayEffectParams &>(arOther).FeedbackPct
            && DelayMS == static_cast<const BSDelayEffectParams &>(arOther).DelayMS;
    return equal;
}

unsigned int BSAudioEffects::BSDelayEffectParams::QSerializationSize() const {
    BSCounterStorage sizeCounter;
    Serialize(sizeCounter);
    return sizeCounter.GetPosition();
}
