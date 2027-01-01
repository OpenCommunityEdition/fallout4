#include "bsshader/bsshader.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bsutilityshader.h"

BSUtilityShader::BSUtilityShader() : BSShader("Utility") {
    iShaderType = 1;
    pInstance = this;
}

BSUtilityShader::~BSUtilityShader() {
    pInstance = 0;
}

unsigned int BSUtilityShader::GetShaderDeclFromID(unsigned int auiID) {
    return auiID & 0x7F;
}

void BSUtilityShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSUtilityShader::GetBonesVertexConstant() const {
    return 10;
}

unsigned int BSUtilityShader::GetTechniqueCount() {
    return 0xFFFFFFFF;
}
