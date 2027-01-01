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

// @f4 0x141a25b70
// hkbInternal::hks::CodeGenerator::onForNumericIteratorTyped   compilersdcodegenerator_struct.cpp:838
namespace f4m_141a25b80 {
extern uint64_t DAT_14383b5e0[];
extern uint8_t DAT_142df8970;

void hks_CodeGenerator_resolveTypeDecoration(void* self, void* arg, int* outIndex, void* outValue);
void hks_CodeGenerator_signalError_2(void* self, void* name, void* value);
void hks_CodeGenerator_createLocalVariable(void* self, void* arg, int a3, int a4, void* value);

void hks_CodeGenerator_onForNumericIteratorTyped(void* self, void* arg, void* value)
{
    int index = -1;
    uint64_t outValue;
    hks_CodeGenerator_resolveTypeDecoration(self, value, &index, &outValue);

    int idx = index;
    if ((uint32_t)(idx + 1) > 1 && idx != 3)
        hks_CodeGenerator_signalError_2(self, &DAT_142df8970, reinterpret_cast<void**>(DAT_14383b5e0)[idx]);

    hks_CodeGenerator_createLocalVariable(self, arg, 3, idx, (void*)outValue);
}
}   // namespace f4m_141a25b80
