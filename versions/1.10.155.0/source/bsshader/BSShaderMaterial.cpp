#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"

void BSShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pDefault);
    pDefault = 0;
}

BSShaderMaterial::~BSShaderMaterial() {}

BSShaderMaterial *BSShaderMaterial::GetDefault() const {
    return pDefault;
}

bool BSShaderMaterial::DoIsCopy(const BSShaderMaterial *apShaderMaterial) const {
    return true;
}
