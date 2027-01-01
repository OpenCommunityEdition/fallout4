#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c4910
// DecalData::Copy   decaldata.cpp:63
namespace f4m_1404c4920 {
void DecalData_Copy(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    }
}
}   // namespace f4m_1404c4920

// @f4 0x1429d0bd0
// `dynamic initializer for 'DecalData::DefaultDecalData''   decaldata.cpp:26
namespace f4m_1429d0be0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_DefaultDecalData();

void init_DefaultDecalData()
{
    atexit_f(destroy_DefaultDecalData);
}
}   // namespace f4m_1429d0be0

// @f4 0x142b6c0e0
// `dynamic atexit destructor for 'DecalData::DefaultDecalData''
namespace f4m_142b6c0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_DefaultDecalData()
{
}
}   // namespace f4m_142b6c0f0
