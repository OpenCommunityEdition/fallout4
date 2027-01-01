#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectrefraction.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

ImageSpaceEffectRefraction::ImageSpaceEffectRefraction() {}

bool ImageSpaceEffectRefraction::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase())->SetPixelConstant(0,
        ImageSpaceManager::pInstance->GetRefractionTint().r, ImageSpaceManager::pInstance->GetRefractionTint().g,
        ImageSpaceManager::pInstance->GetRefractionTint().b, ImageSpaceManager::pInstance->GetRefractionTint().a);
    return true;
}
