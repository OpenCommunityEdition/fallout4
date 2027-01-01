#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bseffectshader.h"

SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);

BSEffectShader::~BSEffectShader() {
    pInstance = 0;
}
