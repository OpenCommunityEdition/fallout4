#include <d3d11.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/win32/bsscaleformrenderer_win32.local.h"
#include "scaleform/render/d3d1x/d3d1x_texture.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/renderer2d.h"

#undef BS_FILE
#define BS_FILE "Win32\\BSScaleformRenderer_Win32.cpp"
namespace BSGraphics { void CheckCurrentThread(); }
namespace BSGraphics { extern Renderer gRenderer; }

namespace {

BSScaleformTextureManager::BSScaleformTextureManager(ID3D11Device *pdevice, ID3D11DeviceContext *pcontext, void *renderThreadId,
                                                     Scaleform::Render::ThreadCommandQueue *pcommandQueue) :
                                                     Scaleform::Render::D3D1x::TextureManager(pdevice, pcontext, renderThreadId,
                                                     pcommandQueue, 0) {}

Scaleform::Render::MappedTextureBase *BSScaleformTextureManager::mapTexture(Scaleform::Render::Texture *p, unsigned int mipLevel,
                                                                            unsigned int levelCount) {
    BSGraphics::gRenderer.Lock();
    Scaleform::Render::MappedTextureBase *pMapTexture = Scaleform::Render::TextureManager::mapTexture(p, mipLevel, levelCount);
    BSGraphics::gRenderer.Unlock();
    return pMapTexture;
}

void BSScaleformTextureManager::unmapTexture(Scaleform::Render::Texture *ptexture, bool applyUpdate) {
    BSGraphics::gRenderer.Lock();
    Scaleform::Render::TextureManager::unmapTexture(ptexture, applyUpdate);
    BSGraphics::gRenderer.Unlock();
}

}  // namespace

BSScaleformRenderer::~BSScaleformRenderer() {
    ClearRenderTargets();
    spRenderConfig = 0;
    spRenderer = 0;
    spTextureManager = 0;
}

void BSScaleformRenderer::BeginFrame() {
    AutoMemContext memContext(MC_UI_SCALEFORM_RENDERER, true, BS_FILE, 100);
    spRenderConfig->BeginFrame();
}

void BSScaleformRenderer::EndFrame() {
    spRenderer->GetContextNotify()->EndFrameContextNotify();
    spRenderConfig->EndFrame();
}

void BSScaleformRenderer::EndScene() {
    BSGraphics::CheckCurrentThread();
    spRenderConfig->EndScene();
    BSGraphics::gRenderer.ResetState();
}

bool BSScaleformRenderer::DisplayMovie(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> &arDisplayHandle,
                                       bool abRenderMenu) {
    AutoMemContext memContext(MC_UI_SCALEFORM_RENDERER, true, BS_FILE, 134);
    BSGraphics::CheckCurrentThread();
    bool bNextCapture = arDisplayHandle.NextCapture(spRenderer->GetContextNotify());
    if (bNextCapture && abRenderMenu)
        spRenderer->Display(static_cast<Scaleform::Render::TreeRoot *>(arDisplayHandle.Scaleform::Render::ContextImpl::RTHandle::GetRenderEntry()));
    return bNextCapture;
}

void BSScaleformRenderer::NewDevice() {
    Initialize();
}

void BSScaleformRenderer::SetContext() {}
