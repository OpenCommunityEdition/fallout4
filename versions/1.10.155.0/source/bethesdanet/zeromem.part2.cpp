#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x1426e1340
// zeromem
namespace f4m_1426e1350 {
// src: LibTomCrypt (src/misc/zeromem.c, named by the assertion strings in the executable): zeroes a buffer one
// byte at a time through a volatile pointer so the clearing is not optimised away; LTC_ARGCHKVD on the buffer.

extern "C" void crypt_argchk_f(const char* v, const char* s, int d);   // crypt_argchk

extern "C" void zeromem(volatile char* out, size_t outlen)
{
    if (!(out != ((void*)0)))
        crypt_argchk_f("out != ((void *)0)", "src\\misc\\zeromem.c", 26);
    while (outlen-- > 0)
        *out++ = 0;
}
}   // namespace f4m_1426e1350
