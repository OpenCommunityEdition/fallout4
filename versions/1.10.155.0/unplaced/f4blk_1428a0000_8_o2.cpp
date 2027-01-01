#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>


// 1.10.163: 0x1428a8850
namespace f4m_1428a8850 {
// Same code as 0x140185cb0 (matched). Original name unknown.

struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1428a8850(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1428a8850

// 1.10.163: 0x1428a8930
namespace f4m_1428a8930 {
void* FUN_1428a8930(void* ptr)
{
    if (ptr != 0)
    {
        uint64_t* aligned = (uint64_t*)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
        if (aligned != 0)
        {
            aligned[0] = 0;
            aligned[1] = 0;
            aligned[2] = 0;
            aligned[3] = 0;
            aligned[4] = 0;
            aligned[5] = 0;
            aligned[6] = 0;
            aligned[7] = 0;
        }
    }
    return ptr;
}
}   // namespace f4m_1428a8930

// 1.10.163: 0x1428a8970
namespace f4m_1428a8970 {
// Does nothing (an empty override or callback).
void FUN_1428a8970()
{
}
}   // namespace f4m_1428a8970

// 1.10.163: 0x1428a8980
namespace f4m_1428a8980 {
// Does nothing (an empty override or callback).
void FUN_1428a8980()
{
}
}   // namespace f4m_1428a8980

// 1.10.163: 0x1428a8990
namespace f4m_1428a8990 {
// Does nothing (an empty override or callback).
void FUN_1428a8990()
{
}
}   // namespace f4m_1428a8990

// 1.10.163: 0x1428a89a0
namespace f4m_1428a89a0 {
// Does nothing (an empty override or callback).
void FUN_1428a89a0()
{
}
}   // namespace f4m_1428a89a0

// 1.10.163: 0x1428a89b0
namespace f4m_1428a89b0 {
// Does nothing (an empty override or callback).
void FUN_1428a89b0()
{
}
}   // namespace f4m_1428a89b0
