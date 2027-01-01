#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <atomic>

// @f4 0x1415d7450
// hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1415d7460 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7460)

struct hkMemoryAllocator_1415d7460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415d7460 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415d7460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d7460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d7460<Elem_1415d7460>;
}   // namespace f4m_1415d7460

// @f4 0x1415d74b0
// hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1415d74c0 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 hkContainerHeapAllocator_s_alloc;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d74c0

// @f4 0x1415d7630
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::~hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1415d7640 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_dtor_2(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d7640

// @f4 0x1415d8d70
// hkcdSimdTree::operator delete   hkcdsimdtree.h:33
namespace f4m_1415d8d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkcdSimdTree_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1415d8d80

// @f4 0x1415d9bf0
// hkArrayBase<hkcdStaticTree::Codec3Axis4>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415d9c00 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415d9c00)

struct hkMemoryAllocator_1415d9c00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1415d9c00 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1415d9c00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1415d9c00& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1415d9c00<Elem_1415d9c00>;
}   // namespace f4m_1415d9c00

// @f4 0x1415d9c50
// hkArrayBase<hkcdStaticTree::Codec3Axis5>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415d9c60 {
class Object_1415d9c60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1415d9c60 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_3(Object2_1415d9c60* buffer, Object_1415d9c60* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    *countSlot = static_cast<int32_t>(0x80000000u);
    buffer->data = 0;
}
}   // namespace f4m_1415d9c60

// @f4 0x1415d9da0
// hkArrayBase<hkcdSimdTree::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415d9db0 {
class Object_1415d9db0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1415d9db0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_5(Object2_1415d9db0* buffer, Object_1415d9db0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d9db0

// @f4 0x1415da9c0
// hkArrayBase<hkcdStaticTree::Codec3Axis4>::_optimizeCapacity   hkarray.inl:192
namespace f4m_1415da9d0 {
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

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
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
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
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

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415da9d0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticTree { 
struct Codec3Axis4
{
    uint32_t unk00;
};
} 

template void hkArrayBase<hkcdStaticTree::Codec3Axis4>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace f4m_1415da9d0

// @f4 0x1415daa30
// hkArrayBase<hkcdStaticTree::Codec3Axis5>::_optimizeCapacity   hkarray.inl:192
namespace f4m_1415daa40 {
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

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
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
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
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

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415daa40
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticTree { 
struct Codec3Axis5
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
};
} 

template void hkArrayBase<hkcdStaticTree::Codec3Axis5>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace f4m_1415daa40

// @f4 0x1415daf40
// hkArrayBase<hkcdStaticTree::Codec3Axis4>::_reserve   hkarray.inl:76
namespace f4m_1415daf50 {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415daf50
{
    uint32_t value;
};

struct HashTable_1415daf50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415daf50* hkArrayBase_reserve_4(HashTable_1415daf50* table, HashSlot_1415daf50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415daf50

// @f4 0x1415daf90
// hkArrayBase<hkcdStaticTree::Codec3Axis5>::_reserve   hkarray.inl:76
namespace f4m_1415dafa0 {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415dafa0
{
    uint32_t value;
};

struct HashTable_1415dafa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415dafa0* hkArrayBase_reserve_5(HashTable_1415dafa0* table, HashSlot_1415dafa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 5);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415dafa0

// @f4 0x1415db0d0
// hkArrayBase<hkcdSimdTree::Node>::_reserve   hkarray.inl:76
namespace f4m_1415db0e0 {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db0e0
{
    uint32_t value;
};

struct HashTable_1415db0e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db0e0* hkArrayBase_reserve_8(HashTable_1415db0e0* table, HashSlot_1415db0e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415db0e0

// @f4 0x1415db260
// hkArrayBase<hkGeometry::Triangle>::_reserve   hkarray.inl:76
namespace f4m_1415db270 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1415db270 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db270
template <>
hkResult hkArrayBase<Elem_1415db270>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1415db270)));
    }
    return hkResult(0);
}
}   // namespace f4m_1415db270

// @f4 0x1415db540
// hkArrayBase<hkcdStaticTree::Codec3Axis4>::_setSize   hkarray.inl:310
namespace f4m_1415db550 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1415db550 {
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

// src: PC_PDB_2019 0x1415db550
template <>
void hkArrayBase<Elem_1415db550>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1415db550)));
    }
    m_size = n;
}
}   // namespace f4m_1415db550

// @f4 0x1415db5a0
// hkArrayBase<hkcdStaticTree::Codec3Axis5>::_setSize   hkarray.inl:310
namespace f4m_1415db5b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1415db5b0 {
    uint8_t unk00[5];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db5b0
template <>
void hkArrayBase<Elem_1415db5b0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1415db5b0)));
    }
    m_size = n;
}
}   // namespace f4m_1415db5b0

// @f4 0x1415ded40
// hkArrayBase<hkcdStaticTree::Codec3Axis4>::clear   hkarray.inl:90
namespace f4m_1415ded50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_6(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded50

// @f4 0x1415ded50
// hkArrayBase<hkcdStaticTree::Codec3Axis5>::clear   hkarray.inl:90
namespace f4m_1415ded60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_7(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded60

// @f4 0x1415ded90
// hkArrayBase<hkcdSimdTree::Node>::clear   hkarray.inl:90
namespace f4m_1415deda0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_11(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415deda0

// @f4 0x1415df540
// hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415df550 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df550)

struct hkMemoryAllocator_1415df550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415df550 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415df550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df550*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df550<Elem_1415df550>;
}   // namespace f4m_1415df550

// @f4 0x1415df5a0
// hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415df5b0 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 hkContainerHeapAllocator_s_alloc;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate_2(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415df5b0

// @f4 0x1415df720
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415df730 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate_3(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415df730

// @f4 0x1415e94d0
// hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator>::optimizeCapacity   hkarray.h:344
namespace f4m_1415e94e0 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_1415e94e0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void hkArray_optimizeCapacity_3(GrowableArray_1415e94e0* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace f4m_1415e94e0

// @f4 0x1415e9540
// hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator>::optimizeCapacity   hkarray.h:344
namespace f4m_1415e9550 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reduce(hkMemoryAllocator& allocator, void* array, int elementSize, char* destructor, int newCapacity);
};

namespace hkcdStaticTree
{
    struct Codec3Axis5
    {
        unsigned char m_data[5];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);
};

// src: PC_PDB_2019 0x1415e9550
template <>
void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
    {
        newCapacity = m_size + numFreeElemsLeft;
    }
    else
    {
        unsigned int n = m_size + numFreeElemsLeft - 1;
        n |= n >> 16;
        n |= n >> 8;
        n |= n >> 4;
        n |= n >> 2;
        n |= n >> 1;
        newCapacity = n + 1;
    }
    if (newCapacity < (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reduce(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdStaticTree::Codec3Axis5), 0, newCapacity);
    }
}
}   // namespace f4m_1415e9550

// @f4 0x1416013a0
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1416013b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1416013b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1416013b0 {
    uint8_t unk00[16];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1416013b0
template <>
hkResult hkArray<Elem_1416013b0, Alloc_1416013b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1416013b0::get(), this, newCap, static_cast<int>(sizeof(Elem_1416013b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1416013b0

// @f4 0x141602220
// hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141602230 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_5(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602230

// @f4 0x141602280
// hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141602290 {
struct hkArray_141602290
{
    char* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* info, hkArray_141602290* array, int newCapacity, int elemSize);

void hkArray_setSize_6(hkArray_141602290* array, int newSize)
{
    int capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCap, 5);
    }
    array->size = newSize;
}
}   // namespace f4m_141602290
