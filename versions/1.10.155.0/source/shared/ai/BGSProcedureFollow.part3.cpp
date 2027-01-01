#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x1406e0860
// BSTArray<CombatMember,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1406e0870 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_1406e0870

// @f4 0x1406e0870
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::GetAt   nitarray.inl:144
namespace f4m_1406e0880 {
struct Object_1406e0880
{
    uint64_t* NiTArray_GetAt(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1406e0880::NiTArray_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1406e0880

// @f4 0x1406e0940
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::GetSize   nitarray.inl:53
namespace f4m_1406e0950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_GetSize(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1406e0950
