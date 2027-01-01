#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/src/render/render_buffergeneric.h"

namespace Scaleform { namespace Render { namespace RBGenericImpl { bool MatchSize(RenderBufferType, DSSizeMode, const Size<unsigned long> &, const Size<unsigned long> &); } } }

namespace Scaleform { namespace Render { namespace RBGenericImpl {

bool CacheData::Match(const Size<unsigned long> &arSize, DSSizeMode aeDSSizeMode, RenderBufferType aeRenderBufferType,
                      ImageFormat aeImageFormat) const {
    if (pBuffer->GetType() == aeRenderBufferType && Format == aeImageFormat)
        return MatchSize(aeRenderBufferType, aeDSSizeMode, pBuffer->GetBufferSize(), arSize);
    return false;
}

void RenderBufferManager::BeginFrame() {
    evictOverReuseLimit(RBCL_Reuse_LRU);
    evictOverReuseLimit(RBCL_LRU);
}

void RenderBufferManager::Reset() {
    evictAll(RBCL_ThisFrame);
    evictAll(RBCL_PrevFrame);
    evictAll(RBCL_LRU);
    evictAll(RBCL_Reuse_ThisFrame);
    evictAll(RBCL_Reuse_LRU);
}

void RenderTarget::AddRef() {
    ++RefCount;
}

void DepthStencilBuffer::AddRef() {
    ++RefCount;
}

void DepthStencilBuffer::onEvict() {
    delete this;
}

}}}  // namespace Scaleform::Render::RBGenericImpl
