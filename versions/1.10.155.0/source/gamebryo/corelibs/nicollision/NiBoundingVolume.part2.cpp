#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf34f0
// NiBoundingVolume::CreateFromStream   niboundingvolume.cpp:145
namespace f4m_141bf3500 {
// The binary input of a stream.
struct StreamInput_141bf3500
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

class NiObject;

// src: RTTI
class NiStream
{
public:
    NiObject* NiBoundingVolume_CreateFromStream();

    uint8_t                unk000[0x398];
    StreamInput_141bf3500* input; // 0x398
};

typedef NiObject* (*LoadFunction_141bf3500)(NiStream* stream);

extern LoadFunction_141bf3500 NiBoundingVolume_ms_apfnLoaders[6]; // one loader per stored kind

// Reads the kind and calls its loader; unknown kinds give NULL.
NiObject* NiStream::NiBoundingVolume_CreateFromStream()
{
    StreamInput_141bf3500* in = input;
    int32_t kind;
    in->position += in->Read(&kind, 4);
    if (static_cast<uint32_t>(kind) <= 5)
    {
        LoadFunction_141bf3500 load = NiBoundingVolume_ms_apfnLoaders[kind];
        return load(this);
    }
    return NULL;
}
}   // namespace f4m_141bf3500
