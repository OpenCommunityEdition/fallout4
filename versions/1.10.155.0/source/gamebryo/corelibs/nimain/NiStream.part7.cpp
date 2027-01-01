#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <type_traits>
#include <intrin.h>
#include <windows.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <cstring>
#include "NiObject.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x141bb9910
// NiStream::LoadCString   nistream.cpp:1498
namespace f4m_141bb9920 {
extern "C" void* NiMalloc(int64_t size);

struct Cls_141bb9920 {
    uint8_t unk00[0x398];
    void* unk398;
};

struct Reader_141bb9920 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" void NiStream_LoadCString(Cls_141bb9920* self, void** out)
{
    Reader_141bb9920* reader = static_cast<Reader_141bb9920*>(self->unk398);
    int32_t count;
    void** vtbl = *reinterpret_cast<void***>(reader);
    uint64_t read = reinterpret_cast<uint64_t(*)(void*, int32_t*, int)>(vtbl[5])(reader, &count, 4);
    reader->unk08 += read;
    if (count > 0) {
        void* buf = NiMalloc(static_cast<int64_t>(count + 1));
        *out = buf;
        Reader_141bb9920* reader2 = static_cast<Reader_141bb9920*>(self->unk398);
        void** vtbl2 = *reinterpret_cast<void***>(reader2);
        uint64_t read2 = reinterpret_cast<uint64_t(*)(void*, void*, int64_t)>(vtbl2[5])(reader2, buf, static_cast<int64_t>(count));
        reader2->unk08 += read2;
        reinterpret_cast<uint8_t*>(*out)[static_cast<int64_t>(count)] = 0;
        return;
    }
    *out = nullptr;
}
}   // namespace f4m_141bb9920

// @f4 0x141bba5a0
// NiStream::_SDMShutdown   nistream.cpp:270
namespace f4m_141bba5b0 {
class DispatchInterface141bba5b0_32 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface141bba5b0_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t NiStream_ms_pkLoaders;
extern uint64_t NiStream_ms_pkPostProcessFunctions;

void NiStream_SDMShutdown()
{
    const uint64_t value1 = NiStream_ms_pkLoaders;
    if (value1 == 0) {
        const uint64_t value2 = NiStream_ms_pkPostProcessFunctions;
        if (value2 == 0) {
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<DispatchInterface141bba5b0_32*>(value2)->Invoke(1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    reinterpret_cast<DispatchInterface141bba5b0_18*>(value1)->Invoke(1);
    const uint64_t value4 = NiStream_ms_pkPostProcessFunctions;
    if (value4 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141bba5b0_32*>(value4)->Invoke(1);
    return;
}
}   // namespace f4m_141bba5b0

// @f4 0x141bbb950
// NiStream::LoadRTTIString   nistream.cpp:1517
namespace f4m_141bbb960 {
class DispatchInterface141bbb960_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bbb960_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint32_t NiStream_LoadRTTIString(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bbb960_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bbb960_49*>(value5)->Invoke(arg2, value6);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint32_t value10 = outputValue1;
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value10) + arg2) = 0;
    return value10;
}
}   // namespace f4m_141bbb960
