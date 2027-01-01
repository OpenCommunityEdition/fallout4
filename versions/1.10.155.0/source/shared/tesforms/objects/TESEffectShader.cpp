#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/teseffectshader.h"

extern const float NI_TWO_PI;

SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);

TESEffectShader::~TESEffectShader() {}

EffectShaderData *TESEffectShader::GetData() {
    return &Data;
}

void TESEffectShader::InitializeData() {}

EffectShaderData::EffectShaderData() {}

void EffectShaderData::Initialize() {}

float TESEffectShader::CalculateEdgeEffectPulse(float afTime) const {
    return sinf(NI_TWO_PI * afTime * Data.fEdgeAlphaPulseFrequency) * Data.fEdgeAlphaPulseAmplitude;
}

float TESEffectShader::CalculateFillEffectPulse(float afTime) const {
    return sinf(NI_TWO_PI * afTime * Data.fFillAlphaPulseFrequency) * Data.fFillAlphaPulseAmplitude;
}

float TESEffectShader::GetFullEffectTime() const {
    if (Data.fEdgeAlphaFullTime + Data.fEdgeAlphaFadeInTime + Data.fEdgeAlphaFadeOutTime <= Data.fFillAlphaFullTime + Data.fFillAlphaFadeInTime + Data.fFillAlphaFadeOutTime)
        return Data.fFillAlphaFullTime + Data.fFillAlphaFadeInTime + Data.fFillAlphaFadeOutTime;
    return Data.fEdgeAlphaFullTime + Data.fEdgeAlphaFadeInTime + Data.fEdgeAlphaFadeOutTime;
}

float TESEffectShader::GetFadeInTime() const {
    if (Data.fEdgeAlphaFullTime + Data.fEdgeAlphaFadeInTime <= Data.fFillAlphaFullTime + Data.fFillAlphaFadeInTime)
        return Data.fFillAlphaFullTime + Data.fFillAlphaFadeInTime;
    return Data.fEdgeAlphaFullTime + Data.fEdgeAlphaFadeInTime;
}
