#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectscalableambientobscurancecs.h"

SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);

void ImageSpaceEffectScalableAmbientObscuranceCS::Init() {
    UseAsync = false;
}
