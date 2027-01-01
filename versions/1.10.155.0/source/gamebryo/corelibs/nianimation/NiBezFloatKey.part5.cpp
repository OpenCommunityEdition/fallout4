#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c4ae20
// NiBezFloatKey::LoadBinary   nibezfloatkey.cpp:186
namespace f4m_141c4ae30 {
uint64_t NiFloatKey_LoadBinary();
class DispatchInterface141c4ae30_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4ae30_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBezFloatKey_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiFloatKey_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4ae30_31*>(value2)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c4ae30_4f*>(value6)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c4ae30

// @f4 0x141c4ae90
// NiBezFloatKey::SaveToStream   nibezfloatkey.cpp:194
namespace f4m_141c4aea0 {
class Stream_141c4aea0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c4aea0 {
    uint8_t field00[0x3a0];
    Stream_141c4aea0* stream;
};

struct Record_141c4aea0 {
    uint8_t field00[0x8];
    uint32_t first;
    uint32_t second;
};

void NiFloatKey_SaveBinary(Loader_141c4aea0* loader, Record_141c4aea0* record);

void NiBezFloatKey_SaveToStream(Loader_141c4aea0* loader, Record_141c4aea0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c4aea0* record = &records[i];
        NiFloatKey_SaveBinary(loader, record);
        Stream_141c4aea0* stream = loader->stream;
        stream->position += stream->unk30(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->unk30(&record->second, 4);
    }
}
}   // namespace f4m_141c4aea0
