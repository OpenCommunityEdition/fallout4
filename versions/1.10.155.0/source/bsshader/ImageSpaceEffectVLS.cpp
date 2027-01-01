#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectvls.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

ImageSpaceEffectVLSLight::ImageSpaceEffectVLSLight() {
    spNoiseLUT = 0;
    pLight = 0;
    pTextures.SetSize(10);
    bIsActive = true;
}

void ImageSpaceEffectVLSLight::SetNewFrame() {
    bNewFrame = true;
}

ImageSpaceEffectVLS::ImageSpaceEffectVLS() {
    pTextures.SetSize(3);
}

bool ImageSpaceEffectVLS::SetEnabled(bool abEnabled) {
    bool bEnable2 = bEnable;
    bEnable = abEnabled;
    return bEnable2;
}

bool ImageSpaceEffectVLS::IsActive() const {
    return bEnable;
}
