#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141becb10
// NiCapsuleBV::LoadBinary   nicapsulebv.cpp:557
namespace f4m_141becb20 {
uint64_t NiBoundingVolume_LoadBinary();
uint64_t NiPoint3_LoadBinary(uint64_t, uint64_t);
class DispatchInterface141becb20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141becb20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiCapsuleBV_CalculateCapsule(uint64_t);

uint64_t NiCapsuleBV_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiBoundingVolume_LoadBinary();
    NiPoint3_LoadBinary(arg1 + 0x8, arg2);
    NiPoint3_LoadBinary(arg1 + 0x14, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141becb20_49*>(value4)->Invoke(arg1 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141becb20_67*>(value8)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult5);
    return NiCapsuleBV_CalculateCapsule(arg1);
}
}   // namespace f4m_141becb20

// @f4 0x141becba0
// NiCapsuleBV::SaveBinary   nicapsulebv.cpp:568
namespace f4m_141becbb0 {
// The binary stream a save writes through.  src: reasoned name
struct SaveStream;

struct SaveStreamVtbl {
    void* pUnk00[6];  // 0x00
    size_t (*Write)(SaveStream* apStream, const void* apData, uint32_t aSize);  // 0x30
};

struct SaveStream {
    SaveStreamVtbl* vtbl;  // 0x00
    size_t position;       // 0x08
};

// The writer handed to a save.  src: reasoned name
struct SaveWriter {
    unsigned char unknown00[0x3a0];
    SaveStream* stream;  // +0x3a0
};

// A capsule bounding volume and its base class.  src: RTTI (NiCapsuleBV)
struct NiCapsuleBV {
    unsigned char unknown00[0x08];
    float vector1[3];    // +0x08
    float vector2[3];    // +0x14
    uint32_t value20;    // +0x20
    unsigned char pad24[0x18];
    uint32_t value3c;    // +0x3c
};

extern "C" void NiBoundingVolume_SaveBinary(NiCapsuleBV* apSelf, SaveWriter* apWriter);
extern "C" void NiPoint3_SaveBinary(float* apVector, SaveWriter* apWriter);

inline void SaveWriter_Write(SaveWriter* apWriter, const void* apData, uint32_t aSize)
{
    SaveStream* stream = apWriter->stream;
    stream->position += stream->vtbl->Write(stream, apData, aSize);
}

// Saves the capsule: the base record, the two capsule vectors and two scalars.
// src: reasoned name
void NiCapsuleBV_Save(NiCapsuleBV* self, SaveWriter* apWriter)
{
    NiBoundingVolume_SaveBinary(self, apWriter);
    NiPoint3_SaveBinary(self->vector1, apWriter);
    NiPoint3_SaveBinary(self->vector2, apWriter);
    SaveWriter_Write(apWriter, &self->value20, 4);
    SaveWriter_Write(apWriter, &self->value3c, 4);
}
}   // namespace f4m_141becbb0
