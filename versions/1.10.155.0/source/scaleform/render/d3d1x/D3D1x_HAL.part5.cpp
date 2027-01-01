#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214d1a0
// Scaleform::Render::D3D1x::HAL::GetRenderSync   d3d1x_hal.h:190
namespace f4m_14214d1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x388c8];
    unsigned char m388c8; // +0x388c8
};


void* D3D1x_HAL_GetRenderSync(Object* apArg1)
{
    return &apArg1->m388c8;
}
}   // namespace f4m_14214d1b0

// @f4 0x14214d2d0
// Scaleform::Render::D3D1x::HAL::GetTextureManager   d3d1x_hal.h:176
namespace f4m_14214d2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x389b8];
    void* m389b8; // +0x389b8
};


void* D3D1x_HAL_GetTextureManager(Object* apArg1)
{
    return apArg1->m389b8;
}
}   // namespace f4m_14214d2e0

// @f4 0x14214d2e0
// Scaleform::Render::D3D1x::HALInitParams::GetTextureManager   d3d1x_hal.h:58
namespace f4m_14214d2f0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* D3D1x_HALInitParams_GetTextureManager();
};

void* Unk142596440::D3D1x_HALInitParams_GetTextureManager() {
    return unk18;
}
}   // namespace f4m_14214d2f0
