#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <functional>


// 1.10.163: 0x14054c634
namespace f4m_14054c634 {
void FUN_14054d270(void* p);

void FUN_14054c634(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    FUN_14054d270((uint8_t*)p - offset);
}
}   // namespace f4m_14054c634
