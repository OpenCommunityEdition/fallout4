#include "f4_common.h"
#include <string.h>

// @f4 0x1422e71f0
// SFRenderBufferManager::EndFrame   bsscaleformrenderer.cpp:44
namespace f4m_1422e7200 {
// SFRenderBufferManager owns the Scaleform render buffer manager at offset 0;
// the render-mode flags live at offset 0x20.
struct SFRenderBufferManager {
    uint8_t reserved[0x20];
    uint64_t flags;
};

// Scaleform::Render::RBGenericImpl::RenderBufferManager::EndFrame
void RBGenericImpl_RenderBufferManager_EndFrame(SFRenderBufferManager* self);
// UI::QUseLargeCacheRenderMode
bool UI_QUseLargeCacheRenderMode(const uint32_t* data);

extern uint8_t DAT_143872240;
extern void* DAT_1458d0898;

void SFRenderBufferManager_EndFrame(SFRenderBufferManager* self)
{
    RBGenericImpl_RenderBufferManager_EndFrame(self);

    // Only query the UI instance once it is initialized and present.
    int useLargeCache = DAT_143872240 != 0 && DAT_1458d0898 != nullptr
                     && UI_QUseLargeCacheRenderMode(static_cast<const uint32_t*>(DAT_1458d0898));
    self->flags = static_cast<uint8_t>(useLargeCache) ? 0xFD8000u : 0u;
}
}   // namespace f4m_1422e7200
