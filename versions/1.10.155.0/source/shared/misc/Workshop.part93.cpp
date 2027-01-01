#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x140250160
// hkArrayBase<hkAabb>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_140250170 {
// hkArrayBase_clearAndDeallocate: empties an array of 32-byte entries. Unless bit 31 of the capacity word says
// the storage is not owned, the buffer goes back to a_allocator; the array is then left empty
// and marked as not owning any storage.

class ScrapAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Deallocate(void* a_block, unsigned int a_bytes);
};

struct Entry32
{
    unsigned char pad00[0x20];
};

struct Entry32Array
{
    Entry32* data;
    unsigned int size;
    int capacity;
};

void hkArrayBase_clearAndDeallocate(Entry32Array* a_array, ScrapAllocator* a_allocator)
{
    a_array->size = 0;
    if (a_array->capacity >= 0) {
        a_allocator->Deallocate(a_array->data, (a_array->capacity & 0x3fffffff) * sizeof(Entry32));
    }
    a_array->data = 0;
    a_array->capacity = 0x80000000;
}
}   // namespace f4m_140250170

// @f4 0x140250510
// hkArrayBase<hknpBodyCinfo>::_expandOne   hkarray.inl:361
namespace f4m_140250520 {
// One 0x60-byte record of the array below.  src: reasoned (the record's
// constructor at hknpBodyCinfo_ctor initialises these fields).
struct Element {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A growable block of Element records.  src: reasoned (the growth helper
// hkArrayUtil_reserveMore reads the same three fields).
struct ElementArray {
    Element* data;
    int32_t size;
    uint32_t capacityFlags;
};

void hkArrayUtil_reserveMore(void* allocator, ElementArray* array, uint32_t itemSize);
void hknpBodyCinfo_ctor(Element* element);

// Appends one default-constructed record and returns it.
Element* hkArrayBase_expandOne(ElementArray* array, void* allocator)
{
    if (array->size == (int32_t)(array->capacityFlags & 0x3FFFFFFFu))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Element));

    Element* element = &array->data[array->size];
    if (element)
        hknpBodyCinfo_ctor(element);

    return &array->data[array->size++];
}
}   // namespace f4m_140250520
