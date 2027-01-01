#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14239d810
// Scaleform::GFx::TimelineDef::Frame::DestroyTags   gfx_characterdef.cpp:43
namespace f4m_14239d820 {
struct Cls_14239d820 {
    void** data;
    uint32_t size;
    uint32_t pad0c;
};

extern "C" void TimelineDef_Frame_DestroyTags(Cls_14239d820* self)
{
    uint32_t i = 0;
    if (self->size > 0) {
        do {
            void* obj = self->data[i];
            void** vtbl = *static_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(obj, nullptr);
            ++i;
        } while (i < self->size);
    }
    self->data = nullptr;
    self->size = 0;
}
}   // namespace f4m_14239d820

// @f4 0x14239d880
// Scaleform::GFx::CharacterDef::Display   gfx_characterdef.cpp:34
namespace f4m_14239d890 {
// Does nothing (an empty override or callback).
void GFx_CharacterDef_Display()
{
}
}   // namespace f4m_14239d890

// @f4 0x142b31a30
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b31a40 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31a40()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31a40
