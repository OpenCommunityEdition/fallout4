#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectfullscreencolor.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

ImageSpaceEffectFullScreenColor::ImageSpaceEffectFullScreenColor() {
    bIsActive = false;
}

bool ImageSpaceEffectFullScreenColor::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    pTextures.QBase()[1]->SetFilterMode(BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase())->SetPixelConstant(0, FullScreenColorA[0], FullScreenColorA[1],
        FullScreenColorA[2], FullScreenColorA[3]);
    return true;
}

void ImageSpaceEffectFullScreenColor::ReturnTextures() {}
