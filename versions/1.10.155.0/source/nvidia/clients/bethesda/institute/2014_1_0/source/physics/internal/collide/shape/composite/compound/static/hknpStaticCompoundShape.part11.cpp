#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x14156ff20
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14156ff30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Triple {
    uint16_t values[3];
};

template <class T>
struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkContainerHeapAllocator_s_alloc.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct TripleArray : hkArray<Triple> {
    void hkArray_dtor_2();
};

// Empties the array and releases its storage.
void TripleArray::hkArray_dtor_2() {
    clearAndDeallocate();
}
}   // namespace f4m_14156ff30

// @f4 0x14156ff80
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14156ff90 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156ff90

// @f4 0x1415709a0
// hknpCompoundShapeKeyMask::operator delete   hknpcompoundshape.h:205
namespace f4m_1415709b0 {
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
void hknpCompoundShapeKeyMask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1415709b0

// @f4 0x141571210
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571220 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hkcdStaticTree {
public:
    // class key unknown (no RTTI)
    struct Codec3Axis6 {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkcdStaticTree::Codec3Axis6)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141571220

// @f4 0x141571260
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571270 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element64
{
    unsigned char unknown000[0x40];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_2(MemoryAllocator& allocator);

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_2(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_141571270

// @f4 0x141571570
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_expandBy   hkarray.inl:351
namespace f4m_141571580 {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_141571580

// @f4 0x141571790
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_reserve   hkarray.inl:76
namespace f4m_1415717a0 {
// A hash slot filled in by the insertion helper.
struct HashSlot
{
    uint32_t value;
};

// The table whose live-entry count sits at 0x0C.
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

// Looks up a proportional hash slot, inserting or clearing it as needed.
HashSlot* hkArrayBase_reserve_2(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 6);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415717a0

// @f4 0x1415717e0
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserve   hkarray.inl:76
namespace f4m_1415717f0 {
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
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415717f0

// @f4 0x141571970
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserveExactly   hkarray.inl:65
namespace f4m_141571980 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571980

// @f4 0x141571af0
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_setSize   hkarray.inl:310
namespace f4m_141571b00 {
// src: Havok (hkArrayBase<T>::_setSize for a 6-byte element): sets the size to n, first reserving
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

struct Element141571b00
{
    char data[0x6];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571b00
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
void hkArrayBase141571b00<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141571b00<Element141571b00>;
}   // namespace f4m_141571b00

// @f4 0x141572210
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572220 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdStaticTree { struct Codec3Axis6 { uint8_t m_xyz[3]; uint8_t m_data; uint16_t m_pad; }; }

// src: PC_PDB_2019 0x141572220
template <>
void hkArray<hkcdStaticTree::Codec3Axis6, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->clear();
    releaseMemory();
}
}   // namespace f4m_141572220

// @f4 0x141572270
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572280 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572280)

struct hkMemoryAllocator_141572280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141572280 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141572280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141572280*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141572280<Elem_141572280>;
}   // namespace f4m_141572280

// @f4 0x1415729e0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1415729f0 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1415729f0 (struct hkcdDynamicTree::CodecRawUlong * hkArray<struct hkcdDynamicTree::CodecRawUlong,struct hkContainerHeapAllocator>::expandBy(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        uint8_t unknown000[0x40];
    };
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldsize = m_size;
    _reserve(alloc, m_size + n);
    m_size += n;
    return m_data + oldsize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T* expandBy(int n);
};

template <typename T, typename Allocator>
T* hkArray<T, Allocator>::expandBy(int n)
{
    return hkArrayBase<T>::_expandBy(AllocatorType().get(this), n);
}

template hkcdDynamicTree::CodecRawUlong* hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1415729f0

// @f4 0x1415730e0
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::getSize   hkarray.inl:41
namespace f4m_1415730f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730f0

// @f4 0x1415730f0
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::getSize   hkarray.inl:41
namespace f4m_141573100 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573100

// @f4 0x141573a80
// hkcdStaticTree::Codec3Axis6::isInternal   hkcdstatictreecodecs.h:255
namespace f4m_141573a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};


int hkcdStaticTree_Codec3Axis6_isInternal(Object* apArg1)
{
    return apArg1->m3 & 0x80;
}
}   // namespace f4m_141573a90

// @f4 0x1415777b0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1415777c0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415777c0

// @f4 0x1415778d0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1415778e0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415778e0

// @f4 0x141577e00
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141577e10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141577e10 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141577e10 {
    uint8_t unk00[6];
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

// src: PC_PDB_2019 0x141577e10
template <>
void hkArray<Elem_141577e10, Alloc_141577e10>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141577e10::get(), this, newCap, static_cast<int>(sizeof(Elem_141577e10)));
    }
    m_size = n;
}
}   // namespace f4m_141577e10
