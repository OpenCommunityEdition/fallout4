#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x1400073c0
// BGSAIWorldLocationInteriorCell::GetWorldLocation   bgsaiworldlocationcell.cpp:95
namespace f4m_1400073c0 {
class TESObjectCELL : public TESForm {};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
    void Set(NiPoint3 point, TESForm* space)
    {
        pSpace = space;
        Point = point;
    }
};

class BGSAIWorldLocationInteriorCell
{
public:
    virtual bool GetWorldLocation(BGSWorldLocation& arWorldLocation) const;
    TESObjectCELL* pCell;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1400073c0
bool BGSAIWorldLocationInteriorCell::GetWorldLocation(BGSWorldLocation& arWorldLocation) const
{
    arWorldLocation.Set(Point, pCell);
    return pCell != 0;
}
}   // namespace f4m_1400073c0

// @f4 0x140007420
// BGSAIWorldLocationInteriorCell::SaveGame   bgsaiworldlocationcell.cpp:116
namespace f4m_140007420 {
extern "C" {
void BGSSaveGameBuffer_SaveFormID(void* buffer, const void* value, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t capacity);
}

void BGSAIWorldLocationInteriorCell_SaveGame(const void* self, void* buffer)
{
    const unsigned char* source = static_cast<const unsigned char*>(self);
    unsigned char* stream = static_cast<unsigned char*>(buffer);

    BGSSaveGameBuffer_SaveFormID(buffer, *reinterpret_cast<const void* const*>(source + 0x08), 0);

    const float x = *reinterpret_cast<const float*>(source + 0x10);
    const float y = *reinterpret_cast<const float*>(source + 0x14);
    const float z = *reinterpret_cast<const float*>(source + 0x18);

    uint32_t& size = *reinterpret_cast<uint32_t*>(stream + 0x14);
    const uint32_t newSize = size + 12;
    if (newSize > *reinterpret_cast<const uint32_t*>(stream + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    unsigned char* data = *reinterpret_cast<unsigned char**>(stream + 0x08);
    float* destination = reinterpret_cast<float*>(data + size);
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    size = newSize;
}
}   // namespace f4m_140007420

// @f4 0x1400074b0
// BGSAIWorldLocationInteriorCell::LoadGame   bgsaiworldlocationcell.cpp:124
namespace f4m_1400074b0 {
class TESObjectCELL : public TESForm { };

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* out);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    return id;
}
// src: RTTI (owner of vtable slot 25: loads the cell form id and the 12-byte location data)
class BGSAIWorldLocationInteriorCell
{
public:
    char pad0[8];
    TESObjectCELL* cell;
    char data[12];
    void BGSAIWorldLocationInteriorCell_LoadGame(void* stream);
};
void BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell_LoadGame(void* stream)
{
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(ReadFormID(stream)));
    BGSLoadGameBuffer_LoadDataEndian(stream, data, 12, 4);
}
}   // namespace f4m_1400074b0

// @f4 0x14299fe10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299fe20 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299fe20

// @f4 0x142b51600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51610 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b51610
