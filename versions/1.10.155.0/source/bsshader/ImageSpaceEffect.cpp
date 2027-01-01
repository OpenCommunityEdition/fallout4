#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

void ImageSpaceEffect::Dispatch(ImageSpaceEffectParam *apImageSpaceEffectParam, bool abValue, unsigned int auiValue,
                                ImageSpaceEffect::EffectDesc *apEffectDesc) {}

void ImageSpaceEffect::SetEffectCount(int aiCount) {
    pEffectList.SetSize(aiCount);
    pEffectParamList.SetSize(aiCount);
    pEffectInputs.SetSize(aiCount);
    pEffectOutput.SetSize(aiCount);
}
