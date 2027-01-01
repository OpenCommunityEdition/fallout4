#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142af0920
// `dynamic initializer for 'NiQuatTransform::INVALID_ROTATE''   niquattransform.cpp:25
namespace f4m_142af0930 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float DAT_142c4b1f4;
extern "C" unsigned char NiQuatTransform_INVALID_ROTATE[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_INVALID_ROTATE()
{
    float value = DAT_142c4b1f4;
    NiQuaternion_ctor(NiQuatTransform_INVALID_ROTATE, value, value, value, value);
}
}   // namespace f4m_142af0930
