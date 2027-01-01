#include "bsdevices/xprefsettings.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectbokehdepthoffield.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

bool DOFIsActive();

SettingT<INIPrefSettingCollection> bScreenSpaceBokeh("bScreenSpaceBokeh:ImageSpace", true);

ImageSpaceEffectBokehDepthOfField::ImageSpaceEffectBokehDepthOfField() {
    pTextures.SetSize(4);
    pEffectOn.SetSize(5);
}

bool ImageSpaceEffectBokehDepthOfField::IsActive() const {
    return DOFIsActive();
}
