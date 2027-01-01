#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a88030
// hkxMesh::hkxMesh   hkxmesh.cpp:14
namespace f4m_141a88040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e01cf8[];

Object* hkxMesh_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e01cf8;
    return apArg1;
}
}   // namespace f4m_141a88040

// @f4 0x141a881c0
// hkxMesh::collectVertexPositions   hkxmesh.cpp:23
namespace f4m_141a881d0 {
struct ItemList_141a881d0 {
    uint64_t unk00;
    uint64_t unk08;
    void** items;
    int count;
};

void hkxMeshSection_collectVertexPositions(void* item, void* arg);

void hkxMesh_collectVertexPositions(ItemList_141a881d0* list, void* arg)
{
    for (int i = 0; i < list->count; ++i) {
        hkxMeshSection_collectVertexPositions(list->items[i], arg);
    }
}
}   // namespace f4m_141a881d0

// @f4 0x141a88470
// hkxMesh::removeUserChannel   hkxmesh.cpp:71
namespace f4m_141a88480 {
class hkxMeshSection : public hkReferencedObject
{
public:
    uint8_t unk10[0x20];
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannels;
};

class hkxMesh : public hkReferencedObject
{
public:
    void removeUserChannel(int userChannelIndex);

    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannelInfos;
};

// src: PC_PDB_2019 0x141a88480
void hkxMesh::removeUserChannel(int userChannelIndex)
{
    if (userChannelIndex >= 0 && userChannelIndex < m_userChannelInfos.getSize())
    {
        m_userChannelInfos.removeAt(userChannelIndex);
        for (int i = m_sections.getSize() - 1; i >= 0; --i)
            m_sections[i]->m_userChannels.removeAt(userChannelIndex);
    }
}
}   // namespace f4m_141a88480

// @f4 0x141a885f0
// hkArrayUtil::destruct<hkRefPtr<hkxMesh::UserChannelInfo> >   hkarrayutil.inl:66
namespace f4m_141a88600 {
// hkArrayUtil_destruct: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141a88600

// @f4 0x141a88670
// hkArrayUtil::destruct<hkRefPtr<hkxMeshSection> >   hkarrayutil.inl:66
namespace f4m_141a88680 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141a88680

// @f4 0x141a88730
// hkArray<hkRefPtr<hkxMesh::UserChannelInfo>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxMesh::UserChannelInfo>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a88740 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxMesh
{
public:
    class UserChannelInfo;
};

class hkxMesh::UserChannelInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a88740
template <>
hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a88740

// @f4 0x141a88800
// hkArray<hkRefPtr<hkxMeshSection>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxMeshSection>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a88810 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxMeshSection : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a88810
template <>
hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a88810

// @f4 0x141a888f0
// hkRefPtr<hkxMesh::UserChannelInfo>::~hkRefPtr<hkxMesh::UserChannelInfo>   hkrefptr.inl:61
namespace f4m_141a88900 {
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

struct hkRefPtr_141a88900 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a88900();
};

hkRefPtr_141a88900::~hkRefPtr_141a88900() {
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
}   // namespace f4m_141a88900

// @f4 0x141a88950
// hkRefPtr<hkxMeshSection>::~hkRefPtr<hkxMeshSection>   hkrefptr.inl:61
namespace f4m_141a88960 {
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

struct hkRefPtr_141a88960 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a88960();
};

hkRefPtr_141a88960::~hkRefPtr_141a88960() {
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
}   // namespace f4m_141a88960

// @f4 0x141a889d0
// hkxMesh::operator delete   hkxmesh.h:26
namespace f4m_141a889e0 {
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

void hkxMesh_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a889e0

// @f4 0x141a88a70
// hkRefPtr<hkxMesh::UserChannelInfo>::`scalar deleting destructor'
namespace f4m_141a88a80 {
// src: PC_PDB_2019 0x141a88a80

struct hkRefObj_141a88a80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a88a80 {
    hkRefObj_141a88a80* m_pntr;
};

hkRefPtr_141a88a80* target_141a88a80(hkRefPtr_141a88a80* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a88a80

// @f4 0x141a88ae0
// hkRefPtr<hkxMeshSection>::`scalar deleting destructor'
namespace f4m_141a88af0 {
// src: PC_PDB_2019 0x141a88af0

struct hkRefObj_141a88af0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a88af0 {
    hkRefObj_141a88af0* m_pntr;
};

hkRefPtr_141a88af0* target_141a88af0(hkRefPtr_141a88af0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a88af0

// @f4 0x141a88b50
// hkxMesh::`scalar deleting destructor'
namespace f4m_141a88b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

// Array storage {data, size, capacityAndFlags}; the element types are not needed here.
struct hkArrayStorage {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxMesh : public hkReferencedObject {
public:
    virtual ~hkxMesh();
    void* hkxMesh_scalar_deleting_destructor(unsigned int flags);

    hkArrayStorage m_sections;          // 10
    hkArrayStorage m_userChannelInfos;  // 20
};

// hkxMesh::`scalar deleting destructor' (src: PC_PDB_2019 0x141a88b60)
void* hkxMesh::hkxMesh_scalar_deleting_destructor(unsigned int flags)
{
    this->hkxMesh::~hkxMesh();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkxMesh));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141a88b60

// @f4 0x141a88bb0
// hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a88bc0 {
struct hkReferencedObject_141a88bc0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a88bc0 {
    const hkReferencedObject_141a88bc0* m_pntr;
    ~hkRefPtr_141a88bc0() {
        const hkReferencedObject_141a88bc0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141a88bc0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141a88bc0 {
    hkRefPtr_141a88bc0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a88bc0& alloc);
};

// src: PC_PDB_2019 0x141a88bc0
void hkArrayBase_141a88bc0::_clearAndDeallocate(hkMemoryAllocator_141a88bc0& alloc) {
    hkRefPtr_141a88bc0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a88bc0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141a88bc0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141a88bc0

// @f4 0x141a88c80
// hkArrayBase<hkRefPtr<hkxMeshSection> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a88c90 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkxMeshSection : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the elements and frees the buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141a88c90
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    T* array = m_data;
    for (int i = m_size - 1; i >= 0; i--)
        array[i].~T();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkRefPtr<hkxMeshSection> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141a88c90

// @f4 0x141a88d50
// hkArrayBase<hkGeometry::Triangle>::_insertAt   hkarray.inl:400
namespace f4m_141a88d60 {
class hkMemoryAllocator {};

class hkGeometry {
public:
    struct Triangle;
};

template <class T>
class hkArrayBase {
public:
    void _insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert);

    void _spliceInto(hkMemoryAllocator& alloc, int index, int count, const T* p, int numtoinsert);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert)
{
    _spliceInto(alloc, index, 0, p, numtoinsert);
}

// src: PC_PDB_2019 0x141a88d60
template void hkArrayBase<hkGeometry::Triangle>::_insertAt(hkMemoryAllocator& alloc, int index,
                                                            const hkGeometry::Triangle* p, int numtoinsert);
}   // namespace f4m_141a88d60

// @f4 0x141a88d70
// hkArrayBase<hkVector4f>::_insertAt   hkarray.inl:400
namespace f4m_141a88d80 {
class hkMemoryAllocator;
class hkVector4f { public: float v[4]; };

template <class T> class hkArrayBase
{
public:
	void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert);
	void _insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a88d80
template <>
void hkArrayBase<hkVector4f>::_insertAt(hkMemoryAllocator& alloc, int index, const hkVector4f* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}
}   // namespace f4m_141a88d80

// @f4 0x141a88d90
// hkArrayBase<hkxMaterial *>::_pushBack   hkarray.inl:274
namespace f4m_141a88da0 {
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

class hkxMaterial;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a88da0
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

template void hkArrayBase<hkxMaterial*>::_pushBack(hkMemoryAllocator& alloc, hkxMaterial* const& t);
}   // namespace f4m_141a88da0

// @f4 0x141a88de0
// hkArrayBase<hkGeometry::Triangle>::_spliceInto   hkarray.inl:382
namespace f4m_141a88df0 {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141a88df0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometry { 
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
} 

template void hkArrayBase<hkGeometry::Triangle>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkGeometry::Triangle const* p, int numtoinsert);
}   // namespace f4m_141a88df0

// @f4 0x141a88ed0
// hkArrayBase<hkVector4f>::_spliceInto   hkarray.inl:382
namespace f4m_141a88ee0 {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141a88ee0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

template void hkArrayBase<hkVector4f>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkVector4f const* p, int numtoinsert);
}   // namespace f4m_141a88ee0

// @f4 0x141a88fa0
// hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo> >::clear   hkarray.inl:90
namespace f4m_141a88fb0 {
struct hkReferencedObject_141a88fb0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a88fb0 {
    const hkReferencedObject_141a88fb0* m_pntr;
    ~hkRefPtr_141a88fb0() {
        const hkReferencedObject_141a88fb0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a88fb0 {
    hkRefPtr_141a88fb0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a88fb0
void hkArrayBase_141a88fb0::clear() {
    hkRefPtr_141a88fb0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a88fb0();
    }
    m_size = 0;
}
}   // namespace f4m_141a88fb0

// @f4 0x141a89050
// hkArrayBase<hkRefPtr<hkxMeshSection> >::clear   hkarray.inl:90
namespace f4m_141a89060 {
struct hkReferencedObject_141a89060 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a89060 {
    const hkReferencedObject_141a89060* m_pntr;
    ~hkRefPtr_141a89060() {
        const hkReferencedObject_141a89060* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a89060 {
    hkRefPtr_141a89060* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a89060
void hkArrayBase_141a89060::clear() {
    hkRefPtr_141a89060* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a89060();
    }
    m_size = 0;
}
}   // namespace f4m_141a89060

// @f4 0x141a89100
// hkArray<hkRefPtr<hkxMesh::UserChannelInfo>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a89110 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxMesh
{
public:
    class UserChannelInfo;
};

class hkxMesh::UserChannelInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a89110
template <>
void hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkxMesh::UserChannelInfo>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a89110

// @f4 0x141a891d0
// hkArray<hkRefPtr<hkxMeshSection>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a891e0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkxMeshSection : public hkReferencedObject
{
};

struct hkRefPtr_hkxMeshSection
{
    hkxMeshSection* m_pntr;
    ~hkRefPtr_hkxMeshSection() throw()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
};

struct hkArray_141a891e0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_clearAndDeallocate();

    hkRefPtr_hkxMeshSection* m_data;    // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray_141a891e0::hkArray_clearAndDeallocate()
{
    hkRefPtr_hkxMeshSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMeshSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 8);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a891e0

// @f4 0x141a89340
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_141a89350 {
// src: PC_PDB_2019 0x141a89350

// The heap allocator singleton the array helpers are handed.
extern char hkContainerHeapAllocator_s_alloc;

void hkArrayBase_insertAt(void* array, void* allocator, int i, const void* elements, int numElems);

void hkArray_insertAt(void* array, int i, const void* elements, int numElems)
{
    hkArrayBase_insertAt(array, &hkContainerHeapAllocator_s_alloc, i, elements, numElems);
}
}   // namespace f4m_141a89350

// @f4 0x141a89360
// hkArray<hkVector4f,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_141a89370 {
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayBase_insertAt_2(void* a_array, hkContainerHeapAllocator* a_allocator, int a_index, void* a_elements, int a_count);

class hkVector4f {
  __m128 m_quad;
};

// src: PC_PDB_2019 0x141a89370
struct hkArray_141a89370 {
  void insertAt(int i, hkVector4f const* a, int numElems);
};

void hkArray_141a89370::insertAt(int i, hkVector4f const* a, int numElems)
{
  hkArrayBase_insertAt_2(this, &hkContainerHeapAllocator_s_alloc, i, (void*)a, numElems);
}
}   // namespace f4m_141a89370

// @f4 0x141a89380
// hkArray<hkxMaterial *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a89390 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141a89390
