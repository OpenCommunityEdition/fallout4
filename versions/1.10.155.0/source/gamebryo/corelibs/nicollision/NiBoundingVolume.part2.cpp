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

// @f4 0x141bf3570
// NiBoundingVolume::SaveBinary   niboundingvolume.cpp:163
namespace f4m_141bf3580 {
// Saves the base data: the volume type, written as four bytes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBoundingVolume); slots no allowed source names by their offset.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual uint32_t unknownVirtual018() const;   // the volume's type

    void NiBoundingVolume_SaveBinary(NiStream& stream);
};

void NiBoundingVolume::NiBoundingVolume_SaveBinary(NiStream& stream)
{
    uint32_t type = unknownVirtual018();
    stream.ostr->Write(&type, sizeof(type));
}
}   // namespace f4m_141bf3580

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
