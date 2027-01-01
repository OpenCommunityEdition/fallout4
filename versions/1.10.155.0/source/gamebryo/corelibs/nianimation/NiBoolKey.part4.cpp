#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x141c4d090
// NiBoolKey::LoadBinary   niboolkey.cpp:166
namespace f4m_141c4d0a0 {
class DispatchInterface141c4d0a0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4d0a0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

void NiBoolKey_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c4d0a0_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4d0a0_4a*>(value5)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint8_t value9 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(value9 != 0);
    return;
}
}   // namespace f4m_141c4d0a0
