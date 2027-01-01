#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <cstdint>
#include <Windows.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141f16ee0
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollecti   hkarray.inl:533
namespace f4m_141f16ef0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f16ef0

// @f4 0x141f17110
// hkInplaceArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,128,hkContainerHeapAllocator>::~hkInplaceArray<hkHandle<unsigned int,536870911,hkcdPlanarGeome   hkarray.h:389
namespace f4m_141f17120 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17120)

struct hkMemoryAllocator_141f17120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f17120 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f17120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f17120*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f17120<Elem_141f17120>;
}   // namespace f4m_141f17120

// @f4 0x141f173b0
// hkRefPtr<hkcdPlanarGeometry::VertexStorage>::~hkRefPtr<hkcdPlanarGeometry::VertexStorage>   hkrefptr.inl:61
namespace f4m_141f173c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f173c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f173c0();
};

hkRefPtr_141f173c0::~hkRefPtr_141f173c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f173c0

// @f4 0x141f17410
// hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr<hkcdPlanarGeometryPlanesCollection>   hkrefptr.inl:61
namespace f4m_141f17420 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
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
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};

// src: PC_PDB_2019 0x141f17420
template <>
hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace f4m_141f17420

// @f4 0x141f17640
// hkcdPlanarGeometry::operator delete   hkcdplanargeometry.h:22
namespace f4m_141f17650 {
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

void hkcdPlanarGeometry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f17650

// @f4 0x141f176d0
// hkRefPtr<hkcdPlanarGeometry::VertexStorage>::operator=   hkrefptr.inl:109
namespace f4m_141f176e0 {
// src: PC_PDB_2019 0x141f176e0

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue + 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);
    }

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

namespace hkcdPlanarGeometry
{
    // The planar geometry's vertex storage; only the base reference handling is used here.
    struct VertexStorage : public hkReferencedObject
    {
    };
}

// A counted pointer to a Havok object.
template <typename T>
class hkRefPtr
{
public:
    void operator=(T* e);

    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e != 0)
        e->addReference();
    if (m_pntr != 0)
        m_pntr->removeReference();
    m_pntr = e;
}

template class hkRefPtr<hkcdPlanarGeometry::VertexStorage>;
}   // namespace f4m_141f176e0

// @f4 0x141f17b40
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f17b50 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17b50)

struct hkMemoryAllocator_141f17b50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f17b50 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f17b50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f17b50& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f17b50<Elem_141f17b50>;
}   // namespace f4m_141f17b50

// @f4 0x141f17e50
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141f17e60 {
struct HashSlot_141f17e60
{
    uint32_t value;
};

struct HashTable_141f17e60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141f17e60* slot, void* key, HashTable_141f17e60* table, int capacity, int mode);

HashSlot_141f17e60* hkArrayBase_reserve(HashTable_141f17e60* table, HashSlot_141f17e60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f17e60

// @f4 0x141f17fa0
// hkArrayBase<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141f17fb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f17fb0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f17fb0
template <>
void hkArrayBase<Elem_141f17fb0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f17fb0)));
    }
    m_size = n;
}
}   // namespace f4m_141f17fb0

// @f4 0x141f198f0
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f19900 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19900)

struct hkMemoryAllocator_141f19900 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f19900 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f19900 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f19900*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f19900<Elem_141f19900>;
}   // namespace f4m_141f19900

// @f4 0x141f20f20
// hkArray<hkHandle<unsigned int,536870911,hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f20f30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f20f30 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f20f30 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f20f30
template <>
void hkArray<Elem_141f20f30, Alloc_141f20f30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f20f30::get(), this, newCap, static_cast<int>(sizeof(Elem_141f20f30)));
    }
    m_size = n;
}
}   // namespace f4m_141f20f30
