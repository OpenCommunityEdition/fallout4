#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectsunbeams.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }

ImageSpaceEffectSunbeams::ImageSpaceEffectSunbeams() {
    bIsActive = false;
}

bool ImageSpaceEffectSunbeams::UpdateParams(ImageSpaceEffectParam *) {
    pTextures.GetAt(1)->SetFilterMode(BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    float ffar = BSShaderManager::spCamera->GetViewFrustum().m_fNear;
    float ffar_near = BSShaderManager::spCamera->GetViewFrustum().m_fFar;
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(1));
    pparam->SetPixelConstant(1, -100000000.0f, ffar, ffar_near - ffar, ffar_near * ffar);
    int uidest = (*pTextures.QBase())->GetRenderTarget();
    float fnear = BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(uidest);
    float ffarnear = BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(uidest);
    NiPoint2 kInvSize;
    kInvSize.x = 1.0f / fnear;
    kInvSize.y = 1.0f / ffarnear;
    pparam->SetPixelConstant(0, kInvSize.x, kInvSize.y, fnear, ffarnear);
    pparam->SetPixelConstant(2, SunPos.x, SunPos.y, fIntensity, 0.0f);
    pparam->SetPixelConstant(3, GlareColor.r, GlareColor.g, GlareColor.b, 0.0f);
    pTextures.GetAt(3)->SetFilterMode(BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    return true;
}

void ImageSpaceEffectSunbeams::ReturnTextures() {}
