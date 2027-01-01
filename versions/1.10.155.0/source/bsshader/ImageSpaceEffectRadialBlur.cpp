#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectradialblur.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
extern SettingT<INISettingCollection> bDoRadialBlur;

SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);

ImageSpaceEffectRadialBlur::ImageSpaceEffectRadialBlur() {
    pTextures.SetSize(2);
}

bool ImageSpaceEffectRadialBlur::UpdateParams(ImageSpaceEffectParam *) {
    ImageSpaceManager *blur = ImageSpaceManager::pInstance;
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase());
    float fcentery = blur->QModParameterDataFloat(10);
    float fdownstart = blur->QModParameterDataFloat(11);
    float fcenterx = blur->QModParameterDataFloat(12);
    pparam->SetPixelConstant(0, blur->QModParameterDataFloat(6), blur->QModParameterDataFloat(7), blur->QModParameterDataFloat(8),
        blur->QModParameterDataFloat(9));
    pparam->SetPixelConstant(1, fdownstart, fcenterx, fcentery, BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio());
    return true;
}

bool ImageSpaceEffectRadialBlur::IsActive() const {
    if (!bDisable && ImageSpaceManager::pInstance->QModParameterDataFloat(6) > 0.0f && bDoRadialBlur.uValue.b)
        return true;
    return false;
}
