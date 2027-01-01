#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x1426b57a0
// crypt_argchk
namespace f4m_1426b57b0 {
extern char DAT_14306e800[];

// Prints the message (format at 0x14306e800) to stderr.
void crypt_argchk_f(const char* file, const char* text, int line)
{
    fprintf(stderr, DAT_14306e800, file, line, text);
}
}   // namespace f4m_1426b57b0
