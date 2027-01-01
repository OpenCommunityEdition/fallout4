#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);

ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget() {}

void ImageSpaceEffectVatsTarget::ClearOverrideColor() {
    UseOverrideColor = false;
}

void ImageSpaceEffectVatsTarget::ReturnTextures() {}
