#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c48b0
// DecalData::DecalData   decaldata.cpp:31
namespace f4m_1404c48c0 {
// src: reasoned name - init of a bounds/limits record, returns the object

struct Set1404c48c0 {
    float minX;      // 0x00
    float maxX;      // 0x04
    float minY;      // 0x08
    float maxY;      // 0x0c
    float width;     // 0x10
    float step;      // 0x14
    float scale;     // 0x18
    uint8_t  mode;   // 0x1c
    uint8_t  flags;  // 0x1d
    uint16_t reserved1e;
    uint32_t handle; // 0x20
};

Set1404c48c0* DecalData_ctor(Set1404c48c0* self)
{
    self->minY = 8.0f;
    self->maxY = 32.0f;
    self->minX = 8.0f;
    self->maxX = 32.0f;
    self->mode = 0x48;
    self->flags = 0;
    self->scale = 1.0f;
    self->width = 32.0f;
    self->step = 4.0f;
    self->handle = 0xffffffff;
    return self;
}
}   // namespace f4m_1404c48c0

// @f4 0x1404c4900
// DecalData::~DecalData   decaldata.cpp:46
namespace f4m_1404c4910 {
// Does nothing (an empty override or callback).
void DecalData_dtor()
{
}
}   // namespace f4m_1404c4910

// @f4 0x1404c4910
// DecalData::Copy   decaldata.cpp:63
namespace f4m_1404c4920 {
void DecalData_Copy(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    }
}
}   // namespace f4m_1404c4920

// @f4 0x1404c4950
// DecalData::Load   decaldata.cpp:51
namespace f4m_1404c4960 {
class DecalData;
class TESFile;
bool TESFile_GetChunkData(TESFile* file, void* destination, uint32_t maxSize);

// src: BGSImpactData and BGSTextureSet load their DecalData from a 36-byte chunk.
bool LoadDecalData(DecalData& decal, TESFile* file)
{
    const uint32_t decalDataSize = 36;
    return TESFile_GetChunkData(file, &decal, decalDataSize);
}
}   // namespace f4m_1404c4960

// @f4 0x1429d0bd0
// `dynamic initializer for 'DecalData::DefaultDecalData''   decaldata.cpp:26
namespace f4m_1429d0be0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_DefaultDecalData();

void init_DefaultDecalData()
{
    atexit_f(destroy_DefaultDecalData);
}
}   // namespace f4m_1429d0be0

// @f4 0x142b6c0e0
// `dynamic atexit destructor for 'DecalData::DefaultDecalData''
namespace f4m_142b6c0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_DefaultDecalData()
{
}
}   // namespace f4m_142b6c0f0
