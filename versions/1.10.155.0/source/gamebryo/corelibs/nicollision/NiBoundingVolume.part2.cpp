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

// @f4 0x141bf3680
// NiBoundingVolume::FindIntersect   niboundingvolume.cpp:62
namespace f4m_141bf3690 {
struct Operand_141bf3690
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

typedef void (*Handler_141bf3690)(float value, Operand_141bf3690* first, void* mid, Operand_141bf3690* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5);

extern Handler_141bf3690* NiBoundingVolume_ms_pfnFindFuncTable;

void NiBoundingVolume_FindIntersect(float value, Operand_141bf3690* first, void* mid, Operand_141bf3690* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5)
{
    intptr_t firstRow = (intptr_t)first->unk18() * 6;
    Handler_141bf3690 handler = NiBoundingVolume_ms_pfnFindFuncTable[firstRow + second->unk18()];

    if (handler != 0)
    {
        handler(value, first, mid, second, data1, data2, data3, flags, data4, data5);
    }
    else
    {
        intptr_t secondRow = (intptr_t)second->unk18() * 6;
        handler = NiBoundingVolume_ms_pfnFindFuncTable[secondRow + first->unk18()];
        handler(value, second, data1, first, mid, data2, data3, flags, data5, data4);
    }
}
}   // namespace f4m_141bf3690
