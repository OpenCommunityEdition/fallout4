#include "bsdevices/xprefsettings.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bsdflightshader.h"

SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);

unsigned int BSDFLightShader::GetShaderDeclFromID(unsigned int auiID) {
    return 0;
}

void BSDFLightShader::SetupMaterial(const BSShaderMaterial *apMaterial) {}

void BSDFLightShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSDFLightShader::GetTechniqueCount() {
    return 0x10000000;
}
