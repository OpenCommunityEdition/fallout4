#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14282c4d0
// NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >::NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >   nitarray.inl:19
namespace f4m_14282c4e0 {
// The allocator used by NiTArray<T, NiTNewInterface<T> >: returns a pointer to
// an array of 8-byte element slots (a count header followed by the elements).
extern "C" {
extern char DAT_143096880;                  // vftable of NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >
void* NiTNewInterface_Allocate(unsigned int count);
}

#pragma pack(push, 2)
typedef struct {
    void* vftable;            // 0x00
    void* items;              // 0x08
    uint16_t size;            // 0x10
    uint32_t allocatedSize;   // 0x12
    uint16_t growBy;          // 0x16
} NiTArrayNiTexture;
#pragma pack(pop)

// src: RTTI (the vftable symbol names NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >)
NiTArrayNiTexture* ConstructNiTArrayNiTexture(NiTArrayNiTexture* self, uint16_t size, uint16_t growBy) {
    self->size = size;
    self->vftable = &DAT_143096880;
    self->growBy = growBy;
    self->allocatedSize = 0;
    self->items = size ? NiTNewInterface_Allocate(size) : nullptr;
    return self;
}
}   // namespace f4m_14282c4e0

// @f4 0x14282c570
// NiTObjectArray<NiPointer<NiTexture> >::NiTObjectArray<NiPointer<NiTexture> >   nitarray.inl:464
namespace f4m_14282c580 {
struct NiTArray_NiTexture_14282c580 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_143096880[]; extern const void* const DAT_143096890[];
void* NiTNewInterface_Allocate(size_t count);
NiTArray_NiTexture_14282c580* ConstructNiTObjectArray_NiPointer_NiTexture(NiTArray_NiTexture_14282c580* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_143096880; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)NiTNewInterface_Allocate(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_143096890; return a; }
}   // namespace f4m_14282c580
