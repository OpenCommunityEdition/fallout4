#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>


// 1.10.163: 0x142642770
namespace f4m_142642770 {
extern const void* DAT_143057b50[];

namespace bnet
{
    // src: RTTI (the vtable stored is bnet::Job's)
    class Job
    {
    public:
        const void* const* vtable;
        long long next;
        long state;
        long result;

        Job* FUN_142642770();
    };

    // Sets the vtable and clears the shared fields with atomic stores.
    Job* Job::FUN_142642770()
    {
        vtable = DAT_143057b50;
        _InterlockedExchange64(&next, 0);
        _InterlockedExchange(&state, 0);
        _InterlockedExchange(&result, 0);
        return this;
    }
}
}   // namespace f4m_142642770

// 1.10.163: 0x142642790
namespace f4m_142642790 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143057b50[];
}

void FUN_142642790(void* self)
{
    *(void**)self = DAT_143057b50;
}
}   // namespace f4m_142642790

// 1.10.163: 0x1426427a0
namespace f4m_1426427a0 {
// src: reasoned - atomically stores a 64-bit value and returns the supplied value.
__int64 ExchangeAndReturnValue(volatile __int64* destination, __int64 value)
{
    _InterlockedExchange64(destination, value);
    return value;
}
}   // namespace f4m_1426427a0
