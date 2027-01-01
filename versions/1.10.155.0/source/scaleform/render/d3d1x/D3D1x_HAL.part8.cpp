#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <d3d11.h>

// @f4 0x14214f0d0
// Scaleform::Render::D3D1x::RenderSync::ReleaseFence   d3d1x_sync.h:267
namespace f4m_14214f0e0 {
extern "C" void Scaleform_RefCountImpl_Release(void* pFence);

struct FenceWrapper
{
    uint8_t pad0[0x8];
    volatile int refCount;
    uint8_t padc[0x4];
    void* pNext;
    void* pPrev;
};

struct RenderSync
{
    uint8_t pad0[0xb8];
    void* pDeviceContext;
    uint8_t padc0[0x8];
    FenceWrapper* pNextEndFrameFence;

    void D3D1x_RenderSync_ReleaseFence(uint64_t handle);
};

void RenderSync::D3D1x_RenderSync_ReleaseFence(uint64_t handle)
{
    if (handle != 0)
    {
        Scaleform_RefCountImpl_Release((FenceWrapper*)handle);
        if (((FenceWrapper*)handle)->refCount == 1)
        {
            ((FenceWrapper*)handle)->pNext = pNextEndFrameFence;
            ((FenceWrapper*)handle)->pPrev = &pDeviceContext;
            pNextEndFrameFence->pPrev = (FenceWrapper*)handle;
            pNextEndFrameFence = (FenceWrapper*)handle;
        }
    }
}
}   // namespace f4m_14214f0e0
