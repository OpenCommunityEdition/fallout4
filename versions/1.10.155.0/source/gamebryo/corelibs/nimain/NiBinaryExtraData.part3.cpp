#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"

// @f4 0x141bcff00
// NiBinaryExtraData::LoadBinary   nibinaryextradata.cpp:53
namespace f4m_141bcff10 {
struct NiStream;
struct Entry;
struct NiBinaryExtraData;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiBinaryExtraData
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x18];
    void* unknown018;
    uint32_t m_uiSize;
};

void* NiMalloc(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiExtraData_LoadBinary(NiBinaryExtraData*, NiStream*);  // NiExtraData::LoadBinary (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiBinaryExtraData::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    NiExtraData_LoadBinary(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiSize != 0)
    {
        object = NiMalloc((uint64_t)this->m_uiSize);
        this->unknown018 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiSize);
        entry->unknown008 = entry->unknown008 + value;
    }
}
}   // namespace f4m_141bcff10

// @f4 0x142aefe20
// `dynamic initializer for 'NiBinaryExtraData::ms_RTTI''   nibinaryextradata.cpp:19
namespace f4m_142aefe30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBinaryExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBinaryExtraData type by name.  src: STRING "NiBinaryExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBinaryExtraData_ms_RTTI, "NiBinaryExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefe30
