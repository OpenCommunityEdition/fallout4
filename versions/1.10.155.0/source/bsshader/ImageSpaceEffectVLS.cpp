#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectvls.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

ImageSpaceEffectVLSLight::ImageSpaceEffectVLSLight() : pLight(0) {
    pTextures.SetSize(10);
    bIsActive = true;
}

void ImageSpaceEffectVLSLight::SetNewFrame() {
    bNewFrame = true;
}

#ifdef BETAVERSION
const char *ImageSpaceEffectVLSLight::GetEffectName() {
    return "ImageSpaceEffectVLSLight";
}
#endif

ImageSpaceEffectVLS::ImageSpaceEffectVLS() {
    pTextures.SetSize(3);
}

#ifdef BETAVERSION
const char *ImageSpaceEffectVLS::GetEffectName() {
    return "ImageSpaceEffectVLS";
}
#endif

bool ImageSpaceEffectVLS::SetEnabled(bool abEnabled) {
    bool bEnable2 = bEnable;
    bEnable = abEnabled;
    return bEnable2;
}

bool ImageSpaceEffectVLS::IsActive() const {
    return bEnable;
}
