#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <Windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a6f1e0
// hkAllocateStack<hknpCharacterProxy::TriggerShape>   hkmemoryrouter.h:372
namespace f4m_141a6f1f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint32_t d[3]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141a6f1f0

// @f4 0x141a6f230
// hkAllocateStack<hkSurfaceConstraintInfo>   hkmemoryrouter.h:372
namespace f4m_141a6f240 {
struct ScratchArena
{
    void* allocator;
    char* allocation;
    int32_t maximumRequest;
    char* cursor;
    char* end;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_2(int32_t count)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * 64 + 127) & ~127;
    char* start = arena->cursor;
    char* next = start + bytes;
    if (bytes <= arena->maximumRequest && next <= arena->end)
    {
        arena->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
}
}   // namespace f4m_141a6f240

// @f4 0x141a6f280
// hkAllocateStack<hkSurfaceConstraintInteraction>   hkmemoryrouter.h:372
namespace f4m_141a6f290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_3(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141a6f290

// @f4 0x141a6f2d0
// hkDeallocateStack<hknpCharacterProxy::TriggerShape>   hkmemoryrouter.h:385
namespace f4m_141a6f2e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa6f2e0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeapa6f2e0* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 12-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_f(void* a_block, int a_count)
{
	int size = (a_count * 12 + 0x7f) & ~0x7f;
	ScrapHeapa6f2e0* heap = static_cast<ScrapHeapa6f2e0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, a_block, aligned);
}
}   // namespace f4m_141a6f2e0

// @f4 0x141a6f340
// hkDeallocateStack<hkSurfaceConstraintInfo>   hkmemoryrouter.h:385
namespace f4m_141a6f350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkSurfaceConstraintInfo {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkSurfaceConstraintInfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141a6f350

// @f4 0x141a6f3b0
// hkDeallocateStack<hkSurfaceConstraintInteraction>   hkmemoryrouter.h:385
namespace f4m_141a6f3c0 {
// src: reasoned name for the per-thread allocator state.
struct ThreadLocalStackAllocator
{
    const void* vtable;
    void* implementation;
    int slabSize;
    char* cursor;
    char* slabEnd;
    char* deferredFreeEnd;
};

extern "C" DWORD hkMemoryRouter_s_memoryRouter;
void hkLifoAllocator_slowBlockFree(ThreadLocalStackAllocator* allocator, void* block, int size);

// src: reasoned name from the size rounding and cursor rewind.
void ReleaseThreadLocalBlocks(char* block, int count)
{
    int size = (count * 16 + 127) & ~127;
    ThreadLocalStackAllocator* allocator =
        static_cast<ThreadLocalStackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && block + alignedSize == allocator->cursor &&
        allocator->deferredFreeEnd != block)
    {
        allocator->cursor = block;
        return;
    }
    hkLifoAllocator_slowBlockFree(allocator, block, alignedSize);
}
}   // namespace f4m_141a6f3c0

// @f4 0x141a6fa40
// hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fa50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fa50

// @f4 0x141a6faa0
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fab0 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// A character-proxy contact record; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct CharacterProxyContact
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct CharacterProxyContactArray
{
	CharacterProxyContact* m_data;   // 0x00
	int m_size;                      // 0x08
	int m_capacityAndFlags;          // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Destroys the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hknpCharacterProxy::Contact,
// hkContainerHeapAllocator>::~hkArray
void hkArray_dtor_2(CharacterProxyContactArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141a6fab0

// @f4 0x141a6fb00
// hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fb10 {
struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct HavokArray
{
    void* elements;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_3();
};

void HavokArray::hkArray_dtor_3()
{
    const int32_t elementSize = 16;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(elements, (capacity & 0x3fffffff) * elementSize);
    }
    elements = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fb10

// @f4 0x141a6fb60
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fb70 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a6fb70

// @f4 0x141a6fbc0
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::~hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fbd0 {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

// An array whose backing block is released in units of 64-byte items.  src: layout read from the call site.
struct Target {
    void* data;          // +0x00
    uint32_t size;       // +0x08
    int32_t capacity;    // +0x0c, high bit set means the block is not owned
};

void hkArray_dtor_5(Target* self) {
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->data, (cap & 0x3fffffff) * 64);
    }
    self->data = nullptr;
    self->capacity = 0x80000000;
}
}   // namespace f4m_141a6fbd0

// @f4 0x141a6fc20
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::~hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a6fc30 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fc30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a6fc30 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fc30 {
    Item141a6fc30* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_6();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fc30::hkArray_dtor_6()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fc30*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fc30)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fc30

// @f4 0x141a6fce0
// hkInplaceArray<hknpCharacterProxyInternals::TriggerHit,4,hkContainerHeapAllocator>::~hkInplaceArray<hknpCharacterProxyInternals::TriggerHit,4,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141a6fcf0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fcf0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a6fcf0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fcf0 {
    Item141a6fcf0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkInplaceArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fcf0::hkInplaceArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fcf0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fcf0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fcf0

// @f4 0x141a6fd40
// hkLocalArray<hknpCharacterProxy::TriggerShape>::~hkLocalArray<hknpCharacterProxy::TriggerShape>   hklocalarray.h:54
namespace f4m_141a6fd50 {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack141a6fd50(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element141a6fd50
{
    char data[0xc];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray141a6fd50
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray141a6fd50() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray141a6fd50 : public hkArray141a6fd50<T>
{
public:
    ~hkLocalArray141a6fd50()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack141a6fd50(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray141a6fd50<Element141a6fd50>;
}   // namespace f4m_141a6fd50

// @f4 0x141a700a0
// hknpCharacterProxy::operator delete   hknpcharacterproxy.h:109
namespace f4m_141a700b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCharacterProxy_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141a700b0

// @f4 0x141a702d0
// hkArrayBase<hknpCharacterProxyListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a702e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a702e0

// @f4 0x141a70330
// hkArrayBase<hknpCharacterProxy::Contact>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70340 {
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
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70340

// @f4 0x141a70390
// hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a703a0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a703a0

// @f4 0x141a703f0
// hkArrayBase<hknpCharacterProxy::TriggerShape>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70400 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141a70400

// @f4 0x141a70440
// hkArrayBase<hkSurfaceConstraintInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a70450 {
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
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a70450

// @f4 0x141a704a0
// hkArrayBase<hkSurfaceConstraintInteraction>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a704b0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_6(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_6(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a704b0

// @f4 0x141a705a0
// hkArrayBase<hknpCharacterProxy::Contact>::_pushBack   hkarray.inl:274
namespace f4m_141a705b0 {
struct Transform
{
    __m128 rotationX;
    __m128 rotationY;
    __m128 rotationZ;
    __m128 translation;
};

struct TransformArray
{
    Transform* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct ArrayAllocator;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, uint32_t entrySize);

void hkArrayBase_pushBack(TransformArray* array, ArrayAllocator* allocator, const Transform& value)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Transform));
    new (array->entries + array->size) Transform(value);
    ++array->size;
}
}   // namespace f4m_141a705b0

// @f4 0x141a70610
// hkArrayBase<hknpCharacterProxy::TriggerShape>::_pushBack   hkarray.inl:274
namespace f4m_141a70620 {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { float t,a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace f4m_141a70620

// @f4 0x141a70680
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_reserve   hkarray.inl:76
namespace f4m_141a70690 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70690

// @f4 0x141a706d0
// hkArrayBase<hkSurfaceConstraintInfo>::_reserve   hkarray.inl:76
namespace f4m_141a706e0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a706e0

// @f4 0x141a70720
// hkArrayBase<hkSurfaceConstraintInteraction>::_reserve   hkarray.inl:76
namespace f4m_141a70730 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70730

// @f4 0x141a70770
// hkArrayBase<hkSurfaceConstraintInfo>::_setSize   hkarray.inl:310
namespace f4m_141a70780 {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141a70780
{
    char data[0x40];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141a70780
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141a70780<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141a70780<Element141a70780>;
}   // namespace f4m_141a70780

// @f4 0x141a707d0
// hkArrayBase<hkSurfaceConstraintInteraction>::_setSize   hkarray.inl:310
namespace f4m_141a707e0 {
// Stand-in for the array this method grows: inline data pointer, element count,
// and a packed capacity word whose low 30 bits hold the real capacity.
struct StageArray {
    void* data;
    int size;
    int capacityFlags;
};

// Grows the backing store of an array to at least minCount elements and writes
// the outcome to *result.  src: call site
extern "C" void* hkArrayUtil_reserve(bool* result, void* allocator, StageArray* array,
                               int minCount, int itemSize);

void hkArrayBase_setSize(StageArray* array, void* allocator, int count)
{
    int capacity = array->capacityFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = capacity + capacity;
        int newCapacity = count < doubled ? doubled : count;
        bool result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, 2 * sizeof(void*));
        array->size = count;
    } else {
        array->size = count;
    }
}
}   // namespace f4m_141a707e0

// @f4 0x141a70860
// hkArrayBase<hknpCharacterProxyListener *>::clear   hkarray.inl:90
namespace f4m_141a70870 {
// hkArrayBase_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70870 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear();
};

void Object_141a70870::hkArrayBase_clear()
{
    value = 0;
}
}   // namespace f4m_141a70870

// @f4 0x141a70870
// hkArrayBase<hknpCharacterProxy::Contact>::clear   hkarray.inl:90
namespace f4m_141a70880 {
// hkArrayBase_clear_2: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70880 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_2();
};

void Object_141a70880::hkArrayBase_clear_2()
{
    value = 0;
}
}   // namespace f4m_141a70880

// @f4 0x141a70880
// hkArrayBase<hknpCharacterProxyInternals::TriggerHit>::clear   hkarray.inl:90
namespace f4m_141a70890 {
// hkArrayBase_clear_3: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a70890 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_3();
};

void Object_141a70890::hkArrayBase_clear_3()
{
    value = 0;
}
}   // namespace f4m_141a70890

// @f4 0x141a70890
// hkArrayBase<hknpCharacterProxy::TriggerShape>::clear   hkarray.inl:90
namespace f4m_141a708a0 {
// hkArrayBase_clear_4: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708a0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_4();
};

void Object_141a708a0::hkArrayBase_clear_4()
{
    value = 0;
}
}   // namespace f4m_141a708a0

// @f4 0x141a708a0
// hkArrayBase<hkSurfaceConstraintInfo>::clear   hkarray.inl:90
namespace f4m_141a708b0 {
// hkArrayBase_clear_5: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708b0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_5();
};

void Object_141a708b0::hkArrayBase_clear_5()
{
    value = 0;
}
}   // namespace f4m_141a708b0

// @f4 0x141a708b0
// hkArrayBase<hkSurfaceConstraintInteraction>::clear   hkarray.inl:90
namespace f4m_141a708c0 {
// hkArrayBase_clear_6: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a708c0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_6();
};

void Object_141a708c0::hkArrayBase_clear_6()
{
    value = 0;
}
}   // namespace f4m_141a708c0

// @f4 0x141a708c0
// hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a708d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a708d0

// @f4 0x141a70920
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70930 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70930

// @f4 0x141a70980
// hkArray<hknpCharacterProxyInternals::TriggerHit,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70990 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a70990 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a70990 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a70990 {
    Item141a70990* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_3();
};

// hkArray::clearAndDeallocate.
void HavokArray141a70990::hkArray_clearAndDeallocate_3()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a70990*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a70990)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a70990

// @f4 0x141a709e0
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a709f0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a709f0

// @f4 0x141a70a40
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70a50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_5(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70a50

// @f4 0x141a70aa0
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a70ab0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_6(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a70ab0

// @f4 0x141a70d00
// hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a70d10 {
// hkArray_pushBack: appends a 4x4 matrix to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Matrix44
{
    __m128 rows[4];
};

struct MatrixArray
{
    void hkArray_pushBack(const Matrix44& a_value);

    Matrix44* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, MatrixArray* a_array, unsigned int a_elementSize);

void MatrixArray::hkArray_pushBack(const Matrix44& a_value)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x40);
    }
    new (data + size) Matrix44(a_value);
    ++size;
}
}   // namespace f4m_141a70d10

// @f4 0x141a70d70
// hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a70d80 {
// One 12-byte stored element.  src: reasoned name
struct Element
{
    uint32_t a;   // +0x00
    uint32_t b;   // +0x04
    uint32_t c;   // +0x08
};

// The array: data, element count and the packed capacity-and-flags word.
// src: reasoned name
struct Array
{
    Element* data;             // +0x00
    int32_t  count;            // +0x08
    int32_t  capacityAndFlags; // +0x0c
};

// Grows the array to hold one more element.  src: reasoned name
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t elementSize);

// The array allocator singleton.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Appends one element to the array.  src: reasoned name
void hkArray_pushBack_2(Array* self, const Element* value)
{
    if (self->count == (self->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 0xc);

    Element* element = &self->data[self->count];
    if (element != NULL)
    {
        element->a = value->a;
        element->b = value->b;
        element->c = value->c;
    }
    ++self->count;
}
}   // namespace f4m_141a70d80

// @f4 0x141a70e30
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a70e40 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a70e40

// @f4 0x141a70f00
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a70f10 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkSurfaceConstraintInfo));
    }
    m_size = n;
}
}   // namespace f4m_141a70f10

// @f4 0x141a70f60
// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141a70f70 {
// src: PDB 1.10.155
struct hkArrayBase_hkSurfaceConstraintInteraction {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

// src: PDB 1.10.155
struct hkResult {
    uint32_t code;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void hkArray_setSize(hkArrayBase_hkSurfaceConstraintInteraction* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, &thisPtr->m_data, newCapacity, 16);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace f4m_141a70f70
