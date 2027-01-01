#include "bscore/memorymanager.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bseffectshadermaterial.h"

void BSEffectShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pEffectDefault);
    pEffectDefault = 0;
}

BSShaderMaterial *BSEffectShaderMaterial::Create() const {
    return new BSEffectShaderMaterial;
}

BSShaderMaterial *BSEffectShaderMaterial::GetDefault() const {
    return pEffectDefault;
}

unsigned int BSEffectShaderMaterial::GetType() const {
    return 1;
}
