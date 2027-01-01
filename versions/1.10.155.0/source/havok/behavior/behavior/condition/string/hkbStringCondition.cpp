#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5f80
// hkbStringCondition::isTrue   hkbstringcondition.cpp:18
namespace f4m_141ef5f90 {
extern void* hkbStringCondition_m_evaluationFunction;
extern uint8_t hkbStringCondition_m_defaultReturnValue;

struct Object_141ef5f90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint8_t hkbStringCondition_isTrue(Object_141ef5f90* object)
{
    void* fn = hkbStringCondition_m_evaluationFunction;
    if (fn == 0)
        return hkbStringCondition_m_defaultReturnValue;
    uint64_t arg = object->field10 & ~(uint64_t)1;
    return ((uint8_t (*)(uint64_t))fn)(arg);
}
}   // namespace f4m_141ef5f90
