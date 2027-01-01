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

// @f4 0x1406e0ba0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >::Read   bspathingstream.h:331
namespace f4m_1406e0bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s14();
    return;
}
}   // namespace f4m_1406e0bb0

// @f4 0x1406e0bf0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> >::Write   bspathingstream.h:330
namespace f4m_1406e0c00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_1406e0c00
