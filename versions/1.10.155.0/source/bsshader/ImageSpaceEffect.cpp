#include "bscore/bsassert.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

#undef BS_FILE
#define BS_FILE "ImageSpaceEffect.cpp"

ImageSpaceEffect::ImageSpaceEffect() : bIsActive(false), bParamsChanged(true), bIsComputeShader(false), iNbOutput(1),
    bUseDynamicResolution(true) {
}

void ImageSpaceEffect::Dispatch(ImageSpaceEffectParam *apImageSpaceEffectParam, bool abValue, unsigned int auiValue,
                                ImageSpaceEffect::EffectDesc *apEffectDesc) {
    BSASSERT(291, false, "Only BSImagespaceComputeShaders should call dispatch.");
}

void ImageSpaceEffect::SetEffectCount(int aiCount) {
    pEffectList.SetSize(aiCount);
    pEffectParamList.SetSize(aiCount);
    pEffectInputs.SetSize(aiCount);
    pEffectOutput.SetSize(aiCount);
}
