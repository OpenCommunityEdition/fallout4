#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cdf0
// BSCompanionDirectConnection::SendCore   bscompaniondirectconnection.cpp:30
namespace f4m_141b0ce00 {
class DispatchInterface141b0ce00_27 {
public:

    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce00_3b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t BSSocketError_NONE;

void BSCompanionDirectConnection_SendCore(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>((arg1 + 0x98));
            reinterpret_cast<DispatchInterface141b0ce00_27*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3);
            const uint32_t value411 = outputValue1;
            const uint32_t value451 = BSSocketError_NONE;
            if (!(value451 == value411)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1);
                reinterpret_cast<DispatchInterface141b0ce00_3b*>(arg1)->Invoke();
            }
        }
    }
}
}   // namespace f4m_141b0ce00

// @f4 0x141b0ce40
// BSCompanionDirectConnection::ReceiveCore   bscompaniondirectconnection.cpp:53
namespace f4m_141b0ce50 {
class DispatchInterface141b0ce50_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce50_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t BSSocketError_NONE;
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_WOULDBLOCK;

uint64_t BSCompanionDirectConnection_ReceiveCore(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0ce50_2a*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
    if (value3 <= 0) {
        return callResult1;
    }
    const uint32_t value4 = outputValue1;
    const uint32_t value5 = BSSocketError_NONE;
    if (value5 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value6 = BSSocketError_TIMEDOUT;
    if (value6 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value7 = BSSocketError_WOULDBLOCK;
    if (value7 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b0ce50_55*>(arg1)->Invoke();
    return callResult2;
}
}   // namespace f4m_141b0ce50
