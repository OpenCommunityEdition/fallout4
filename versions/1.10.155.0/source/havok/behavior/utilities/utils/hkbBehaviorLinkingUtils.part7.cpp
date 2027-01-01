#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <limits.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1418b57c0
// hkArrayUtil::construct<hkbBehaviorLinkingUtils::BundleBindingInfo>   hkarrayutil.inl:15
namespace f4m_1418b57d0 {
struct hkStringMapOperations {};

extern void hkCachedHashMap_ctor(uint64_t, hkStringMapOperations);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkCachedHashMap_ctor((uint64_t)(argument1 + 8), hkStringMapOperations());
      }
      argument1 = argument1 + 0x20;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1418b57d0

// @f4 0x1418b5920
// hkArrayUtil::destruct<hkbBehaviorLinkingUtils::BundleBindingInfo>   hkarrayutil.inl:66
namespace f4m_1418b5930 {
void hkCachedHashMap_dtor(void* entry);

struct Entry_1418b5930 {
    char unk00[0x20];
};

struct Table_1418b5930 {
    uint64_t unk00;
    Entry_1418b5930 entries[1];
};

void hkArrayUtil_destruct(Table_1418b5930* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkCachedHashMap_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_1418b5930

// @f4 0x1418b5980
// hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>   hkmemoryrouter.h:372
namespace f4m_1418b5990 {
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
}   // namespace f4m_1418b5990

// @f4 0x1418b59d0
// hkDeallocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>   hkmemoryrouter.h:385
namespace f4m_1418b59e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct Entry20 {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_f(Entry20* block, int count)
{
    int size = (count * (int)sizeof(Entry20) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace f4m_1418b59e0

// @f4 0x1418b5bb0
// hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *,hkContainerHeapAllocator>::hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1418b5bc0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_1418b5bc0 {
    bool value;
};

void hkCachedHashMap_ctor(void* object, Tag_1418b5bc0 tag);

// src: reasoned; hkCachedHashMap_ctor with a value-initialized tag argument, returning the object. Name unknown.
void* hkStringMap_ctor(void* object)
{
    hkCachedHashMap_ctor(object, Tag_1418b5bc0());
    return object;
}
}   // namespace f4m_1418b5bc0

// @f4 0x1418b5bd0
// hkbBehaviorLinkingUtils::BundleBindingInfo::BundleBindingInfo
namespace f4m_1418b5be0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_1418b5bc0 {
    bool value;
};

void hkCachedHashMap_ctor(void* object, Tag_1418b5bc0 tag);

struct Object_1418b5be0 {
    void* unk00;     // 00
    char member[8];  // 08
};

// src: reasoned; hkCachedHashMap_ctor on the +8 member with a value-initialized tag, returning the object. Name unknown.
Object_1418b5be0* hkbBehaviorLinkingUtils_BundleBindingInfo_ctor(Object_1418b5be0* object)
{
    hkCachedHashMap_ctor(object->member, Tag_1418b5bc0());
    return object;
}
}   // namespace f4m_1418b5be0

// @f4 0x1418b5c40
// hkArray<hkbBehaviorGraph *,hkContainerHeapAllocator>::~hkArray<hkbBehaviorGraph *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418b5c50 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor();
};

void BufferStub::hkArray_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418b5c50

// @f4 0x1418b5ca0
// hkArray<hkbNode *,hkContainerTempAllocator>::~hkArray<hkbNode *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1418b5cb0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_2();
};

void BufferStub::hkArray_dtor_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418b5cb0

// @f4 0x1418b5d00
// hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo,hkContainerHeapAllocator>::~hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418b5d10 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct EntryStorage
{
    void* buffer;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Entry
{
    void* key;
    EntryStorage storage;
    void* metadata;
};

void hkCachedHashMap_dtor(EntryStorage* storage);

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_3();
};

void EntryArray::hkArray_dtor_3()
{
    Entry* data = entries;
    for (int32_t index = count - 1; index >= 0; --index)
        hkCachedHashMap_dtor(&data[index].storage);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418b5d10

// @f4 0x1418b5f20
// hkPointerMap<hkbBehaviorGraph *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbBehaviorGraph *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1418b5f30 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1418b5f30

// @f4 0x1418b6190
// hkbBehaviorLinkingUtils::BundleBindingInfo::operator delete   hkbbehaviorlinkingutils.h:211
namespace f4m_1418b61a0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbBehaviorLinkingUtils_BundleBindingInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1418b61a0

// @f4 0x1418b6220
// hkRefPtr<hkbAssetBundle>::operator=   hkrefptr.inl:109
namespace f4m_1418b6230 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1418b6230

// @f4 0x1418b6330
// hkbBehaviorLinkingUtils::BundleBindingInfo::`scalar deleting destructor'
namespace f4m_1418b6340 {
// Destroys the member embedded at self+8.  src: reasoned name
extern "C" void hkCachedHashMap_dtor(void* member);

// The TLS slot holding this thread's data block.  src: reasoned name
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// Reads a thread's TLS value.  src: import (__imp_TlsGetValue)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The per-thread memory manager reached through TLS.  src: reasoned name
struct ThreadData {
    char pad00[0x58];
    void* manager;  // 0x58
};

// The manager's third virtual slot releases a block.  src: reasoned name
class ThreadMemoryManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void Free(void* block, uint32_t size);  // 0x10
};

// The object being deleted: the member at 0x08.  src: reasoned name
struct DeletableObject {
    char pad00[8];
    char member[1];  // 0x08
};

// Destroys the member and returns the object to this thread's heap when the delete flag is set.  src: reasoned name
void* DeletableObject_Delete(DeletableObject* self, uint32_t flags)
{
    hkCachedHashMap_dtor(self->member);

    if ((flags & 1) != 0 && self != NULL)
    {
        ThreadData* thread = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((ThreadMemoryManager*)thread->manager)->Free(self, 0x20);
    }

    return self;
}
}   // namespace f4m_1418b6340

// @f4 0x1418b63e0
// hkArrayBase<hkbBehaviorGraph *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418b63f0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418b63f0

// @f4 0x1418b6440
// hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418b6450 {
// src: PC_PDB_2019 0x1418b6450
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct hkContainerHeapAllocator : hkMemoryAllocator
{
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

struct Elem_1418b6450
{
	char m_pad[8];
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
};

template <typename T>
class hkArrayBase_1418b6450
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418b6450
template <typename T>
void hkArrayBase_1418b6450<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_1418b6450<Elem_1418b6450>;
}   // namespace f4m_1418b6450

// @f4 0x1418b65f0
// hkArrayBase<hkbBehaviorGraph *>::_pushBack   hkarray.inl:274
namespace f4m_1418b6600 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBehaviorGraph;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418b6600
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBehaviorGraph*>::_pushBack(hkMemoryAllocator& alloc, hkbBehaviorGraph* const& t);
}   // namespace f4m_1418b6600

// @f4 0x1418b6840
// hkArrayBase<hkRefPtr<hkbAssetBundle> >::_reserve   hkarray.inl:76
namespace f4m_1418b6850 {
struct HashSlot_1418b67b0;
struct HashTable_1418b67b0;

struct HashSlot_1418b6850
{
    uint32_t value;
};

struct HashTable_1418b6850
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418b67b0*,void*,HashTable_1418b67b0*,int,int);

HashSlot_1418b6850* hkArrayBase_reserve_2(HashTable_1418b6850* table, HashSlot_1418b6850* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418b67b0*)slot, key, (HashTable_1418b67b0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418b6850

// @f4 0x1418b6890
// hkArrayBase<hkRefPtr<hkbAssetBundle> >::_setSize   hkarray.inl:310
namespace f4m_1418b68a0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1418b68a0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbAssetBundle : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkbAssetBundle> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1418b68a0

// @f4 0x1418b6990
// hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::clear   hkarray.inl:90
namespace f4m_1418b69a0 {
// src: PC_PDB_2019 0x0x1418b69a0
struct hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x1418b69a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_1418b69a0
{
	char m_pad[8];
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

	~Elem_1418b69a0() throw() {}
};

template <typename T>
class hkArrayBase_1418b69a0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase_1418b69a0<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase_1418b69a0<Elem_1418b69a0>;
}   // namespace f4m_1418b69a0

// @f4 0x1418b69f0
// hkArray<hkbBehaviorGraph *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418b6a00 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418b6a00)

struct hkMemoryAllocator_1418b6a00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418b6a00 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418b6a00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418b6a00*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418b6a00<Elem_1418b6a00>;
}   // namespace f4m_1418b6a00

// @f4 0x1418b6a50
// hkArray<hkbNode *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418b6a60 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418b6a60)

struct hkMemoryAllocator_1418b6a60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418b6a60 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418b6a60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418b6a60*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418b6a60<Elem_1418b6a60>;
}   // namespace f4m_1418b6a60

// @f4 0x1418b6ab0
// hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418b6ac0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;               // 0x00
    int m_numElems;             // 0x08
    int m_hashMod;              // 0x0c
    char pad10[8];
};

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        void* m_key;                                                        // 0x00
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x08
    };
};

template <class T, class Alloc>
struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clearAndDeallocate();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x1418b6ac0
template <class T, class Alloc>
void hkArray<T, Alloc>::clearAndDeallocate()
{
    T* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~T();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Alloc::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template struct hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>;
}   // namespace f4m_1418b6ac0

// @f4 0x1418b6c80
// hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *,hkContainerHeapAllocator>::get   hkstringmap.h:93
namespace f4m_1418b6c90 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

struct hkStringMapOperations
{
};

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* out) const;

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

template<typename V, typename Allocator>
class hkStringMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1418b6c90
    hkResult get(const char* key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo;
};

typedef hkbBehaviorLinkingUtils::BundleBindingInfo* BundleBindingInfoPtr;

template hkResult hkStringMap<BundleBindingInfoPtr, hkContainerHeapAllocator>::get(const char* key, BundleBindingInfoPtr* out) const;
}   // namespace f4m_1418b6c90

// @f4 0x1418b6da0
// hkPointerMap<hkbBehaviorGraph *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_1418b6db0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey(void*, void*, void*);

void* hkPointerMap_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1418b6db0

// @f4 0x1418b6e80
// hkArray<hkbBehaviorGraph *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418b6e90 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1418b6e90

// @f4 0x1418b7110
// hkArray<hkRefPtr<hkbAssetBundle>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418b7120 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    __forceinline ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkResult { hkResult() {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    template <typename T>
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    template <typename T>
    static __forceinline void construct(T* p, int n) {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};
template <typename T, typename Allocator>
class hkArray {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbAssetBundle : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418b7120
template <>
void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    hkArrayUtil::destruct(m_data + size, m_size - size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace f4m_1418b7120
