#include "f4_common.h"
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413d5040
// GameScript::`anonymous namespace'::st_Math_DegreesToRadians   bgsmathbindings.cpp:94
namespace f4m_1413d5050 {
extern const float DEG_TO_RAD;

float GameScript_st_Math_DegreesToRadians(void*, void*, void*, float value)
{
    return DEG_TO_RAD * value;
}
}   // namespace f4m_1413d5050
