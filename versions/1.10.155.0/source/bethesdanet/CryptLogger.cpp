#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>

// @f4 0x1426426b0
// ??$vsnprintf_s@$0EAA@@@YAHAEAY0EAA@D_KPEBDPEAD@Z
namespace f4m_1426426c0 {
// Reasoned: formats into a 1024-byte buffer.
int vsnprintf_s_f(char* buffer, size_t count, const char* format, va_list args)
{
    return _vsnprintf_s(buffer, 0x400, count, format, args);
}
}   // namespace f4m_1426426c0
