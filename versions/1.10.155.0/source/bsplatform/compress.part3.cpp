#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b440
// compress
namespace f4m_14259b450 {
// src: REASONED 0x14259b450
//
// Forwards its four arguments to the worker at 0x14259b3a0 with a trailing -1
// flag. Neither this function nor the worker it calls is named in the build's
// symbols, so both keep their addresses as names.

void compress2(void* a_p1, void* a_p2, void* a_p3, void* a_p4, int a_flag);

void compress_f(void* a_p1, void* a_p2, void* a_p3, void* a_p4)
{
	compress2(a_p1, a_p2, a_p3, a_p4, -1);
}
}   // namespace f4m_14259b450
