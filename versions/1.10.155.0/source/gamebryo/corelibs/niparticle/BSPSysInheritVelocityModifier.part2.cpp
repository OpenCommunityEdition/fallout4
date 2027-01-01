#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <new>

// @f4 0x141c5c7a0
// BSPSysInheritVelocityModifier::LoadBinary   bspsysinheritvelocitymodifier.cpp:145
namespace f4m_141c5c7b0 {
uint64_t NiPSysModifier_LoadBinary();
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface141c5c7b0_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c7b0_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c5c7b0_75 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSPSysInheritVelocityModifier_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_LoadBinary();
    NiStream_ReadLinkID(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c5c7b0_39*>(value3)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c5c7b0_57*>(value7)->Invoke(arg1 + 0x58, 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult4);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c5c7b0_75*>(value11)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value11 + 0x8) = (*reinterpret_cast<const uint64_t*>(value11 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace f4m_141c5c7b0
