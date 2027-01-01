#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <smmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x141a0f6d0
// hkbInternal::luaL_checknumber   vm-aux.cpp:342
namespace f4m_141a0f6e0 {
float hkbInternal_hksi_lua_tonumber(void* self, int index);
int hkbInternal_hksi_lua_isnumber(void* self, int index);
void hkbInternal_luaL_typerror(void* self, int index, const char* name);

float hkbInternal_luaL_checknumber(void* self, int index)
{
    float value = hkbInternal_hksi_lua_tonumber(self, index);
    if (value == 0.0f)
    {
        if (hkbInternal_hksi_lua_isnumber(self, index) == 0)
            hkbInternal_luaL_typerror(self, index, "number");
    }
    return value;
}
}   // namespace f4m_141a0f6e0
