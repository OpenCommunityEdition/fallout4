#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a50b0
// hkUFloat8::operator=   hkbasetypes.cpp:75
namespace f4m_1416a50c0 {
extern "C" void hkUFloat8_op_assign(void* self, float* value);

void hkUFloat8_op_assign_2(void* self, double* value)
{
    float v;
    v = static_cast<float>(value[0]);
    hkUFloat8_op_assign(self, &v);
}
}   // namespace f4m_1416a50c0
