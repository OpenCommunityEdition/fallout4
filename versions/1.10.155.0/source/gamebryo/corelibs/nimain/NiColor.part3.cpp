#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba9970
// NiColor::LoadBinary   nicolor.cpp:121
namespace f4m_141ba9980 {
struct Stream_141b8f960 {
    void** vtable;
    uint64_t unk08;
};

struct Writer_141b8f960 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Context_141b8f960 {
    uint8_t unk00[0x398];
    Stream_141b8f960* stream;
};

extern "C" uint64_t NiColor_LoadBinary(Writer_141b8f960* self, Context_141b8f960* ctx)
{
    Stream_141b8f960* stream = ctx->stream;
    uint64_t n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, self, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 4, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 8, 4);
    stream->unk08 += n;
    return n;
}
}   // namespace f4m_141ba9980

// @f4 0x141ba9c60
// NiColorA::SaveBinary   nicolor.cpp:169
namespace f4m_141ba9c70 {
class DispatchInterface141ba9c70_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiColorA_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9c70_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba9c70_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141ba9c70_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141ba9c70_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141ba9c70

// @f4 0x141ba9d50
// NiColorA::SaveBinary   nicolor.cpp:185
namespace f4m_141ba9d60 {
class DispatchInterface141ba9d60_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiColorA_SaveBinary_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9d60_17*>(value1)->Invoke(arg2, (static_cast<uint32_t>(arg3) << 4));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141ba9d60
