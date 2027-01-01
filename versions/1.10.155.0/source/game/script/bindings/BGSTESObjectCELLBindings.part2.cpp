#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include <new>

// @f4 0x1413f85c0
// `GameScript::BindTESObjectCELLToScript'::`6'::mem_Cell_SetFogPower::Cell_SetFogPower   bgstesobjectcellbindings.cpp:166
namespace f4m_1413f85d0 {
// Same code as 0x1413f1340 (matched). Original name unknown.

void TESObjectCELL_SetDataFogPower(void* a_target, float a_value);

void f_6_mem_Cell_SetFogPower_Cell_SetFogPower_2(void* a_context, void* a_source, void* a_target, float a_value)
{
	TESObjectCELL_SetDataFogPower(a_target, a_value);
}
}   // namespace f4m_1413f85d0

// @f4 0x1413f85e0
// `GameScript::BindTESObjectCELLToScript'::`7'::mem_Cell_SetPublic::Cell_SetPublic   bgstesobjectcellbindings.cpp:167
namespace f4m_1413f85f0 {
void TESObjectCELL_SetPublic(void*, bool);

void f_7_mem_Cell_SetPublic_Cell_SetPublic_2(void*, void*, void* object, bool value)
{
    TESObjectCELL_SetPublic(object, value);
}
}   // namespace f4m_1413f85f0
