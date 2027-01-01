#include "bsaudio/bsiaudioeffect.h"

extern const char *pFilterNameA[4];
extern const char *pNone;

BSIAudioEffectParameters::~BSIAudioEffectParameters() {}

namespace BSAudioEffects {

BSOverdriveParams::~BSOverdriveParams() {}

const char *BSStateVariableFilterParams::GetFilterModeName(BSStateVariableFilterParams::FILTER_MODE aeMode) {
    if (aeMode < FILTER_MODE_COUNT)
        return pFilterNameA[aeMode];
    return pNone;
}

BSStateVariableFilterParams::~BSStateVariableFilterParams() {}

BSDelayEffectParams::BSDelayEffectParams() : WetPct(0.0f), FeedbackPct(0.0f), DelayMS(0) {}

BSDelayEffectParams::~BSDelayEffectParams() {}

}  // namespace BSAudioEffects
