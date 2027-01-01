#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include <string.h>

// @f4 0x141c35100
// NiBSplineBasisData::GetDegree3Basis   nibsplinebasisdata.cpp:41
namespace f4m_141c35110 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* NiBSplineBasisData_GetDegree3Basis(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141c35110
