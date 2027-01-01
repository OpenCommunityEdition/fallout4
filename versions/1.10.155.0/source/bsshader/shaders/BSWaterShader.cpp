#include "bsmain/xinisetting.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bswatershader.h"

SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);

BSWaterShader::BSWaterShader() : BSShader("Water") {
    iShaderType = 10;
    pInstance = this;
}

BSWaterShader::~BSWaterShader() {
    pInstance = 0;
}

void BSWaterShader::Shutdown() {}

void BSWaterShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSWaterShader::GetTechniqueCount() {
    return 0x1A000;
}
