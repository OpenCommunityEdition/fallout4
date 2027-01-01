#include "scaleform/render/render_context.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/renderer2dimpl.h"

namespace Scaleform { namespace Render {

MeshCacheConfig *Renderer2DImpl::GetMeshCacheConfig() const {
    MeshCache &kMeshCache = pHal->GetMeshCache();
    if (&kMeshCache)
        return &kMeshCache;
    return 0;
}

bool Renderer2DImpl::BeginFrame() {
    pMeshKeyManager->ProcessKillList();
    if (pGlyphCache)
        pGlyphCache->OnBeginFrame();
    return pHal->BeginFrame();
}

void Renderer2DImpl::EndFrame() {
    pHal->EndFrame();
    EndFrameContextNotify();
    if (pGlyphCache)
        pGlyphCache->OnEndFrame();
}

void Renderer2DImpl::FinishFrame() {
    pHal->FinishFrame();
}

void Renderer2DImpl::EndDisplay() {
    pHal->EndDisplay();
    MPool.MemorySqueeze(MatrixPoolImpl::MatrixPool::Squeeze_Incremental);
}

void Renderer2DImpl::SetGlyphCacheParam(const GlyphCacheParams &arGlyphCacheParams) {
    mGlyphCacheParam = arGlyphCacheParams;
    if (pHal->IsInitialized())
        pGlyphCache->Initialize(pHal, &FillManager);
}

void Renderer2DImpl::EntryDestroy(ContextImpl::Entry *apEntry) {
    if (apEntry->GetRenderData()) {
        delete apEntry->GetRenderData();
        apEntry->SetRenderData(0);
    }
}

void Renderer2DImpl::EntryFlush(ContextImpl::Entry *apEntry) {
    EntryDestroy(apEntry);
}

void Renderer2DImpl::OnHALEvent(HALNotifyType aeHALNotifyType) {
    switch (aeHALNotifyType) {
    case HAL_Initialize:
        pGlyphCache->Initialize(pHal, &FillManager);
        break;
    case HAL_RestoreAfterReset:
        pGlyphCache->Initialize(pHal, &FillManager);
        break;
    case HAL_PrepareForReset:
        pGlyphCache->Destroy();
        break;
    case HAL_Shutdown:
        ReleaseAllContextData();
        pMeshKeyManager->DestroyAllKeys();
        pGlyphCache->Destroy();
        break;
    }
}

}}  // namespace Scaleform::Render
