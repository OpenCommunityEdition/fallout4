#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectmap.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

ImageSpaceEffectMap::ImageSpaceEffectMap() {}

bool ImageSpaceEffectMap::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    ImageSpaceEffectParam *pBase = *pEffectParamList.QBase();
    int iValue;
    int iValue2;
    pTextures.QBase()[1]->GetDimensions(iValue, iValue2);
    static_cast<ImageSpaceShaderParam *>(pBase)->SetPixelConstant(0, 1.0f / static_cast<float>(iValue), 1.0f / static_cast<float>(iValue2),
        0.0f, 0.0f);
    return true;
}
