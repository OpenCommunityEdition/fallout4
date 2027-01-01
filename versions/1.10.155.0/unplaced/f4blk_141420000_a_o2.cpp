#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x14142a880
namespace f4m_14142a880 {
void FUN_141b41d70(void*);
void* FUN_14142a880(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14142a880

// 1.10.163: 0x14142a8b0
namespace f4m_14142a8b0 {
void FUN_141b41d70(void*);
void* FUN_14142a8b0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14142a8b0
