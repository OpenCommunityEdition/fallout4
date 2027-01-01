#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x141bb1f70
// NiBound::ComputeMinimalBound   nibound.cpp:29
namespace f4m_141bb1f80 {
extern "C" void NiBound_Merge(void* self, void* item);

struct Cls_141bb1f80 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Arg_141bb1f80 {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" void NiBound_ComputeMinimalBound(Cls_141bb1f80* self, Arg_141bb1f80* arg)
{
    void* r8 = *arg->data;
    self->unk00 = *static_cast<uint32_t*>(r8);
    self->unk04 = *(static_cast<uint32_t*>(r8) + 1);
    self->unk08 = *(static_cast<uint32_t*>(r8) + 2);
    self->unk0c = *(static_cast<uint32_t*>(r8) + 3);
    uint32_t bx = 1;
    if (bx < arg->unk12) {
        do {
            void* rdx = arg->data[bx];
            NiBound_Merge(self, rdx);
            uint32_t n = arg->unk12;
            ++bx;
            if (bx >= n) break;
        } while (true);
    }
}
}   // namespace f4m_141bb1f80

// @f4 0x141bb2510
// NiBound::LoadBinary   nibound.cpp:277
namespace f4m_141bb2520 {
uint64_t NiPoint3_LoadBinary();
class DispatchInterface141bb2520_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBound_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiPoint3_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb2520_2c*>(value2)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb2520

// @f4 0x141bb2560
// NiBound::SaveBinary   nibound.cpp:283
namespace f4m_141bb2570 {
uint64_t NiPoint3_SaveBinary();
class DispatchInterface141bb2570_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBound_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPoint3_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb2570_2c*>(value2)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141bb2570
