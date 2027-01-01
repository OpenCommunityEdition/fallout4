#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/xprefsettings.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bsdflightshader.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);

BSDFLightShader::~BSDFLightShader() {
    pInstance = 0;
}

unsigned int BSDFLightShader::GetShaderDeclFromID(unsigned int auiID) {
    return 0;
}

void BSDFLightShader::SetupMaterial(const BSShaderMaterial *apMaterial) {}

void BSDFLightShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSDFLightShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSDFLight");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Dir");
    if (auiTechniqueID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Pointomni");
}

unsigned int BSDFLightShader::GetTechniqueCount() {
    return 0x10000000;
}
