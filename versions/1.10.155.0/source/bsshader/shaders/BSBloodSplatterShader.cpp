#include "bsshader/shaders/bsbloodsplattershader.h"

unsigned int BSBloodSplatterShader::GetTechniqueID(unsigned int auiPass) {
    return auiPass;
}

unsigned int BSBloodSplatterShader::GetTechniqueCount() {
    return 2;
}
