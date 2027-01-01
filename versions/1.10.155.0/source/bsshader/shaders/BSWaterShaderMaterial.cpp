#include "bscore/memorymanager.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bswatershadermaterial.h"

void BSWaterShaderMaterial::CreateDefault() {
    if (!pWaterDefault) {
        BSWaterShaderMaterial kWaterShaderMaterial;
        pWaterDefault = static_cast<BSWaterShaderMaterial *>(BSMaterialManager::QInstance().RegisterMaterial(&kWaterShaderMaterial, false,
            false));
    }
}

void BSWaterShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pWaterDefault);
    pWaterDefault = 0;
}

BSShaderMaterial *BSWaterShaderMaterial::Create() const {
    return new BSWaterShaderMaterial;
}

BSShaderMaterial *BSWaterShaderMaterial::GetDefault() const {
    return pWaterDefault;
}

unsigned int BSWaterShaderMaterial::GetType() const {
    return 3;
}
