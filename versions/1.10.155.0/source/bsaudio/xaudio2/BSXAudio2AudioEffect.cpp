#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/xaudio2/bsxaudio2audioeffect.h"
#include "bsaudio/xaudio2/bsxaudio2audioeffect.local.h"
#include "bssystem/bsfixedstring.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xapo.h"
#include "sdk/directx/include/xapobase.h"

namespace { extern BSCXAPOCache<BSOverdrive_XAPO, 16> BSOverdrive_XAPOCache; }
namespace { extern BSCXAPOCache<BSStateVariableFilter_XAPO, 16> BSStateVariableFilter_XAPOCache; }
namespace { extern BSCXAPOCache<BSDelayEffect_XAPO, 8> BSDelayEffect_XAPOCache; }
extern XAPO_REGISTRATION_PROPERTIES BSOverdrive_XAPO_RegPropC;
extern XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC;

namespace {

BSOverdrive_XAPO::BSOverdrive_XAPO() : BSCXAPOWrapper(&BSOverdrive_XAPO_RegPropC), uiChannelCount(0), fInputGain(1.0f), fOutputGain(1.0f),
                                   fLowThreshold(0.25f), fHighThreshold(0.75f), fInverseThresholdDelta(2.0f), fThresholdRatio(3.0f) {}

BSOverdrive_XAPO::~BSOverdrive_XAPO() {}

unsigned int BSOverdrive_XAPO::GetKey() const {
    return BSAudioEffects::BSOverdriveParams::GetKeyS();
}

const BSFixedString &BSOverdrive_XAPO::GetName() const {
    return BSAudioEffects::BSOverdriveParams::GetNameS();
}

void BSOverdrive_XAPO::ResetState() {}

long BSOverdrive_XAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *apInputParams,
                                      unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *apOutputParams) {
    if (auiInputParamCount != 0 && apInputParams)
        uiChannelCount = apInputParams->pFormat->nChannels;
    else
        uiChannelCount = 0;
    return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}

BSStateVariableFilter_XAPO::~BSStateVariableFilter_XAPO() {}

unsigned int BSStateVariableFilter_XAPO::GetKey() const {
    return BSAudioEffects::BSStateVariableFilterParams::GetKeyS();
}

const BSFixedString &BSStateVariableFilter_XAPO::GetName() const {
    return BSAudioEffects::BSStateVariableFilterParams::GetNameS();
}

void BSStateVariableFilter_XAPO::ResetState() {
    fLowpassDelayA[0] = 0.0f;
    fLowpassDelayA[1] = 0.0f;
    fLowpassDelayA[2] = 0.0f;
    fLowpassDelayA[3] = 0.0f;
    fLowpassDelayA[4] = 0.0f;
    fLowpassDelayA[5] = 0.0f;
    fLowpassDelayA[6] = 0.0f;
    fLowpassDelayA[7] = 0.0f;
    fBandpassDelayA[0] = 0.0f;
    fBandpassDelayA[1] = 0.0f;
    fBandpassDelayA[2] = 0.0f;
    fBandpassDelayA[3] = 0.0f;
    fBandpassDelayA[4] = 0.0f;
    fBandpassDelayA[5] = 0.0f;
    fBandpassDelayA[6] = 0.0f;
    fBandpassDelayA[7] = 0.0f;
}

void BSStateVariableFilter_XAPO::SetFrequencyControl(float afCenterFreq, float afSampleRate) {
    fFrequencyControl = sinf(afCenterFreq * 3.1415927f / afSampleRate) * 2.0f;
}

BSDelayEffect_XAPO::BSDelayEffect_XAPO() : BSCXAPOWrapper(&BSDelayEffect_XAPO_RegPropC), pBufEnd(DelayBuf), pBufCur(DelayBuf),
                                       WetPct(0.0f), FeedbackPct(0.0f), DelayMS(0), ChannelCount(0) {
    memset(DelayBuf, 0, 38400);
}

BSDelayEffect_XAPO::~BSDelayEffect_XAPO() {}

unsigned int BSDelayEffect_XAPO::GetKey() const {
    return BSAudioEffects::BSDelayEffectParams::GetKeyS();
}

const BSFixedString &BSDelayEffect_XAPO::GetName() const {
    return BSAudioEffects::BSDelayEffectParams::GetNameS();
}

void BSDelayEffect_XAPO::ResetState() {
    memset(DelayBuf, 0, 38400);
    pBufCur = DelayBuf;
    ChannelCount = 0;
}

BSCXAPOCache<BSOverdrive_XAPO, 16> BSOverdrive_XAPOCache;

BSCXAPOWrapper *GetBSOverdrive_XAPOInstance() {
    return reinterpret_cast<BSCXAPOWrapper *>(BSOverdrive_XAPOCache.QFreeObject());
}

BSCXAPOCache<BSStateVariableFilter_XAPO, 16> BSStateVariableFilter_XAPOCache;

BSCXAPOWrapper *GetBSStateVariableFilter_XAPOInstance() {
    return reinterpret_cast<BSCXAPOWrapper *>(BSStateVariableFilter_XAPOCache.QFreeObject());
}

BSCXAPOCache<BSDelayEffect_XAPO, 8> BSDelayEffect_XAPOCache;

BSCXAPOWrapper *GetBSDelayEffect_XAPOInstance() {
    return reinterpret_cast<BSCXAPOWrapper *>(BSDelayEffect_XAPOCache.QFreeObject());
}

}  // namespace
