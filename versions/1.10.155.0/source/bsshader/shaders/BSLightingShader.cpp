#include "bsshader/shaders/bslightingshader.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

void BSLightingShader::Shutdown() {}

void BSLightingShader::MaterialSetupEnvironmentMappingTexture(NiTexture *apTexture, const BSLightingShaderMaterialBase *apShaderMat) {
    MaterialSetupTexture(4, apTexture, apShaderMat, true);
}

unsigned int BSLightingShader::GetTechniqueCount() {
    return 0x540000;
}
