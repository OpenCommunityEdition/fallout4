#include "bsshader/bsshadermanager.h"
#include "bsshader/shaders/bsbloodsplattershaderproperty.h"

int BSBloodSplatterShaderProperty::QShader() const {
    return 9;
}

void BSBloodSplatterShaderProperty::LoadTexture(unsigned int auiIndex, const char *apFilename) {
    BSShaderManager::GetTexture(apFilename, true, spTexture[auiIndex], false, false, false);
}
