#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd7ed0
// NiVectorExtraData::LoadBinary   nivectorextradata.cpp:79
namespace f4m_141bd7ee0 {
// The binary input of a stream.
struct StreamInput_141bd7ee0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    // Reads raw bytes and advances the position.
    void ReadBytes(void* buffer, uint32_t size)
    {
        StreamInput_141bd7ee0* in = input;
        in->position += in->Read(buffer, size);
    }

    uint8_t                unk000[0x398];
    StreamInput_141bd7ee0* input; // 0x398
};

struct Object_141bd7ee0
{
    void NiVectorExtraData_LoadBinary(NiStream* stream);

    uint8_t  unk00[0x18];
    uint32_t unk18; // 0x18
    uint32_t unk1C; // 0x1C
    uint32_t unk20; // 0x20
    uint32_t unk24; // 0x24
};

void NiExtraData_LoadBinary(Object_141bd7ee0* object, NiStream* stream); // base class load

// Loads the base, then four 32-bit values.
void Object_141bd7ee0::NiVectorExtraData_LoadBinary(NiStream* stream)
{
    NiExtraData_LoadBinary(this, stream);
    stream->ReadBytes(&unk18, 4);
    stream->ReadBytes(&unk1C, 4);
    stream->ReadBytes(&unk20, 4);
    stream->ReadBytes(&unk24, 4);
}
}   // namespace f4m_141bd7ee0
