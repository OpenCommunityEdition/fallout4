#include <math.h>
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
extern SettingT<INISettingCollection> bHDRinCS;

SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);

ImageSpaceEffectHDR::ImageSpaceEffectHDR() {
    pTextures.SetSize(3);
    bIsActive = !bHDRinCS.Bool();
}

void ImageSpaceEffectHDR::ClearAdaptedLight() {
    if (spAdaptedLight.QIsRenderTarget())
        spAdaptedLight.ClearTexture();
    bClearAdaptedLight = false;
}

bool ImageSpaceEffectHDR::UpdateParams(ImageSpaceEffectParam *) {
    if (bEditor) {
        if (spAdaptedLight.QIsRenderTarget())
            spAdaptedLight.ClearTexture();
        bClearAdaptedLight = false;
    }
    float ftintg = ImageSpaceManager::pInstance->QCinematicParameterDataFloat(0);
    float fautoexposuremax = ImageSpaceManager::pInstance->QCinematicParameterDataFloat(1);
    float fmiddlegray = ImageSpaceManager::pInstance->QCinematicParameterDataFloat(2);
    float ftintb = ImageSpaceManager::pInstance->QTintParameterDataFloat(0);
    float ffadeb = ImageSpaceManager::pInstance->QTintParameterDataFloat(1);
    float fadaptspeed = ImageSpaceManager::pInstance->QTintParameterDataFloat(2);
    float fTonemapE = ImageSpaceManager::pInstance->QTintParameterDataFloat(3);
    float fcontrast = ImageSpaceManager::pInstance->QModParameterDataFloat(0);
    float fbrightness = ImageSpaceManager::pInstance->QModParameterDataFloat(1);
    float ftinta = ImageSpaceManager::pInstance->QModParameterDataFloat(2);
    float ffadea = ImageSpaceManager::pInstance->QModParameterDataFloat(3);
    float timer = ImageSpaceManager::pInstance->QHDRParameterDataFloat(1);
    float ftintr = ImageSpaceManager::pInstance->QHDRParameterDataFloat(4);
    float fautoexposuremin = ImageSpaceManager::pInstance->QHDRParameterDataFloat(5);
    float fsaturation = ImageSpaceManager::pInstance->QHDRParameterDataFloat(8);
    if (timer > 1.0f)
        timer = 0.02f;
    ImageSpaceEffectParam *pass;
    if (fcontrast > 0.0f) {
        pass = pEffectParamList.GetAt(3);
        static_cast<ImageSpaceShaderParam *>(pass)->SetPixelConstant(4, fbrightness, ftinta, ffadea, fcontrast);
    } else {
        pass = pEffectParamList.GetAt(2);
    }
    static_cast<ImageSpaceShaderParam *>(pass)->SetPixelConstant(0, ftintr, fautoexposuremin, fsaturation, timer);
    static_cast<ImageSpaceShaderParam *>(pass)->SetPixelConstant(1, ftintg, 0.0f, fmiddlegray, fautoexposuremax);
    static_cast<ImageSpaceShaderParam *>(pass)->SetPixelConstant(2, ffadeb, fadaptspeed, fTonemapE, ftintb);
    static_cast<ImageSpaceShaderParam *>(pass)->SetPixelConstant(3, BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
        BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio(), 1.0f / BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
        1.0f / BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio());
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(8));
    float frameTime = BSShaderManager::GetTimer(BSShaderManager::TIMER_MODE_DELTA);
    pparam->SetBlurClearMode();
    float fraction = 1.0f - powf(1.0f - ImageSpaceManager::pInstance->QHDRParameterDataFloat(0) * 0.01f, frameTime * 30.0f);
    pparam->SetPixelConstant(1, 0.0f, 0.0f, fraction, fraction);
    return true;
}
