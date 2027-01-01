#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectvatstarget.h"

SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);

void ImageSpaceEffectVatsTarget::ClearOverrideColor() {
    UseOverrideColor = false;
}

void ImageSpaceEffectVatsTarget::ReturnTextures() {}
