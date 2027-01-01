#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1422eb980
// Scaleform::GFx::DrawTextManager::GetFontManager   gfx_drawtext.cpp:945
namespace f4m_1422eb990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* GFx_DrawTextManager_GetFontManager(Object* apArg1)
{
    return apArg1->m18->m20;
}
}   // namespace f4m_1422eb990

// @f4 0x1422eb990
// Scaleform::GFx::DrawTextManager::GetFontManagerStates   gfx_drawtext.cpp:950
namespace f4m_1422eb9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* GFx_DrawTextManager_GetFontManagerStates(Object* apArg1)
{
    return apArg1->m18->m28;
}
}   // namespace f4m_1422eb9a0

// @f4 0x1422ecdf0
// Scaleform::GFx::DrawTextManager::SetDefaultTextParams   gfx_drawtext.cpp:642
namespace f4m_1422ece00 {
struct SourceData_1422ece00
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
};

struct TargetData_1422ece00
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c[0x50 - 0x4c];
    uint8_t unk50[0x58 - 0x50];
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5a;
};

struct Holder_1422ece00
{
    uint8_t unk00[0x18];
    TargetData_1422ece00* target;
};

void Scaleform_String_op_assign(void* dest, const void* src);

void GFx_DrawTextManager_SetDefaultTextParams(Holder_1422ece00* holder, const SourceData_1422ece00* source)
{
    TargetData_1422ece00* target = holder->target;
    target->unk38 = source->unk00;
    target->unk3c = source->unk04;
    target->unk40 = source->unk08;
    target->unk44 = source->unk0c;
    target->unk48 = source->unk10;
    Scaleform_String_op_assign(target->unk50, &source->unk18);
    target->unk58 = source->unk20;
    target->unk59 = source->unk21;
    target->unk5a = source->unk22;
}
}   // namespace f4m_1422ece00
