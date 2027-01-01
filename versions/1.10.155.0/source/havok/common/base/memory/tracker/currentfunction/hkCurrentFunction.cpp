#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac78a0
// hkCurrentFunctionUtil::getClassName   hkcurrentfunction.cpp:269
namespace f4m_141ac78b0 {
void hkGetMsvcClassName_f();

void hkCurrentFunctionUtil_getClassName(void)
{
    hkGetMsvcClassName_f();
    return;
}
}   // namespace f4m_141ac78b0

// @f4 0x141ac78b0
// hkGetMsvcClassName   hkcurrentfunction.cpp:222
namespace f4m_141ac78c0 {
// src: reasoned name — copies the part of a string before its last ':' into a buffer.
// hkString_strLen is a strlen-style helper; hkString_strNcpy is a strncpy-style helper.
extern "C" {
int hkString_strLen(const char* str, const char* ignored);
void hkString_strNcpy(char* dst, const char* src, unsigned int count);
}

void hkGetMsvcClassName_f(const char* src, char* dst)
{
    char* p = (char*)src + hkString_strLen(src, dst) - 1;
    while (p >= src && *p != ':')
        --p;
    --p;
    hkString_strNcpy(dst, src, (unsigned int)(p - src));
    dst[p - src] = 0;
}
}   // namespace f4m_141ac78c0
