#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectblurcs.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

ImageSpaceEffectBlurCS::ImageSpaceEffectBlurCS() : iBlurWidth(0), iBlurHeight(0) {
    pTextures.SetSize(4);
    iRadius = -1;
    bBrightPass = false;
    bHDRPass = true;
}
