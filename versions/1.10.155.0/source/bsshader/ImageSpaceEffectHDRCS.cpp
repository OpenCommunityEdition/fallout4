#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffecthdrcs.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

extern SettingT<INISettingCollection> bHDRinCS;

ImageSpaceEffectHDRCS::ImageSpaceEffectHDRCS() {
    pTextures.SetSize(3);
    bIsActive = bHDRinCS.Bool();
}
