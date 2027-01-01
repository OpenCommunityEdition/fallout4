#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/src/render/render_buffergeneric.h"

namespace Scaleform { namespace Render { namespace RBGenericImpl { bool MatchSize(RenderBufferType, DSSizeMode, const Size<unsigned long> &, const Size<unsigned long> &); } } }

namespace Scaleform { namespace Render { namespace RBGenericImpl {

bool CacheData::Match(const Size<unsigned long> &arSize, DSSizeMode aeDSSizeMode, RenderBufferType aeRenderBufferType,
                      ImageFormat aeImageFormat) const {
    if (pBuffer->GetType() == aeRenderBufferType && Format == aeImageFormat)
        return MatchSize(aeRenderBufferType, aeDSSizeMode, pBuffer->GetBufferSize(), arSize);
    return false;
}

bool RenderBufferManager::Initialize(TextureManager *apTextureManager, ImageFormat aeImageFormat, const Size<unsigned long> &arSize) {
    pTextureManager = apTextureManager;
    DefImageFormat = aeImageFormat;
    RequirePow2 = !apTextureManager->IsNonPow2Supported(aeImageFormat, 1024);
    ReuseLimit = CtorReuseLimit == 0xFFFFFFFFFFFFFFFF ? arSize.Width == 0 &&
        arSize.Height == arSize.Width ? 0 : arSize.Height * arSize.Width << 4 : CtorReuseLimit;
    return true;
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

void RenderTarget::onEvict() {
    pTexture = 0;
    if (pRenderTargetData) {
        delete pRenderTargetData;
        pRenderTargetData = 0;
    }
    RTStatus = RTS_Lost;
    if (RefCount == 0)
        delete this;
}

void DepthStencilBuffer::AddRef() {
    ++RefCount;
}

void DepthStencilBuffer::onEvict() {
    delete this;
}

}}}  // namespace Scaleform::Render::RBGenericImpl
