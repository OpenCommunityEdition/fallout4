#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bslightingshader.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

BSLightingShader::~BSLightingShader() {
    pInstance = 0;
}

void BSLightingShader::Shutdown() {}

void BSLightingShader::IncrementFrameID() {
    ++uiFrameID;
}

unsigned int BSLightingShader::FindLoadedTechniqueID(unsigned int auiID) {
    return auiID;
}

void BSLightingShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSLightingShader::GetBonesVertexConstant() const {
    return 2;
}

void BSLightingShader::MaterialSetupEnvironmentMappingTexture(NiTexture *apTexture, const BSLightingShaderMaterialBase *apShaderMat) {
    MaterialSetupTexture(4, apTexture, apShaderMat, true);
}

unsigned int BSLightingShader::GetTechniqueCount() {
    return 0x540000;
}
