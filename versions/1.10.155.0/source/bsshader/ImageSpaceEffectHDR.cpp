#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

extern SettingT<INISettingCollection> bHDRinCS;

SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);

ImageSpaceEffectHDR::ImageSpaceEffectHDR() {
    pTextures.SetSize(3);
    bIsActive = !bHDRinCS.Bool();
}
