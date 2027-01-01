#include "scaleform/gfx/gfx_drawtext.local.h"
#include "scaleform/src/gfx/gfx_drawtext.h"

namespace Scaleform { namespace GFx {

void DrawTextManager::ClearBeginDisplayInvokedFlag() {
    pImpl->RTFlags &= ~0x1;
}

Render::Text::Allocator *DrawTextManager::GetTextAllocator() {
    return pImpl->pTextAllocator;
}

Render::ContextImpl::Context &DrawTextManager::GetRenderContext() {
    return pImpl->RenderContext;
}

}}  // namespace Scaleform::GFx
