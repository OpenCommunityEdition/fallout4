#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416eb4c0
// AnimationSpeedInformationTypes::RequestedSpeed::RequestedSpeed   animationspeedinformation.cpp:33
namespace f4m_1416eb4d0 {
struct Integer {
    int value;
};

Integer* AnimationSpeedInformationTypes_RequestedSpeed_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1416eb4d0

// @f4 0x1416eb4d0
// AnimationSpeedInformationTypes::RequestedSpeed::RequestedSpeed   animationspeedinformation.cpp:38
namespace f4m_1416eb4e0 {
struct Object_1416eb4e0
{
    Object_1416eb4e0* AnimationSpeedInformationTypes_RequestedSpeed_ctor_2(float value);

    float value; // 0x00
};

// Constructor.
Object_1416eb4e0* Object_1416eb4e0::AnimationSpeedInformationTypes_RequestedSpeed_ctor_2(float value)
{
    this->value = value;
    return this;
}
}   // namespace f4m_1416eb4e0
