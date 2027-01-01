#include "f4_common.h"
#include <cstring>
#include <string.h>

// @f4 0x1421506a0
// Scaleform::Render::D3D1x::RenderSync::SetFence   d3d1x_sync.h:222
namespace f4m_1421506b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};

void Scaleform_RefCountImpl_AddRef(void*);

void* D3D1x_RenderSync_SetFence(Object* apArg1)
{
    if (apArg1->ma8 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg1->ma8);
    }
    return apArg1->ma8;
}
}   // namespace f4m_1421506b0
