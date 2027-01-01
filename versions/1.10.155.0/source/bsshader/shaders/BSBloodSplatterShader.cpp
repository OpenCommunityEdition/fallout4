#include "bsshader/bsrenderpass.h"
#include "bsshader/shaders/bsbloodsplattershader.h"

void BSBloodSplatterShader::RestoreGeometry(BSRenderPass *apRenderPass) {}

unsigned int BSBloodSplatterShader::GetTechniqueID(unsigned int auiPass) {
    return auiPass;
}

unsigned int BSBloodSplatterShader::GetTechniqueCount() {
    return 2;
}
