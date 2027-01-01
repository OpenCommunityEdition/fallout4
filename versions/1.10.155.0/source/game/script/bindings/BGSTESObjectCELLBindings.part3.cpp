#include "f4_common.h"


// @f4 0x1413f7d10
// GameScript::`anonymous namespace'::mem_Cell_SetFogPlanes   bgstesobjectcellbindings.cpp:132
namespace f4m_1413f7d20 {
// The lower-bound setter.  src: traced callee
extern "C" void TESObjectCELL_SetDataFogNearPlane(void* a3, float f);

// The upper-bound setter.  src: traced callee
extern "C" void TESObjectCELL_SetDataFogFarPlane(void* a3, float f);

// Stores the ordered pair of the two floats on the object.  src: reasoned name
void GameScript_mem_Cell_SetFogPlanes(void* a1, float a2, void* a3, float a4, float a5)
{
    float lo = a4 < a5 ? a4 : a5;
    float hi = a4 > a5 ? a4 : a5;

    TESObjectCELL_SetDataFogNearPlane(a3, lo);
    TESObjectCELL_SetDataFogFarPlane(a3, hi);
}
}   // namespace f4m_1413f7d20
