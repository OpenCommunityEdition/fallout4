#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectradialblur.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);

ImageSpaceEffectRadialBlur::ImageSpaceEffectRadialBlur() {
    pTextures.SetSize(2);
}
