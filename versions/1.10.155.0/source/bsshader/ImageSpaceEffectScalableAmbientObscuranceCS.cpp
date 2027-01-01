#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectscalableambientobscurancecs.h"

SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);

void ImageSpaceEffectScalableAmbientObscuranceCS::Init() {
    UseAsync = false;
}

void ImageSpaceEffectScalableAmbientObscuranceCS::ToggleSAO() {
    bool toggled = !AOEnabled;
    AOEnabled = toggled;
    bIsActive = DepthBufferRendering || toggled ? true : toggled;
}
