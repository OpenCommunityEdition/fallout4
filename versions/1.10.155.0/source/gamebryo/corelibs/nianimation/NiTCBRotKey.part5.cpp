#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>

// @f4 0x141c542e0
// NiTCBRotKey::SaveToStream   nitcbrotkey.cpp:219
namespace f4m_141c542f0 {
class Stream_141c542f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c542f0 {
    uint8_t unk00[0x3a0];
    Stream_141c542f0* stream;
};

struct Record_141c542f0 {
    uint8_t unk00[0x14];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk20[0x20];
};

void NiRotKey_SaveBinary(Loader_141c542f0* loader, Record_141c542f0* record);

void NiTCBRotKey_SaveToStream_2(Loader_141c542f0* loader, Record_141c542f0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c542f0* record = &records[i];
        NiRotKey_SaveBinary(loader, record);
        Stream_141c542f0* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace f4m_141c542f0
