#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectblur.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }

ImageSpaceEffectBlur::ImageSpaceEffectBlur() {
    pTextures.SetSize(4);
    iRadius = -1;
    bBrightPass = false;
    bHDRPass = true;
    bComputeShader = false;
}

ImageSpaceEffectFullScreenBlur::ImageSpaceEffectFullScreenBlur() {
    pTextures.SetSize(4);
    kCamDir = NiPoint3::UNIT_ALL;
}

bool ImageSpaceEffectFullScreenBlur::UpdateParams(ImageSpaceEffectParam *) {
    int iwidth;
    int iheight;
    pTextures.GetAt(1)->GetDimensions(iwidth, iheight);
    float fradius = iwidth;
    float fheight = iheight;
    ImageSpaceEffectParam *pImageSpaceEffectParam = *pEffectParamList.QBase();
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetBlurClearMode();
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(1, 1.0f / fradius, 1.0f / fheight, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(0,
        BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(), BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio(),
        2.0f / (iwidth * BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio()),
        2.0f / (iheight * BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio()));
    (*pTextures.QBase())->GetDimensions(iwidth, iheight);
    fradius = iwidth;
    fheight = iheight;
    pImageSpaceEffectParam = pEffectParamList.GetAt(8);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetBlurClearMode();
    float fblur = ImageSpaceManager::pInstance->QModParameterDataFloat(4);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(1, 1.0f / fradius, 1.0f / fheight,
        fblur < 1.0f ? fblur : 1.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(0,
        1.0f / BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
        1.0f / BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio(), 0.0f, 0.0f);
    ImageSpaceEffectBlur::fBlurRadius = fblur;
    return false;
}

bool ImageSpaceEffectFullScreenBlur::IsActive() const {
    if (!bDisable) {
        if (ImageSpaceManager::pInstance->QModParameterDataFloat(4) > 0.0f)
            return true;
    }
    return false;
}

void ImageSpaceEffectFullScreenBlur::CheckCamera(NiCamera *apCam) {
    if (!apCam) {
        bMoving = false;
        kCamDir = NiPoint3::UNIT_ALL;
        return;
    }
    NiPoint3 kcurrentCamLoc = apCam->GetWorldLocation();
    NiPoint3 kcamDirDiff;
    apCam->GetWorldRotate().GetCol(0, kcamDirDiff);
    NiPoint3 kcurrentCamDir = kcurrentCamLoc - kCamLoc;
    NiPoint3 kcamLocDiff = kcamDirDiff - kCamDir;
    NiPoint3 kLocDelta(kcurrentCamDir.x / kCamLoc.x, kcurrentCamDir.y / kCamLoc.y, kcurrentCamDir.z / kCamLoc.z);
    NiPoint3 kDirDelta(kcamLocDiff.x / kCamDir.x, kcamLocDiff.y / kCamDir.y, kcamLocDiff.z / kCamDir.z);
    bMoving = kLocDelta.x > 0.01f || kLocDelta.y > 0.01f || kLocDelta.z > 0.01f || kDirDelta.x > 0.01f || kDirDelta.y > 0.01f
        || kDirDelta.z > 0.01f ? true : false;
    kCamLoc = kcurrentCamLoc;
    kCamDir = kcamDirDiff;
}
