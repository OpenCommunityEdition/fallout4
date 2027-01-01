#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsaudio/bsiaudioeffect.h"
#include "bssystem/bsfixedstring.h"

extern const char *pFilterNameA[4];
extern const char *pNone;
namespace BSAudioEffects { extern BSFixedString sBSOverdriveParamsNameC; }
namespace BSAudioEffects { extern BSFixedString sBSStateVariableFilterParamsNameC; }
namespace BSAudioEffects { extern BSFixedString sBSDelayEffectParamsNameC; }

BSIAudioEffectParameters::~BSIAudioEffectParameters() {}

BSIAudioEffectChain::~BSIAudioEffectChain() {}

namespace BSAudioEffects {

const BSFixedString &BSOverdriveParams::GetName() const {
    return sBSOverdriveParamsNameC;
}

const BSFixedString &BSOverdriveParams::GetNameS() {
    return sBSOverdriveParamsNameC;
}

BSOverdriveParams::~BSOverdriveParams() {}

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

const BSFixedString &BSDelayEffectParams::GetName() const {
    return sBSDelayEffectParamsNameC;
}

const BSFixedString &BSDelayEffectParams::GetNameS() {
    return sBSDelayEffectParamsNameC;
}

BSDelayEffectParams::BSDelayEffectParams() : WetPct(0.0f), FeedbackPct(0.0f), DelayMS(0) {}

BSDelayEffectParams::~BSDelayEffectParams() {}

}  // namespace BSAudioEffects
