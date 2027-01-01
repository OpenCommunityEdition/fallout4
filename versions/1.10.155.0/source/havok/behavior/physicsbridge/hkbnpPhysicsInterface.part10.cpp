#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include "hknpSolverInfo.h"
#include <type_traits>
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1418d95c0
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDisc   hkarray.inl:533
namespace f4m_1418d95d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d95d0)

struct hkMemoryAllocator_1418d95d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418d95d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418d95d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418d95d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418d95d0<Elem_1418d95d0>;
}   // namespace f4m_1418d95d0

// @f4 0x1418d9620
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418d9630 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d9630)

struct hkMemoryAllocator_1418d9630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418d9630 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418d9630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418d9630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418d9630<Elem_1418d9630>;
}   // namespace f4m_1418d9630

// @f4 0x1418d9900
// hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::operator new   hkbnpphysicsinterface.h:29
namespace f4m_1418d9910 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRefCountedId_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9910

// @f4 0x1418d9930
// hkbnpRefCountedId<hknpBodyId>::operator new   hkbnpphysicsinterface.h:29
namespace f4m_1418d9940 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRefCountedId_op_new_2(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9940

// @f4 0x1418d9b70
// hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::operator delete   hkbnpphysicsinterface.h:29
namespace f4m_1418d9b80 {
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

void hkbnpRefCountedId_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9b80

// @f4 0x1418d9bc0
// hkbnpRefCountedId<hknpBodyId>::operator delete   hkbnpphysicsinterface.h:29
namespace f4m_1418d9bd0 {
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

void hkbnpRefCountedId_op_delete_2(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9bd0

// @f4 0x1418da540
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418da550 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* buffer, int size);
    virtual void BlockFree(void* block, int size);
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(HavokAllocator& allocator);
};

void HavokPointerArray::hkArrayBase_clearAndDeallocate(HavokAllocator& allocator)
{
    const int32_t flags = capacityAndFlags;
    size = 0;
    if (flags >= 0)
        allocator.BlockFree(data, (flags & 0x3fffffff) * sizeof(*data));

    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418da550

// @f4 0x1418da5a0
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418da5b0 {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// Havok array of pointers (hkArray<T*>).
struct hkPointerArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void** m_data;
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator);
};

// Empties the array and returns its buffer to the allocator unless the buffer is not owned.
void hkPointerArray::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418da5b0

// @f4 0x1418da660
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::_pushBack   hkarray.inl:274
namespace f4m_1418da670 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418da670

// @f4 0x1418da6b0
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_pushBack   hkarray.inl:274
namespace f4m_1418da6c0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418da6c0

// @f4 0x1418da7e0
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418da7f0 {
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
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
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
}   // namespace f4m_1418da7f0

// @f4 0x1418da840
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418da850 {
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
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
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
}   // namespace f4m_1418da850

// @f4 0x1418dab10
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::getSize   hkarray.inl:41
namespace f4m_1418dab20 {
// src: PC_PDB_2019 0x1418dab20  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_1418dab20

// @f4 0x1418dab20
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getSize   hkarray.inl:41
namespace f4m_1418dab30 {
// src: PC_PDB_2019 0x1418dab30  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::hkArrayBase_getSize_2() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_1418dab30

// @f4 0x1418dae90
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418daea0 {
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
}   // namespace f4m_1418daea0

// @f4 0x1418daef0
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418daf00 {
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
}   // namespace f4m_1418daf00
