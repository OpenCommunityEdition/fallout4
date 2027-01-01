#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectradialblur.h"
#include "bsshader/imagespacemanager.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
extern MEM_CONTEXT etMemContextS;

void ImageSpaceManager::PrepareEndOfFrameEffects() {
    iLastEffect = EFFECT_NONE;
    iActiveEffectsCount = 0;
    for (int i = 0; i <= 21; ++i) {
        if (pEffectList.QBase()[i] && pEffectList.QBase()[i]->IsActive()) {
            ++iActiveEffectsCount;
            iLastEffect = static_cast<ImageSpaceManager::ImageSpaceEffectEnum>(i);
        }
    }
}

void ImageSpaceManager::RenderEndOfFrameEffects(int aiSourceTarget, int aiDestTarget) {
    RenderEffectRange(0, 21, aiSourceTarget, aiDestTarget);
}

void ImageSpaceManager::Gamma(int auiSrc, int auiDst, bool abResizeToFullResolution) {
    AutoMemContext memContext(MC_RENDER_IMAGESPACE, true, __FILE__, __LINE__);
    pInstance->RenderEffect(pInstance->pEffectList.QBase()[abResizeToFullResolution ? 16 : 14], auiSrc, auiDst, 0);
}

void ImageSpaceManager::SetBaseData(const ImageSpaceBaseData *apBaseData) {
    pBaseData = apBaseData;
}

void ImageSpaceManager::SetLUTData(const ImageSpaceLUTData *apLUTData) {
    if (apLUTData)
        UpdateLUTData(LUTData, *apLUTData);
}

void ImageSpaceManager::SetOverrideBaseData(const ImageSpaceBaseData *apBaseData) {
    pOverRideBaseData = apBaseData;
}

void ImageSpaceManager::SetUnderwaterBaseData(const ImageSpaceBaseData *apBaseData) {
    pUnderwaterBaseData = apBaseData;
}

void ImageSpaceManager::ApplyModifier(const ImageSpaceBaseData &aMult, const ImageSpaceBaseData &aAdd, const ImageSpaceModData &aModData,
                                      float afStrength) {
    kCurrentEOFData.ApplyBaseModifier(aMult, aAdd, afStrength);
    kCurrentEOFData.ApplyModifierData(aModData);
    if (0.0f < aModData.fDataA[13])
        UseBokehDepthOfField = true;
}

void ImageSpaceManager::ApplyModData(const ImageSpaceModData &aModData) {
    kCurrentEOFData.ApplyModifierData(aModData);
}

void ImageSpaceManager::ApplyModDataLimited(const ImageSpaceModData &aModData) {
    kCurrentEOFData.ApplyModifierDataLimited(aModData);
}

void ImageSpaceManager::FinishApplyModifiers() {
    kCurrentEOFData.NormalizeColors();
}

void ImageSpaceManager::GetRadialBlurCenterFromWorldBound(const NiBound &aWorldBound, NiPoint2 &aCenter) {
    float fValue;
    ImageSpaceEffectRadialBlur::GetBoundParams(aWorldBound, aCenter, fValue);
}

const NiPointer<BSTriShape> &ImageSpaceManager::SelectScreenShape(ImageSpaceEffect *apEffect) const {
    if (bEnablePartialRender)
        return spPartialScreenTriShape;
    if (apEffect->UseDynamicResolution() && BSGraphics::gRenderTargetManager.GetUseDynamicResolutionViewportAsDefaultViewport())
        return spDynamicScreenTriShape;
    return spScreenTriShape;
}
