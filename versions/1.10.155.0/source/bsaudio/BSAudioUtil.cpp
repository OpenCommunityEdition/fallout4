#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsaudio/bsisoundoutputmodel.h"

extern const float fDecibelsPerMillibelC;
extern const float SliderTranslationLogInvC;

BSISoundOutputModel::~BSISoundOutputModel() {}

BSISoundOutputModel::BSIAttenuationCharacteristics::~BSIAttenuationCharacteristics() {}

namespace BSAudioUtil {

unsigned int SecondsToMilliseconds(float afSeconds) {
    return static_cast<int>(afSeconds * 1000.0f);
}

unsigned short ClampFadeTimeMS(unsigned int auiMilliseconds) {
    return static_cast<unsigned short>(auiMilliseconds > 0xFFFF ? 0xFFFF : auiMilliseconds);
}

float MillibelsToDecibels(const unsigned short &ausrMillibels) {
    return static_cast<float>(ausrMillibels) * fDecibelsPerMillibelC;
}

unsigned short DecibelsToMillibels(float afDecibels) {
    return static_cast<unsigned short>(static_cast<__int64>(afDecibels * 100.0f));
}

unsigned short ClampAttenDecibels(float afdBAttenuation) {
    if (static_cast<unsigned short>(static_cast<__int64>(afdBAttenuation * 100.0f)) > 10000)
        return 10000;
    return static_cast<unsigned short>(static_cast<__int64>(afdBAttenuation * 100.0f));
}

float DecibelsToAmplitudeRatio(float afDecibels) {
    return powf(10.0f, afDecibels * 0.05f);
}

float AmplitudeRatioToDecibels(float afVolume) {
    if (afVolume != 0.0f)
        return log10f(afVolume) * 20.0f;
    return -FLT_MAX;
}

float AudioSliderToVolume(float aSliderValue) {
    return (powf(10.0f, aSliderValue) - 1.0f) * 0.11111111f;
}

float AudioVolumeToSlider(float aVolume) {
    return logf(aVolume * 9.0f + 1.0f) * SliderTranslationLogInvC;
}

}  // namespace BSAudioUtil
