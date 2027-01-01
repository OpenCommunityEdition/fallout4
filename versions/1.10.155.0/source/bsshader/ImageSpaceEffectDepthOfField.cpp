#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectdepthoffield.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);

ImageSpaceEffectDepthOfField::ImageSpaceEffectDepthOfField() {
    UseFog = false;
    pTextures.SetSize(6);
    pEffectOn.SetSize(5);
    DoStandard();
}

bool ImageSpaceEffectDepthOfField::DoDepth() const {
    return ImageSpaceManager::pInstance->QModParameterDataFloat(13) > 0.0f;
}
