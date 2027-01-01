#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectwaterdisplacement.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

NiColorA ImageSpaceEffectWaterDisplacement::TransMatrixRowOne = NiColorA::BLACK;
NiColorA ImageSpaceEffectWaterDisplacement::TransMatrixRowTwo = NiColorA::BLACK;

ImageSpaceEffectWaterDisplacement::ImageSpaceEffectWaterDisplacement() {
    pTextures.SetSize(2);
    pInstance = this;
    fTime = fLastTime = 0.0f;
    fTimeBetweenRipples = 0.1f;
    fTimeFromLastRipple = 0.1f;
    fTimeBetweenSimulations = 1.0f;
    fTimeFromLastSimulation = 0.0f;
    fBlendAmount = 0.0f;
    RainVariables.r = 0.1f;
    RainVariables.g = 0.6f;
    RainVariables.b = 0.985f;
    RainVariables.a = 0.01f;
    WadingVariables.r = 0.4f;
    WadingVariables.g = 0.6f;
    WadingVariables.b = 0.985f;
    WadingVariables.a = 0.05f;
    spPartialScreenTriShape = 0;
}
