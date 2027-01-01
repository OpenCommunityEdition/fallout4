#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c53080
// NiTCBPosKey::SaveToStream   nitcbposkey.cpp:293
namespace f4m_141c53090 {
class Stream_141c53090 {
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

struct Loader_141c53090 {
    uint8_t unk00[0x3a0];
    Stream_141c53090* stream;
};

struct Record_141c53090 {
    uint8_t unk00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk1c[0x30];
};

void NiPosKey_SaveBinary(Loader_141c53090* loader, Record_141c53090* record);

void NiTCBPosKey_SaveToStream(Loader_141c53090* loader, Record_141c53090* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c53090* record = &records[i];
        NiPosKey_SaveBinary(loader, record);
        Stream_141c53090* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace f4m_141c53090
