#include "bscore/bsassert.h"
#include "bsshader/shaders/bsskyshader.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSSkyShader.cpp"

BSSkyShader::~BSSkyShader() {
    pInstance = 0;
}

unsigned int BSSkyShader::GetTechniqueCount() {
    return 9;
}

unsigned int BSSkyShader::GetTechniqueID(unsigned int auiPass) {
    BSASSERT(500, auiPass <= 9, "BSSkyShader: bad technique ID");
    return auiPass;
}
