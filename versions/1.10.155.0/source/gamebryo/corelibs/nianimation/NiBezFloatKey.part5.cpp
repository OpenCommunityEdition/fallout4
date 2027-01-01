#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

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
