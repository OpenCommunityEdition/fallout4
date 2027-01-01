#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428def80
// BSSkyShaderMacros::GetVertexShaderID   bsskyshadercommon.cpp:181
namespace f4m_1428def90 {
// Returns the index it was given unchanged.
int BSSkyShaderMacros_GetVertexShaderID(int index)
{
    return index;
}
}   // namespace f4m_1428def90

// @f4 0x1428def90
// BSSkyShaderMacros::GetPixelShaderID   bsskyshadercommon.cpp:187
namespace f4m_1428defa0 {
// Returns the identifier it was given unchanged.
int BSSkyShaderMacros_GetPixelShaderID(int id)
{
    return id;
}
}   // namespace f4m_1428defa0

// @f4 0x1428defa0
// BSSkyShaderMacros::GetShaderVersion   bsskyshadercommon.cpp:193
namespace f4m_1428defb0 {
int BSSkyShaderMacros_GetShaderVersion(void* self) { return 15; }
}   // namespace f4m_1428defb0
