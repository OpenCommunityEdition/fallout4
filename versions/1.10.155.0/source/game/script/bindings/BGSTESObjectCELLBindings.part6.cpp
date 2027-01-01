#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include <new>

// @f4 0x1413f7b80
// GameScript::`anonymous namespace'::mem_Cell_GetActorOwner   bgstesobjectcellbindings.cpp:43
namespace f4m_1413f7b90 {
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

Form* TESObjectCELL_GetOwner(void* key);

// GameScript_mem_Cell_GetActorOwner: looks up a form by its third argument and returns it only when its type is 0x2d.  src: reasoned name (placeholder kept)
Form* GameScript_mem_Cell_GetActorOwner(void* unused1, void* unused2, void* key)
{
    Form* result = 0;
    Form* form = TESObjectCELL_GetOwner(key);
    if (form && form->formType == 0x2d)
        result = form;
    return result;
}
}   // namespace f4m_1413f7b90

// @f4 0x1413f7bb0
// GameScript::`anonymous namespace'::mem_Cell_GetFactionOwner   bgstesobjectcellbindings.cpp:60
namespace f4m_1413f7bc0 {
struct Form_1413f7bc0
{
    char pad00[0x1a];
    uint8_t type;
};

Form_1413f7bc0* TESObjectCELL_GetOwner(void* id);

Form_1413f7bc0* GameScript_mem_Cell_GetFactionOwner(void* a, void* b, void* id)
{
    Form_1413f7bc0* result = 0;
    Form_1413f7bc0* form = TESObjectCELL_GetOwner(id);
    if (form && form->type == 0xe)
        result = form;
    return result;
}
}   // namespace f4m_1413f7bc0

// @f4 0x1413f7c70
// GameScript::`anonymous namespace'::mem_Cell_SetFogColor   bgstesobjectcellbindings.cpp:111
namespace f4m_1413f7c80 {
extern "C" void TESObjectCELL_SetDataFogNear(void* self, uint32_t color);
extern "C" void TESObjectCELL_SetDataFogFar(void* self, uint32_t color);

static inline uint8_t ClampComponent_1413f7c80(uint32_t value)
{
    return (uint8_t)(value > 255u ? 255u : value);
}

// src: PC_PDB_2019 0x1413f7c80
void GameScript_mem_Cell_SetFogColor(void* apVM, uint32_t auiStackID, void* apSelf,
                   uint32_t arg1, uint32_t arg2, uint32_t arg3,
                   uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    uint32_t firstColor = (uint32_t)ClampComponent_1413f7c80(arg2) * 0x100;
    firstColor |= (uint32_t)ClampComponent_1413f7c80(arg3) * 0x10000;
    firstColor |= ClampComponent_1413f7c80(arg1);
    TESObjectCELL_SetDataFogNear(apSelf, firstColor);

    uint32_t secondColor = (uint32_t)ClampComponent_1413f7c80(arg5) * 0x100;
    secondColor |= (uint32_t)ClampComponent_1413f7c80(arg6) * 0x10000;
    secondColor |= ClampComponent_1413f7c80(arg4);
    return TESObjectCELL_SetDataFogFar(apSelf, secondColor);
}
}   // namespace f4m_1413f7c80
