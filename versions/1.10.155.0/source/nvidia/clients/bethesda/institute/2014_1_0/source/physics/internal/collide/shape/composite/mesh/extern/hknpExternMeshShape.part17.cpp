#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <cstdint>
#include <new>

// @f4 0x14168d800
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14168d810 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d810)

struct hkMemoryAllocator_14168d810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168d810 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d810() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d810*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d810<Elem_14168d810>;
}   // namespace f4m_14168d810

// @f4 0x14168e510
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14168e520 {
// src: PC_PDB_2019 0x14168e520

struct hkMemoryAllocator_14168e520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14168e520 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14168e520(hkArrayBase_14168e520* self, hkMemoryAllocator_14168e520* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14168e520

// @f4 0x14168e700
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy   hkarray.inl:351
namespace f4m_14168e710 {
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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14168e710
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

template hkcdDynamicTree::CodecRawUint* hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14168e710

// @f4 0x14168e7e0
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserve   hkarray.inl:76
namespace f4m_14168e7f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void* hkArrayBase_reserve(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg4)
    {
        hkArrayUtil_reserve(apArg2, apArg3, apArg1, (apArg4 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg4), 0x30);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14168e7f0

// @f4 0x14168e8d0
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserveExactly   hkarray.inl:65
namespace f4m_14168e8e0 {
struct HashSlot_14168e8e0
{
    uint32_t value;
};

struct HashTable_14168e8e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14168e8e0* slot, void* key, HashTable_14168e8e0* table, int capacity, int mode);

HashSlot_14168e8e0* hkArrayBase_reserveExactly(HashTable_14168e8e0* table, HashSlot_14168e8e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14168e8e0

// @f4 0x14168ed20
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14168ed30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168ed30)

struct hkMemoryAllocator_14168ed30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168ed30 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168ed30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168ed30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ed30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168ed30<Elem_14168ed30>;
}   // namespace f4m_14168ed30

// @f4 0x14168f2d0
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14168f2e0 {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14168f2e0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdDynamicTree::CodecRawUint* hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_14168f2e0

// @f4 0x141696ac0
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141696ad0 {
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
}   // namespace f4m_141696ad0

// @f4 0x141696b80
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141696b90 {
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
class hkcdDynamicTree {
public:
    // class key unknown (no RTTI)
    struct CodecRawUint {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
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

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(hkcdDynamicTree::CodecRawUint));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141696b90
