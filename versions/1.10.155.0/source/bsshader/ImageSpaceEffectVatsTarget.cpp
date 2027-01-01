#include <math.h>
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

extern SettingT<INISettingCollection> fVatsEffectScanlineFrequency;
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }

SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);

ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget() {}

bool ImageSpaceEffectVatsTarget::UpdateParams(ImageSpaceEffectParam *) {
    pTextures.GetAt(1)->SetFilterMode(BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase());
    int uidest = (*pTextures.QBase())->GetRenderTarget();
    float ftexelSizeY = 1.0f;
    unsigned int h = BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(uidest);
    unsigned int w = BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(uidest);
    float ftexelSizeX = ftexelSizeY / h;
    float invW = ftexelSizeY / w;
    pparam->SetPixelConstant(0, invW, ftexelSizeX, 0.0f, 0.0f);
    NiColor *color = UseOverrideColor ? &OverrideColor_Linearized : &VatsEffectColor_Linearized;
    ImageSpaceShaderParam *stage = static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase());
    stage->SetPixelConstant(1, fBurstAmount, fVScanState, fBrightness, fVatsEffectScanlineFrequency.uValue.f);
    stage->SetPixelConstant(2, color->r, color->g, color->b, ftexelSizeY);
    return true;
}

void ImageSpaceEffectVatsTarget::SetVatsEffectColor(const NiColor &arColor) {
    NiColor linear;
    linear.r = powf(arColor.r, 2.2f);
    linear.g = powf(arColor.g, 2.2f);
    linear.b = powf(arColor.b, 2.2f);
    VatsEffectColor_Linearized = linear;
}

void ImageSpaceEffectVatsTarget::ClearOverrideColor() {
    UseOverrideColor = false;
}

void ImageSpaceEffectVatsTarget::ReturnTextures() {}
