#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214d070
// Scaleform::Render::Color::GetRGBAFloat   render_color.h:517
namespace f4m_14214d080 {
extern void Render_Color_GetRGBAFloat(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Render_Color_GetRGBAFloat_2(uint64_t argument1,int64_t argument2)
{
  Render_Color_GetRGBAFloat((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument2 + 4), (uint64_t)(argument2 + 8), (uint64_t)(argument2 + 0xc));
  return;
}
}   // namespace f4m_14214d080

// @f4 0x14214d100
// Scaleform::Render::HAL::GetRQCacheInterface   render_hal.h:617
namespace f4m_14214d110 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void* Render_HAL_GetRQCacheInterface(Object* apArg1)
{
    return &apArg1->mb0;
}
}   // namespace f4m_14214d110

// @f4 0x14214d110
// Scaleform::Render::HAL::GetRQProcessor   render_hal.h:618
namespace f4m_14214d120 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* Render_HAL_GetRQProcessor(Object* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace f4m_14214d120

// @f4 0x14214d190
// Scaleform::Render::HAL::GetRenderBufferManager   render_hal.h:348
namespace f4m_14214d1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};


void* Render_HAL_GetRenderBufferManager(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace f4m_14214d1a0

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

// @f4 0x14214d1b0
// Scaleform::Render::HAL::GetRenderSync   render_hal.h:622
namespace f4m_14214d1c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_HAL_GetRenderSync();
};

int BGSActionData::Render_HAL_GetRenderSync() {
    return 0;
}
}   // namespace f4m_14214d1c0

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
