#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>
#include <windows.h>
#include <setjmp.h>
#include <string.h>
#include <limits.h>
#include "MemoryManager.h"
#include <new>
#include <atomic>
#include <pshpack1.h>
#include <poppack.h>
#include <share.h>
#include <ctype.h>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <locale.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <utility>
#include <time.h>
#include <errno.h>

// @f4 0x141a4e7d0
// hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement,4,1>::destructDecrement   hksbuffer.h:460
namespace f4m_141a4e7e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1990];
    void* m1990; // +0x1990
};

void hks_HksDynamicVector_dtor(void*);
void hks_HksDynamicVector_decrement_6(void*);

void hks_HksDynamicVector_destructDecrement(Object* apArg1)
{
    hks_HksDynamicVector_dtor(apArg1->m1990);
    hks_HksDynamicVector_decrement_6(apArg1);
}
}   // namespace f4m_141a4e7e0
