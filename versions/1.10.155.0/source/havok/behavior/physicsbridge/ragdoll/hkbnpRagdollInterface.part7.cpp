#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141738330
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::LoadCast<hknpShape *>   hkpointermap.h:97
namespace f4m_141738340 {
// src: PC_PDB_2019 0x141738340  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_LoadCast
{
    hkPointerMap_LoadCast();
};

hkPointerMap_LoadCast::hkPointerMap_LoadCast()
{
}
}   // namespace f4m_141738340

// @f4 0x141738340
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::StoreCast<hknpShape *>   hkpointermap.h:91
namespace f4m_141738350 {
// src: PC_PDB_2019 0x141738350  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape*>(hknpShape* t)
struct hkPointerMap_StoreCast
{
    hkPointerMap_StoreCast();
};

hkPointerMap_StoreCast::hkPointerMap_StoreCast()
{
}
}   // namespace f4m_141738350

// @f4 0x141738350
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::StoreCast<hknpShape const *>   hkpointermap.h:91
namespace f4m_141738360 {
// src: PC_PDB_2019 0x141738360  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_StoreCast_2
{
    hkPointerMap_StoreCast_2();
};

hkPointerMap_StoreCast_2::hkPointerMap_StoreCast_2()
{
}
}   // namespace f4m_141738360

// @f4 0x141738690
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::~hkArray<hkLocalFrame *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417386a0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417386a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1417386a0 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417386a0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor(PointerArray_1417386a0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417386a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417386a0

// @f4 0x141738850
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::~hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141738860 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141738860

// @f4 0x141738880
// hkRefPtr<hkbnpPhysicsInterface>::~hkRefPtr<hkbnpPhysicsInterface>   hkrefptr.inl:61
namespace f4m_141738890 {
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

struct hkRefPtr_141738890 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141738890();
};

hkRefPtr_141738890::~hkRefPtr_141738890() {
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
}   // namespace f4m_141738890

// @f4 0x1417388e0
// hkRefPtr<hknpRagdollData>::~hkRefPtr<hknpRagdollData>   hkrefptr.inl:61
namespace f4m_1417388f0 {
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

struct hkRefPtr_1417388f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417388f0();
};

hkRefPtr_1417388f0::~hkRefPtr_1417388f0() {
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
}   // namespace f4m_1417388f0

// @f4 0x141738ab0
// hkRefPtr<hkbnpPhysicsInterface>::operator=   hkrefptr.inl:73
namespace f4m_141738ac0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141738ac0)

struct hkRefObj_141738ac0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141738ac0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141738ac0 {
    const hkRefObj_141738ac0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141738ac0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141738ac0(hkRefPtr_141738ac0* a, const hkRefPtr_141738ac0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141738ac0

// @f4 0x141738cb0
// hkArrayBase<hkLocalFrame *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141738cc0 {
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}
}   // namespace f4m_141738cc0

// @f4 0x141738ea0
// hkArrayBase<hkLocalFrame *>::_pushBack   hkarray.inl:274
namespace f4m_141738eb0 {
// Havok hkArray storage: element pointer, element count, and capacity with its flags.
// src: reasoned name (Havok hkArray layout; capacityAndFlags & 0x3FFFFFFF is the capacity)
struct hkArrayStorage {
    uint64_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IArrayAllocator;

void hkArrayUtil_reserveMore(IArrayAllocator* allocator, hkArrayStorage* array, uint32_t itemSize);

static void CopyItem(void* destination, const void* source, int size)
{
    memcpy(destination, source, size);
}

// Appends one element, growing the storage when it is full.
// src: reasoned name (Havok hkArray push-back idiom)
void hkArrayPushBack(hkArrayStorage* array, IArrayAllocator* allocator, const uint64_t* item)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 8);
    CopyItem(&array->data[array->size], item, 8);
    ++array->size;
}
}   // namespace f4m_141738eb0

// @f4 0x1417390d0
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417390e0 {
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
}   // namespace f4m_1417390e0

// @f4 0x1417393b0
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_1417393c0 {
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

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417393c0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hknpShape;

typedef const hknpShape* ConstShapePtr;
typedef hknpShape* ShapePtr;

template hkResult hkPointerMap<ConstShapePtr, ShapePtr, hkContainerHeapAllocator>::get(ConstShapePtr key, ShapePtr* out) const;
}   // namespace f4m_1417393c0

// @f4 0x141739560
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141739570 {
int hkMapBase_findKey(void* object, long long key);

struct Object_141739570 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey(Object_141739570* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_141739570

// @f4 0x141739630
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141739640 {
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
}   // namespace f4m_141739640

// @f4 0x141739840
// hkRefPtr<hkLocalFrame>::val   hkrefptr.inl:127
namespace f4m_141739850 {
struct Object_141739850
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkRefPtr_val(const Object_141739850* object)
{
    return object->value;
}
}   // namespace f4m_141739850

// @f4 0x141739850
// hkRefPtr<hknpRagdollData>::val   hkrefptr.inl:127
namespace f4m_141739860 {
__int64 hkRefPtr_val_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141739860
