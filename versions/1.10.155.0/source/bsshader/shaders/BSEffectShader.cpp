#include "bsmain/xinisetting.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bseffectshader.h"

SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);

BSEffectShader::BSEffectShader() : BSShader("Effect") {
    iShaderType = 0;
    pInstance = this;
}

BSEffectShader::~BSEffectShader() {
    pInstance = 0;
}

void BSEffectShader::Shutdown() {}

unsigned int BSEffectShader::GetBonesVertexConstant() const {
    return 2;
}

void BSEffectShader::SetBloodParams(float afFalloffThreshold, float afAlphaToRGBScale) {
    fFalloffThreshold = afFalloffThreshold;
    fAlphaToRGBScale = afAlphaToRGBScale;
}
