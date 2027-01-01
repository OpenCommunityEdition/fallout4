#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/renderer2d.h"
#include "scaleform/render/renderer2dimpl.h"

namespace Scaleform { namespace Render {

Renderer2D::~Renderer2D() {
    delete pImpl;
}

ContextImpl::RenderNotify *Renderer2D::GetContextNotify() const {
    return pImpl;
}

HAL *Renderer2D::GetHAL() const {
    return pImpl->GetHAL();
}

MeshCacheConfig *Renderer2D::GetMeshCacheConfig() const {
    return pImpl->GetMeshCacheConfig();
}

GlyphCacheConfig *Renderer2D::GetGlyphCacheConfig() const {
    if (pImpl->GetGlyphCache())
        return pImpl->GetGlyphCache();
    return 0;
}

const ToleranceParams &Renderer2D::GetToleranceParams() const {
    return pImpl->GetToleranceParams();
}

bool Renderer2D::BeginFrame() {
    return pImpl->BeginFrame();
}

void Renderer2D::EndFrame() {
    pImpl->EndFrame();
}

void Renderer2D::FinishFrame() {
    pImpl->FinishFrame();
}

bool Renderer2D::BeginScene() {
    return pImpl->GetHAL()->BeginScene();
}

void Renderer2D::EndScene() {
    pImpl->GetHAL()->EndScene();
}

void Renderer2D::BeginDisplay(Color aColor, const Viewport &arViewport) {
    pImpl->BeginDisplay(aColor, arViewport);
}

void Renderer2D::EndDisplay() {
    pImpl->EndDisplay();
}

void Renderer2D::Display(TreeRoot *hroot) {
    pImpl->Draw(hroot);
}

}}  // namespace Scaleform::Render
