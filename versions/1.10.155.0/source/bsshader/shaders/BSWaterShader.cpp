#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bswatershader.h"

SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);

BSWaterShader::~BSWaterShader() {
    pInstance = 0;
}

void BSWaterShader::Shutdown() {}
