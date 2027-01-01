#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <emmintrin.h>

// @f4 0x141e19df0
// hkaNpRagdollPenetrationDetector::Setup::Setup   hkanpragdollpenetrationdetector.cpp:37
namespace f4m_141e19e00 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141e19e00

// @f4 0x141e19e10
// hkaNpRagdollPenetrationDetector::BonePenetration::BonePenetration   hkanpragdollpenetrationdetector.cpp:44
namespace f4m_141e19e20 {
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}
}   // namespace f4m_141e19e20

// @f4 0x141e19e30
// hkaNpRagdollPenetrationDetector::BonePenetration::~BonePenetration   hkanpragdollpenetrationdetector.cpp:61
namespace f4m_141e19e40 {
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}
}   // namespace f4m_141e19e40

// @f4 0x141e1a1f0
// hkaNpRagdollPenetrationDetector::resetBoneStates   hkanpragdollpenetrationdetector.cpp:50
namespace f4m_141e1a200 {
struct IntArrayOwner_141e1a200
{
    char unk00[0x28];
    int* items;          
    int count;           
    uint32_t unk34;      
    uint8_t flag;        
};

void hkaNpRagdollPenetrationDetector_resetBoneStates(IntArrayOwner_141e1a200* owner)
{
    int index = 0;
    if (owner->count > 0) {
        do {
            owner->items[index] = 1;
            ++index;
        } while (index < owner->count);
    }
    owner->flag = 0;
}
}   // namespace f4m_141e1a200

// @f4 0x141e1a230
// hkArrayUtil::constructWithCopy<hkaNpRagdollPenetrationDetector::BonePenetration>   hkarrayutil.inl:33
namespace f4m_141e1a240 {
struct Rotation_141e1a240 {
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

// Copies the rotation into `count` consecutive slots (placement copies; null slots are skipped).
void hkArrayUtil_constructWithCopy(Rotation_141e1a240* slot, int count, const Rotation_141e1a240* value)
{
    int64_t left = count;
    if (count > 0) {
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace f4m_141e1a240

// @f4 0x141e1a260
// hkArrayUtil::constructWithCopy<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>   hkarrayutil.inl:33
namespace f4m_141e1a270 {
// Copies one source value into a run of destination slots.  src: reasoned name
void hkArrayUtil_constructWithCopy_2(uint32_t* puiDst, int32_t iCount, const uint32_t* puiSrc)
{
    int64_t iLeft = iCount;
    if (iLeft > 0)
    {
        do
        {
            if (puiDst != NULL)
                *puiDst = *puiSrc;
            ++puiDst;
        } while (--iLeft != 0);
    }
}
}   // namespace f4m_141e1a270

// @f4 0x141e1a280
// hkArrayUtil::destruct<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>   hkarrayutil.inl:66
namespace f4m_141e1a290 {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct()
{
}
}   // namespace f4m_141e1a290

// @f4 0x141e1a290
// hkAddByteOffsetConst<hkaNpRagdollPenetrationDetector::BonePenetration>   hkbasetypes.h:57
namespace f4m_141e1a2a0 {
void* hkAddByteOffsetConst_f(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace f4m_141e1a2a0

// @f4 0x141e1a2a0
// hkAddByteOffsetConst<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>   hkbasetypes.h:57
namespace f4m_141e1a2b0 {
void* hkAddByteOffsetConst_2(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace f4m_141e1a2b0

// @f4 0x141e1a2b0
// hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>::hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_141e1a2c0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_141e1a2c0

// @f4 0x141e1a2d0
// hkArrayBase<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::hkArrayBase<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>   hkarray.inl:114
namespace f4m_141e1a2e0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_141e1a2e0

// @f4 0x141e1a2f0
// hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>::~hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e1a300 {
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
}   // namespace f4m_141e1a300

// @f4 0x141e1a360
// hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector
namespace f4m_141e1a370 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct BaseObjectWithBuffer {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;
    uint32_t unk30;
    int32_t count;
};

void hkaNpRagdollPenetrationDetector_dtor(BaseObjectWithBuffer* object)
{
    int32_t count = object->count;
    object->unk30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(object->data, bytes);
    }
    object->vtable = DAT_142c4a7c0;
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e1a370

// @f4 0x141e1a3c0
// hkaNpRagdollPenetrationDetector::operator delete   hkanpragdollpenetrationdetector.h:40
namespace f4m_141e1a3d0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaNpRagdollPenetrationDetector_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e1a3d0

// @f4 0x141e1a420
// hkaNpRagdollPenetrationDetector::`scalar deleting destructor'
namespace f4m_141e1a430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator_141e1a430
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141e1a430
{
    char pad00[0x58];
    hkMemoryAllocator_141e1a430* heap;   // 0x58
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141e1a430*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* hkaNpRagdollPenetrationDetector_scalar_deleting_destructor(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector_scalar_deleting_destructor(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace f4m_141e1a430

// @f4 0x141e1a4c0
// hkArrayBase<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e1a4d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e1a4d0)

struct hkMemoryAllocator_141e1a4d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e1a4d0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141e1a4d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e1a4d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e1a4d0<Elem_141e1a4d0>;
}   // namespace f4m_141e1a4d0

// @f4 0x141e1a520
// hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::_pushBack   hkarray.inl:274
namespace f4m_141e1a530 {
struct Object_141e1a530
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray_141e1a530
{
    Object_141e1a530* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_pushBack(EntryArray_141e1a530* array, void* lock, const Object_141e1a530* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x30);

    Object_141e1a530* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace f4m_141e1a530

// @f4 0x141e1a590
// hkArrayBase<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_reserve   hkarray.inl:76
namespace f4m_141e1a5a0 {
struct HashSlot_141e1a5a0
{
    uint32_t value;
};

struct HashTable_141e1a5a0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141e1a5a0* slot, void* key, HashTable_141e1a5a0* table, int capacity, int mode);

HashSlot_141e1a5a0* hkArrayBase_reserve(HashTable_141e1a5a0* table, HashSlot_141e1a5a0* slot, void* key, int capacity)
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
}   // namespace f4m_141e1a5a0

// @f4 0x141e1a5e0
// hkArrayBase<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize   hkarray.inl:319
namespace f4m_141e1a5f0 {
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

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141e1a5f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0
    };
};

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator& alloc, int n, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const& fill);
}   // namespace f4m_141e1a5f0

// @f4 0x141e1a680
// hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e1a690 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e1a690)

struct hkMemoryAllocator_141e1a690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e1a690 {
    uint32_t f;
};

template <typename T>
struct hkArray_141e1a690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e1a690*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e1a690<Elem_141e1a690>;
}   // namespace f4m_141e1a690

// @f4 0x141e1a700
// hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141e1a710 {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
class hkVector4f {
public:
    __m128 m_quad;
};
class hkaNpRagdollPenetrationDetector {
public:
    struct BonePenetration {
        int16_t m_boneBeginIndex;
        int16_t m_boneEndIndex;
        hkVector4f m_penetrationPoint;    // 10
        hkVector4f m_penetrationNormal;   // 20
    };
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

typedef hkaNpRagdollPenetrationDetector::BonePenetration BonePenetration;

// src: PC_PDB_2019 0x141e1a710
template <>
void hkArray<BonePenetration, hkContainerHeapAllocator>::pushBack(const BonePenetration& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(BonePenetration));
    new (m_data + m_size) BonePenetration(e);
    m_size++;
}
}   // namespace f4m_141e1a710

// @f4 0x141e1a770
// hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141e1a780 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        BONE_PENETRATION_STATUS_NONE
    };
};

template <class T, class A>
class hkArray
{
public:
    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e1a780
template <>
void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int size, const hkaNpRagdollPenetrationDetector::BonePenetrationStatus& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 4);
    }
    int count = size - m_size;
    __int64 remaining = count;
    hkaNpRagdollPenetrationDetector::BonePenetrationStatus* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
                *dst = fill;
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace f4m_141e1a780
