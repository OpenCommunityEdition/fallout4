#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"

namespace BSGraphics { extern __declspec(thread) Context *pCurContext; }
namespace BSGraphics { extern Context *pDefaultContext; }

SettingT<INISettingCollection> bForceAllRenderTarget("bForceAllRenderTarget:Display", true);

namespace BSGraphics {

RenderTargetManager::~RenderTargetManager() {}

void RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport(bool aUseDynamicResolutionViewport) {
    bUseDynamicResolutionViewportAsDefaultViewport = aUseDynamicResolutionViewport;
}

int RenderTargetManager::QCurrentRenderTarget() const {
    if (pCurContext)
        return pCurContext->ShadowState.CurrentRenderTargetIndex;
    return pDefaultContext->ShadowState.CurrentRenderTargetIndex;
}

int RenderTargetManager::QCurrentDepthStencilTarget() const {
    if (pCurContext)
        return pCurContext->ShadowState.CurrentDepthStencilTargetIndex;
    return pDefaultContext->ShadowState.CurrentDepthStencilTargetIndex;
}

unsigned int RenderTargetManager::QShadowMapArrayDepthStencil() {
    return 6;
}

int RenderTargetManager::QCurrentCubeMapRenderTarget() const {
    if (pCurContext)
        return pCurContext->ShadowState.CurrentCubeMapRenderTargetIndex;
    return pDefaultContext->ShadowState.CurrentCubeMapRenderTargetIndex;
}

bool RenderTargetManager::QIsAcquiredRenderTarget(int aRenderTarget) const {
    return RenderTargetIdA[aRenderTarget] != 0xFFFFFFFF;
}

bool RenderTargetManager::QIsAcquiredDepthStencil(int aDepthStencilTarget) const {
    return DepthStencilTargetIdA[aDepthStencilTarget] != 0xFFFFFFFF;
}

bool RenderTargetManager::QIsAcquiredCubemap(int aCubemapTarget) const {
    return CubeMapRenderTargetIdA[aCubemapTarget] != 0xFFFFFFFF;
}

void RenderTargetManager::DecompressDepthStencilTarget(int aTarget) {}

void RenderTargetManager::ResummarizeHTileDepthStencilTarget(int aTarget) {}

void RenderTargetManager::SyncRenderTarget(int aTarget, unsigned int aSlot) {}

void RenderTargetManager::SyncDepthTarget(int aDepthTarget) {}

unsigned int RenderTargetManager::GetPlatformTargetFromRenderTarget(int aTarget) {
    return RenderTargetIdA[aTarget];
}

unsigned int RenderTargetManager::GetPlatformTargetFromDepthStencilTarget(int aTarget) {
    return DepthStencilTargetIdA[aTarget];
}

}  // namespace BSGraphics
