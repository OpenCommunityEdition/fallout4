#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <type_traits>
#include <new>
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141b98ad0
// NiNode::InsertChildAt   ninode.cpp:87
namespace f4m_141b98ae0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiAVObject_AttachParent(uint64_t, uint64_t);
uint64_t NiTArray_InsertAt(uint64_t, uint32_t, uint64_t);
class DispatchInterface141b98ae0_63 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141b98ae0_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void NiNode_InsertChildAt(uint64_t arg1, uint32_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    if (!(arg3 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
        NiAVObject_AttachParent(arg3, arg1);
        outputValue1 = arg3;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
        NiTArray_InsertAt(arg1 + 0x120, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value));
        if (!(atomicValue721 != 0)) {
            const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg3);
            reinterpret_cast<DispatchInterface141b98ae0_54*>(arg3)->Invoke();
        }
        const uint32_t atomicValue871 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value));
        if (!(atomicValue871 != 0)) {
            const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg3);
            reinterpret_cast<DispatchInterface141b98ae0_63*>(arg3)->Invoke();
        }
    }
}
}   // namespace f4m_141b98ae0
