#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e4f220
// hkAllocateStack<hclDualQuaternion>   hkmemoryrouter.h:372
namespace f4m_141e4f230 {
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

struct Elem { uint64_t d[4]; };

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
}   // namespace f4m_141e4f230

// @f4 0x141e4f270
// hkDeallocateStack<hclDualQuaternion>   hkmemoryrouter.h:385
namespace f4m_141e4f280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

struct Stack_141e4f280
{
    char pad00[0x10];
    int limit;                  // 0x10
    int pad14;
    char* top;                  // 0x18
    char pad20[0x08];
    char* base;                 // 0x28
};

void hkLifoAllocator_slowBlockFree(Stack_141e4f280* stack, void* block, int size);

void hkDeallocateStack_f(char* block, int count)
{
    int size = (count * 32 + 0x7f) & 0xffffff80;
    Stack_141e4f280* stack = (Stack_141e4f280*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size <= stack->limit && block + aligned == stack->top && stack->base != block)
    {
        stack->top = block;
        return;
    }
    hkLifoAllocator_slowBlockFree(stack, block, aligned);
}
}   // namespace f4m_141e4f280

// @f4 0x141e5ee50
// hkArray<hclDualQuaternion,hkContainerHeapAllocator>::~hkArray<hclDualQuaternion,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e5ee60 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e5ee60

// @f4 0x141e5ef80
// hkLocalArray<hkMatrix4f>::~hkLocalArray<hkMatrix4f>   hklocalarray.h:54
namespace f4m_141e5ef90 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the small-block threshold, the bump pointer and
// the block that must not be collapsed.  src: reasoned name (ScrapHeap vtable)
struct ScrapHeap
{
    uint8_t m_auGap00[8];      // 0x00
    void* m_pOwner;            // 0x08
    int32_t m_iThreshold;      // 0x10
    uint8_t m_auGap14[4];      // 0x14
    void* m_pBump;             // 0x18
    uint8_t m_auGap20[8];      // 0x20
    void* m_pKeepBlock;        // 0x28
};

// The heap allocator the large blocks come from.  src: reasoned name
struct MainAllocator
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Free(void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, uint32_t size);

// A two-buffer block: a scrap-heap array and, when it outgrows the heap, a
// large array from the main allocator.  src: reasoned name
struct ScrapBuffer
{
    void* m_pLarge;        // 0x00
    uint32_t m_uiSize;     // 0x08
    uint32_t m_uiCapacity; // 0x0c (bit 31: no large array)
    void* m_pScrap;        // 0x10
    uint32_t m_uiCount;    // 0x18
};

// src: reasoned name — returns both arrays and resets the block to empty.
void ScrapBuffer_Release(ScrapBuffer* self)
{
    void* pScrap = self->m_pScrap;
    if (pScrap == self->m_pLarge)
        self->m_uiSize = 0;

    int32_t size = (self->m_uiCount * 64 + 0x7f) & ~0x7f;

    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0xf) & ~0xf;
    if (size > heap->m_iThreshold
        || (char*)pScrap + aligned != (char*)heap->m_pBump
        || heap->m_pKeepBlock == pScrap)
    {
        hkLifoAllocator_slowBlockFree(heap, pScrap, aligned);
    }
    else
    {
        heap->m_pBump = pScrap;
    }

    self->m_uiSize = 0;

    if ((int32_t)self->m_uiCapacity >= 0)
        ((MainAllocator*)hkContainerHeapAllocator_s_alloc)->Free(self->m_pLarge, (uint32_t)((uint64_t)(self->m_uiCapacity & 0x3fffffff) * 64));

    self->m_pLarge = 0;
    self->m_uiCapacity = 0x80000000;
}
}   // namespace f4m_141e5ef90

// @f4 0x141e5f160
// hkArrayBase<hclSkinOperator::BoneInfluence>::operator[]   hkarray.inl:20
namespace f4m_141e5f170 {
// Returns the address of 16-bit entry `index` of the array the object points to.
int16_t* hkArrayBase_op_at(int16_t** array, int index)
{
    return *array + index;
}
}   // namespace f4m_141e5f170

// @f4 0x141e5f1a0
// hkArrayBase<hclDualQuaternion>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e5f1b0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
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
}   // namespace f4m_141e5f1b0

// @f4 0x141e5fb60
// hkArray<hclDualQuaternion,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e5fb70 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e5fb70
