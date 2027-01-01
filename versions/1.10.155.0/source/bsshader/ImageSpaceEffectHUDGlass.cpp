#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffecthudglass.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

extern float fDownSample1024[16];
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace { extern float fSrcHeight; }
namespace { extern float fSrcWidth; }

namespace {

SettingT<INISettingCollection> bDoHUDQuads("bDoHUDQuads:Display", true);
SettingT<INISettingCollection> bDoHUDQuadsMerge("bDoHUDQuadsMerge:Display", true);
SettingT<INISettingCollection> fHUDQuadsOffset("fHUDQuadsOffset:Display", 10.0f);

}  // namespace

void ImageSpaceEffectHUDGlass::Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *) {
    SetEffectCount(8);
    pTextures.SetSize(4);
    SetupHelper(apManager, 0, 157, 0, 1, -1);
    ImageSpaceShaderParam *pdownparam = SetupHelper(apManager, 1, 102, 2, 0, -1);
    SetupHelper(apManager, 2, 158, 3, 2, -1);
    SetupHelper(apManager, 3, 159, 2, 3, -1);
    SetupHelper(apManager, 4, 156, 1, 0, 2);
    SetupHelper(apManager, 5, 72, 0, 1, -1);
    SetupHelper(apManager, 7, 206, 0, -1, -1);
    pdownparam->SetPixelConstant(2, fDownSample1024, 64);
}

bool ImageSpaceEffectHUDGlass::UpdateParams(ImageSpaceEffectParam *) {
    float fOne = 1.0f;
    float fZero = 0.0f;
    int iwidth;
    int iheight;
    pTextures.GetAt(1)->GetDimensions(iwidth, iheight);
    fSrcWidth = fOne / iwidth;
    fSrcHeight = fOne / iheight;
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(1));
    pparam->SetPixelConstant(1, fSrcWidth, fSrcHeight, fZero, fZero);
    pparam->SetPixelConstant(0, BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
        BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio(),
        2.0f / (iwidth * BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio()),
        2.0f / (iheight * BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio()));
    pTextures.GetAt(2)->GetDimensions(iwidth, iheight);
    float fWidth = iwidth;
    float fHeight = iheight;
    static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(3))->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(2))->SetPixelConstant(0, fOne / fWidth, fOne / fHeight, fZero, fZero);
    return false;
}

void ImageSpaceEffectHUDGlass::KillSDM() {}
