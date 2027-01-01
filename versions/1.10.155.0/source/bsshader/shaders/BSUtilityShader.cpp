#include "bsshader/shaders/bsutilityshader.h"

BSUtilityShader::~BSUtilityShader() {
    pInstance = 0;
}

unsigned int BSUtilityShader::GetShaderDeclFromID(unsigned int auiID) {
    return auiID & 0x7F;
}

unsigned int BSUtilityShader::GetTechniqueCount() {
    return 0xFFFFFFFF;
}
