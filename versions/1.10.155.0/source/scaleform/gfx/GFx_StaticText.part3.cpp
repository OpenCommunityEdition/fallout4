#include "f4_common.h"


// @f4 0x142301110
// Scaleform::GFx::StaticTextCharacter::SetFilters   gfx_statictext.cpp:438
namespace f4m_142301120 {
// src: PC_PDB_2019 0x142301120 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
extern uint8_t DAT_142ee00a8[];
uint64_t Render_FilterSet_GetFilterCount(uint8_t*);
uint8_t* Render_FilterSet_GetFilter(uint8_t*, uint64_t);
void Scaleform_RefCountNTSImplCore_dtor(uint8_t*);
void Text_TextFilter_LoadFilterDesc(uint8_t*, uint8_t*);
void Text_TextFilter_SetDefaultShadow(uint8_t*);

void GFx_StaticTextCharacter_SetFilters(uint8_t* self, uint8_t* a1)
{
    uint8_t l68[80];
    uint32_t v0;
    uint32_t v1;
    uint64_t v2;
    float t0;
    uint64_t r1;
    uint8_t* r2;
    uint64_t r3;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = DAT_142c48d60;
        *(uint32_t*)((uint8_t*)l68 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)l68) = (uint64_t)DAT_142ee00a8;
        *(uint32_t*)((uint8_t*)l68 + 0x20) = 1;
        *(uint32_t*)((uint8_t*)l68 + 0x24) = 0x42c80000;
        *(uint32_t*)((uint8_t*)l68 + 0x1c) = 0;
        *(uint64_t*)((uint8_t*)l68 + 0x28) = (uint64_t)0x42c80000;
        *(float*)((uint8_t*)l68 + 0x34) = t0;
        *(uint32_t*)((uint8_t*)l68 + 0x30) = 0;
        *(uint32_t*)((uint8_t*)l68 + 0x39) = 0xff0000;
        *(uint8_t*)((uint8_t*)l68 + 0x38) = (uint8_t)0x0;
        *(uint16_t*)((uint8_t*)l68 + 0x3d) = (uint16_t)0x0;
        *(uint8_t*)((uint8_t*)l68 + 0x3f) = (uint8_t)0x0;
        Text_TextFilter_SetDefaultShadow(((uint8_t*)l68));
        r1 = Render_FilterSet_GetFilterCount(a1);
        if (((uint32_t)r1 != 0)) {
            v0 = 0;
            do {
                r2 = Render_FilterSet_GetFilter(a1, (uint64_t)v0);
                Text_TextFilter_LoadFilterDesc(((uint8_t*)l68), r2);
                r3 = Render_FilterSet_GetFilterCount(a1);
                v0 = (v0 + 1);
            } while ((v0 < (uint32_t)r3));
            v1 = v0;
            v2 = r3;
        } else {
            v1 = 0;
            v2 = (uint64_t)0;
        }
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x2a8))(self, ((uint8_t*)l68));
        Scaleform_RefCountNTSImplCore_dtor(((uint8_t*)l68));
    }
}
}   // namespace f4m_142301120

