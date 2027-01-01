#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

extern const float fAbsoluteMaxDistC;

BGSSoundOutput::~BGSSoundOutput() {
    BGSSoundOutput::ClearData();
}

namespace {

void SetupFadeOutOnly(BGSSoundOutput::DynamicAttenuationCharacteristics::DataType &arNewData, float afMin, float afMax,
                      unsigned char aucFadeOut1, unsigned char aucFadeOut2, unsigned char aucFadeOut3, unsigned char aucFadeOut4) {
    arNewData.fFadeOutStart = afMin;
    arNewData.fFadeOutEnd = afMax;
    arNewData.fFadeInStart = 0.0f;
    arNewData.fFadeInEnd = 0.0f;
    arNewData.ucFadeInCurveA[0] = 0;
    arNewData.ucFadeInCurveA[1] = 0;
    arNewData.ucFadeInCurveA[2] = 0;
    arNewData.ucFadeInCurveA[3] = 0;
    arNewData.ucFadeOutCurveA[1] = aucFadeOut2;
    arNewData.ucFadeOutCurveA[0] = aucFadeOut1;
    arNewData.ucFadeOutCurveA[2] = aucFadeOut3;
    arNewData.ucFadeOutCurveA[3] = aucFadeOut4;
}

}  // namespace

float BGSSoundOutput::DynamicAttenuationCharacteristics::GetMaxDistance() const {
    if (Data.ucFadeOutCurveA[3] == 0)
        return Data.fFadeOutEnd;
    return fAbsoluteMaxDistC;
}

bool BGSSoundOutput::DoGetHasSpeakerBias() const {
    return eMode == USES_SPEAKER_BIAS;
}

unsigned int BGSSoundOutput::DoGetSupportedInputChannels() const {
    return 2;
}

bool BGSSoundOutput::DoGetAttenuatesWithDistance() const {
    return (uiFlags & 1) != 0;
}

const BSISoundOutputModel::BSIAttenuationCharacteristics *BGSSoundOutput::DoGetAttenuation() const {
    return pAttenuation;
}

float BGSSoundOutput::DoGetReverbSendLevel() const {
    return static_cast<float>(QReverbSendLevel()) * 0.01f;
}

unsigned short BGSSoundOutput::DoGetStaticAttenuation() const {
    return uiStaticAttenuation;
}

const char *BGSSoundOutput::DoGetDebugID() const {
    return GetFormEditorID();
}

bool BGSSoundOutput::DoGetTryPlayThroughController() const {
    return (uiFlags & 0x20) ? true : false;
}

const BSIAudioEffectChain *BGSSoundOutput::DoGetEffectChain() const {
    if (pEffectChain)
        return pEffectChain;
    return 0;
}
