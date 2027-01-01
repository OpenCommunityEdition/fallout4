#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectpipboyscreen.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INISettingCollection> fPAEffectColorB;
extern SettingT<INISettingCollection> fPAEffectColorG;
extern SettingT<INISettingCollection> fPAEffectColorR;
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }

SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
SettingT<INISettingCollection> fPAEffectColorR("fPAEffectColorR:Pipboy", 1.0f);
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);

ImageSpaceEffectPipboyScreen::ImageSpaceEffectPipboyScreen() {}

bool ImageSpaceEffectPipboyScreen::UpdateParams(ImageSpaceEffectParam *) {
    pTextures.GetAt(1)->SetFilterMode(BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase());
    pparam->SetPixelConstant(1, fBurstAmount, fVScanState, fVHoldAmount, fBrightness);
    pparam->SetPixelConstant(2, fFlickerAmount, fScanlineFrequency, 0.0f, 0.0f);
    int uidest = (*pTextures.QBase())->GetRenderTarget();
    pparam->SetPixelConstant(0, 1.0f / BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(uidest),
        1.0f / BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(uidest), 0.0f, 0.0f);
    if (bPowerArmorPipboy)
        pparam->SetPixelConstant(3, fPAEffectColorR.uValue.f, fPAEffectColorG.uValue.f, fPAEffectColorB.uValue.f, 0.0f);
    else
        pparam->SetPixelConstant(3, fPipboyEffectColorR.uValue.f, fPipboyEffectColorG.uValue.f, fPipboyEffectColorB.uValue.f, 0.0f);
    return true;
}

void ImageSpaceEffectPipboyScreen::ReturnTextures() {}
