#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectupsampledynamicresolution.h"
#include "bsshader/imagespaceshaderparam.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
extern MEM_CONTEXT etMemContextS;

ImageSpaceEffectUpsampleDynamicResolution::ImageSpaceEffectUpsampleDynamicResolution() {
    bUseDynamicResolution = false;
    bIsActive = true;
}

bool ImageSpaceEffectUpsampleDynamicResolution::UpdateParams(ImageSpaceEffectParam *) {
    static_cast<ImageSpaceShaderParam *>(*pEffectParamList.QBase())->SetPixelConstant(0,
        BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(), BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio(),
        static_cast<float>(static_cast<unsigned int>(BSGraphics::gRenderTargetManager.QRenderTargetRenderingWidth(1)) - 1) / BSGraphics::gRenderTargetManager.QRenderTargetTextureWidth(1), static_cast<float>(static_cast<unsigned int>(BSGraphics::gRenderTargetManager.QRenderTargetRenderingHeight(1)) - 1) / BSGraphics::gRenderTargetManager.QRenderTargetTextureHeight(1));
    return true;
}

void ImageSpaceEffectUpsampleDynamicResolution::Render(BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
    AutoMemContext memContext(MC_RENDER_IMAGESPACE, true, __FILE__, __LINE__);
    BorrowTextures(apParam);
    ApplyEffectTextures(0);
    UpdateParams(apParam);
    ImageSpaceEffectParam *pBase = *pEffectParamList.QBase();
    SetRenderStates(pBase);
    (*pEffectList.QBase())->Render(apGeometry, pBase);
    RestoreRenderStates(pBase);
    ReturnTextures();
}

bool ImageSpaceEffectUpsampleDynamicResolution::IsActive() const {
    return false;
}
