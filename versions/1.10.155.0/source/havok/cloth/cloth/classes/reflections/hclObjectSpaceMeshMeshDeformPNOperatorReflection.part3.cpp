#include "f4_common.h"
#include <limits.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfd0d0
// hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd0e0 {
struct _141dfd0e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dfd0e0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd0e0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd0e0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd0e0

// @f4 0x141dfd140
// hkArray<hclObjectSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd150 {
// Empties a Havok array of 256-byte elements and gives its buffer back to the container heap allocator (unless the
// buffer is not owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct Element256
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct Element256Array
{
	void hkArray_dtor();

	Element256* data;           // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void Element256Array::hkArray_dtor()
{
	size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
		allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(Element256)));
	}
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd150

// @f4 0x141dfd1a0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd1b0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd1b0

// @f4 0x141dfd200
// hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd210 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfd210

// @f4 0x141dfd260
// hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd270 {
struct _141dfd270_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dfd270_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd270_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd270_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd270

// @f4 0x141dfd2d0
// hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfd2e0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd2e0

// @f4 0x141dfd630
// hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd640 {
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(BlockAllocator* allocator);
};

void ArrayStorage::hkArrayBase_clearAndDeallocate(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 0xe0u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfd640

// @f4 0x141dfd690
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd6a0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_2(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd6a0

// @f4 0x141dfd6f0
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd700 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_3(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd700

// @f4 0x141dfd750
// hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd760 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfd760

// @f4 0x141dfd7b0
// hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd7c0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hclObjectSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct ThreeBlendEntryBlock {
        uint8_t data[0xB0];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclObjectSpaceDeformer::ThreeBlendEntryBlock)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfd7c0

// @f4 0x141dfd810
// hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfd820 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_5(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd820

// @f4 0x141dfd8d0
// hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfd8e0 {
struct _141dfd8e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dfd8e0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfd8e0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfd8e0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xe0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfd8e0

// @f4 0x141dfd940
// hkArray<hclObjectSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfd950 {
// Storage of a dynamic array: element pointer, element count, and capacity with flag bits in the top two bits.
// src: reasoned from the layout
struct BSTArrayStorage {
    void* data;
    uint32_t count;
    uint32_t capacityAndFlags;
};

// Global heap manager that owns the engine's allocation blocks. Only the fifth table entry is used here.
class BSHeapManager {
public:
    virtual ~BSHeapManager();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* block, uint32_t size);
    virtual void Reserved3();
    virtual void Release(void* block, uint32_t sizeKey);
};

extern void* hkContainerHeapAllocator_s_alloc;

// Empties the array and releases its block unless the top capacity bit is set.
void hkArray_clearAndDeallocate(BSTArrayStorage* array)
{
    array->count = 0;
    if (!(array->capacityAndFlags & 0x80000000)) {
        uint32_t capacity = array->capacityAndFlags;
        reinterpret_cast<BSHeapManager*>(&hkContainerHeapAllocator_s_alloc)->Release(array->data, (capacity & 0x3fffffff) * 256u);
    }
    array->data = nullptr;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd950

// @f4 0x141dfd9a0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfd9b0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfd9b0

// @f4 0x141dfda00
// hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfda10 {
struct EntryAllocator
{
    virtual void ReserveSlot();
    virtual void CommitSlot();
    virtual void AllocateBlock();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern EntryAllocator hkContainerHeapAllocator_s_alloc;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void hkArray_clearAndDeallocate_3();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    EntryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::hkArray_clearAndDeallocate_3()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        FreeEntries(entries, (flags & 0x3fffffff) * 64);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace f4m_141dfda10

// @f4 0x141dfda60
// hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfda70 {
struct _141dfda70_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dfda70_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dfda70_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dfda70_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xb0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dfda70

// @f4 0x141dfdad0
// hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfdae0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdae0
