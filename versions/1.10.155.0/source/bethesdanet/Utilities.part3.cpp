#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264ad10
// ??1UUID@_impl@bnet@@QEAA@XZ
namespace f4m_14264ad20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_UUID_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14264ad20

// @f4 0x14264adf0
// ?GetCurrentTimestamp@Utilities@bnet@@YAXAEA_J0@Z
namespace f4m_14264ae00 {
// The current system time as whole seconds and the microseconds past them.
void bnet_Utilities_GetCurrentTimestamp(int64_t* seconds, int64_t* microseconds)
{
    std::chrono::system_clock::duration now = std::chrono::system_clock::now().time_since_epoch();
    int64_t whole = std::chrono::duration_cast<std::chrono::seconds>(now).count();
    *seconds = whole;
    *microseconds = std::chrono::duration_cast<std::chrono::microseconds>(now).count() - whole * 1000000;
}
}   // namespace f4m_14264ae00

// @f4 0x14264ae60
// ?GetTimestamp@Utilities@bnet@@YAXV?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@chrono@std@@AEA_J1@Z
namespace f4m_14264ae70 {
// Splits a count of 100-nanosecond ticks into whole seconds and the remaining microseconds.
void bnet_Utilities_GetTimestamp(int64_t ticks, int64_t* seconds, int64_t* microseconds)
{
    int64_t wholeSeconds = ticks / 10000000;
    *seconds = wholeSeconds;
    *microseconds = ticks / 10 - wholeSeconds * 1000000;
}
}   // namespace f4m_14264ae70

// @f4 0x14264aeb0
// ?count@?$duration@_JU?$ratio@$00$0PECEA@@std@@@chrono@std@@QEBA_JXZ
namespace f4m_14264aec0 {
struct Object_14264aec0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t chrono_duration_count(const Object_14264aec0* object)
{
    return object->value;
}
}   // namespace f4m_14264aec0
