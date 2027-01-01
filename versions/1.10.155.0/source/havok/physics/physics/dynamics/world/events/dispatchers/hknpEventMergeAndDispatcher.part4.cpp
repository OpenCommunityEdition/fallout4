#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141774b50
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::~hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141774b60 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774b60)

struct hkMemoryAllocator_141774b60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141774b60 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774b60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774b60*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774b60<Elem_141774b60>;
}   // namespace f4m_141774b60

// @f4 0x141774c20
// hknpEventMergeAndDispatcher::operator delete   hknpeventmergeanddispatcher.h:23
namespace f4m_141774c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpEventMergeAndDispatcher_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141774c30

// @f4 0x141774d30
// hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141774d40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141774d40)

struct hkMemoryAllocator_141774d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141774d40 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141774d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141774d40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141774d40<Elem_141774d40>;
}   // namespace f4m_141774d40

// @f4 0x141774d90
// hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_pushBack   hkarray.inl:274
namespace f4m_141774da0 {
struct IntArray_14177dfd0;

struct Object_141774da0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774da0
{
    Object_141774da0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray_14177dfd0*,uint32_t);

void hkArrayBase_pushBack(EntryArray_141774da0* array, void* lock, const Object_141774da0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_14177dfd0*)array, 0x20);

    Object_141774da0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774da0

// @f4 0x141774e20
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141774e30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774e30)

struct hkMemoryAllocator_141774e30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141774e30 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774e30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774e30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774e30<Elem_141774e30>;
}   // namespace f4m_141774e30

// @f4 0x141774ea0
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141774eb0 {
struct IntArray_14177dfd0;

struct Object_141774eb0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774eb0
{
    Object_141774eb0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_14177dfd0*,uint32_t);

void hkArray_pushBack(EntryArray_141774eb0* array, const Object_141774eb0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_14177dfd0*)array, 0x20);

    Object_141774eb0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774eb0
