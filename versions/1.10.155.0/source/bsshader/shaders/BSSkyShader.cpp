#include "bsshader/shaders/bsskyshader.h"

BSSkyShader::~BSSkyShader() {
    pInstance = 0;
}

unsigned int BSSkyShader::GetTechniqueCount() {
    return 9;
}

unsigned int BSSkyShader::GetTechniqueID(unsigned int auiPass) {
    return auiPass;
}
