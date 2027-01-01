#include "bscore/bsassert.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/shaders/bsbloodsplattershader.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSBloodSplatterShader.cpp"

void BSBloodSplatterShader::RestoreGeometry(BSRenderPass *apRenderPass) {}

unsigned int BSBloodSplatterShader::GetTechniqueID(unsigned int auiPass) {
    BSASSERT(307, auiPass < 2, "BSBloodSplatterShader: bad technique ID");
    return auiPass;
}

unsigned int BSBloodSplatterShader::GetTechniqueCount() {
    return 2;
}
