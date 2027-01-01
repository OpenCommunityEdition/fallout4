#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectblur.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

ImageSpaceEffectBlur::ImageSpaceEffectBlur() {
    pTextures.SetSize(4);
    iRadius = -1;
    bBrightPass = false;
    bHDRPass = true;
    bComputeShader = false;
}
