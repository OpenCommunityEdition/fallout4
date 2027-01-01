#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectmotionblur.h"

extern SettingT<INIPrefSettingCollection> bMBEnable;

SettingT<INIPrefSettingCollection> bMBEnable("bMBEnable:Imagespace", true);

ImageSpaceEffectMotionBlur::ImageSpaceEffectMotionBlur() {
    bIsActive = true;
    fThreshold = 70.0f;
}

bool ImageSpaceEffectMotionBlur::IsActive() const {
    return bMBEnable.Bool() && bIsActive;
}
