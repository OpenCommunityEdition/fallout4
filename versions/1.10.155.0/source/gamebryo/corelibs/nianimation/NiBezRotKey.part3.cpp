#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c4cc80
// NiBezRotKey::Equal   nibezrotkey.cpp:37
namespace f4m_141c4cc90 {
extern "C" bool NiRotKey_Equal(const float* key0, const float* key1); // NiRotKey::Equal  // src: PDB 1.10.155

namespace NiBezRotKey // src: PDB 1.10.155
{
    bool Equal(const float* key0, const float* key1);
}

bool NiBezRotKey::Equal(const float* key0, const float* key1) // src: PDB 1.10.155
{
    if (!NiRotKey_Equal(key0, key1))
        return false;
    return key0[5] == key1[5] && key0[6] == key1[6] && key0[7] == key1[7] && key0[8] == key1[8];
}
}   // namespace f4m_141c4cc90
