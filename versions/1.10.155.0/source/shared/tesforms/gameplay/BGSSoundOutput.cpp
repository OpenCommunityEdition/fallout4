#include <string.h>
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsassert.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

extern const float fAbsoluteMaxDistC;
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\BGSSoundOutput.cpp"

BGSSoundOutput::DynamicAttenuationCharacteristics::DynamicAttenuationCharacteristics() {
    Data.fFadeOutStart = 700.0f;
    Data.fFadeOutEnd = 4000.0f;
    Data.fFadeInStart = 0.0f;
    Data.fFadeInEnd = 0.0f;
    BSmemcpy(Data.ucFadeInCurveA, 4, ucDefaultFadeInAS, 4);
    BSmemcpy(Data.ucFadeOutCurveA, 4, ucDefaultFadeOutAS, 4);
}

BGSSoundOutput::~BGSSoundOutput() {
    BGSSoundOutput::ClearData();
}

namespace {

void SetupDoubleFade(BGSSoundOutput::DynamicAttenuationCharacteristics::DataType &arNewData, float afMin, float afMax,
    unsigned char aucFadeIn, unsigned char aucFadeOut) {
    float frange = 2.0f;
    float fhalfway = afMax - afMin;
    if (fhalfway <= frange)
        fhalfway = frange;
    fhalfway *= 0.5f;
    arNewData.fFadeInStart = afMin;
    arNewData.fFadeInEnd = fhalfway + afMin;
    arNewData.fFadeOutStart = fhalfway + afMin;
    arNewData.fFadeOutEnd = afMax;
    arNewData.ucFadeInCurveA[0] = 0;
    arNewData.ucFadeInCurveA[1] = aucFadeIn >> 1;
    arNewData.ucFadeInCurveA[2] = aucFadeIn;
    arNewData.ucFadeInCurveA[3] = aucFadeIn + static_cast<unsigned char>((100 - aucFadeIn) / 2);
    arNewData.ucFadeOutCurveA[0] = 100 - static_cast<unsigned char>((100 - aucFadeOut) / 2);
    arNewData.ucFadeOutCurveA[1] = aucFadeOut;
    arNewData.ucFadeOutCurveA[2] = aucFadeOut >> 1;
    arNewData.ucFadeOutCurveA[3] = 0;
}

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

bool BGSSoundOutput::DoGetUsesHRTF() const {
    return eMode == USES_HRTF;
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

bool BGSSoundOutput::DoGetUseDoppler() const {
    return ((uiFlags >> 2) & 1) != 0;
}

bool BGSSoundOutput::DoGetUseSoSDelay() const {
    return ((uiFlags >> 3) & 1) != 0;
}

const BSISoundOutputModel::BSIAttenuationCharacteristics *BGSSoundOutput::DoGetAttenuation() const {
    BSASSERT(445, !DoGetAttenuatesWithDistance() || pAttenuation,
        "Sound output model is flagged as attenuating but has no attenuation data.");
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
