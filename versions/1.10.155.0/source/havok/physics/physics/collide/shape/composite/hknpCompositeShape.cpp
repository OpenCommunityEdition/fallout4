#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1414e2d30
// hknpCompositeShape::hknpCompositeShape   hknpcompositeshape.cpp:19
namespace f4m_1414e2d40 {
struct Object;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    __int64 m10;
    void* m18;
    void* m20;
    uint8_t pad28[0x8];
    unsigned char m30;
    uint8_t pad31[0x27];
    unsigned int m58;
};

extern unsigned char DAT_142dbc128[];
void hknpSparseCompactMap_ctor(void*);

void* hknpCompositeShape_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m20 = 0;
    apArg1->m18 = 0;
    apArg1->m10 = 0x2000000;
    apArg1->m0 = DAT_142dbc128;
    hknpSparseCompactMap_ctor(&apArg1->m30);
    (&apArg1->m58)[0] = 0xffffffff;
    (*(unsigned short*)&apArg1->m10) |= 4;
    return apArg1;
}
}   // namespace f4m_1414e2d40

// @f4 0x1414e2d80
// hknpCompositeShape::getClassType   hknpcompositeshape.cpp:24
namespace f4m_1414e2d90 {
extern unsigned char hknpCompositeShapeClass[];

void* hknpCompositeShape_getClassType()
{
    return hknpCompositeShapeClass;
}
}   // namespace f4m_1414e2d90

// @f4 0x1414e3010
// hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap<unsigned short>   hknpsparsecompactmap.inl:18
namespace f4m_1414e3020 {
// hknpSparseCompactMap<unsigned short>: maps a 16-bit primary key to an index and
// carries a secondary key alongside every value.
// src: PC_PDB_2019 0x1414e3020

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <typename T>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;      // 0x00
    unsigned int m_sencondaryKeyBits;     // 0x04
    hkArray<T> m_primaryKeyToIndex;       // 0x08
    hkArray<T> m_valueAndSecondaryKeys;   // 0x18

    hknpSparseCompactMap();
};

hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap()
{
    m_secondaryKeyMask = 0xffffffff;
    m_sencondaryKeyBits = 0;
}
}   // namespace f4m_1414e3020

// @f4 0x1414e3040
// hkStringBuf::hkStringBuf   hkstringbuf.inl:17
namespace f4m_1414e3050 {
// src: PC_PDB_2019 0x1414e3050

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this constructor needs is declared here.

// The allocator the array would use once it grows past the in-place storage.
class hkContainerTempAllocator
{
};

// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// An empty string: a single terminator in the in-place buffer.
hkStringBuf::hkStringBuf()
    : m_string(1, 0)
{
}
}   // namespace f4m_1414e3050

// @f4 0x1414e3060
// hkArray<char,hkContainerTempAllocator>::~hkArray<char,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414e3070 {
class Object_1414e3070 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1414e3070 hkContainerTempAllocator_s_alloc;

struct ByteBuffer_1414e3070 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor(ByteBuffer_1414e3070* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object_1414e3070* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3070

// @f4 0x1414e30c0
// hkArray<hknpSparseCompactMapUtil::Entry,hkContainerHeapAllocator>::~hkArray<hknpSparseCompactMapUtil::Entry,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414e30d0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1414e30d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1414e30d0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_2(PointerArray_1414e30d0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1414e30d0* allocator = reinterpret_cast<Object_1414e30d0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e30d0

// @f4 0x1414e3130
// hkInplaceArray<char,128,hkContainerTempAllocator>::~hkInplaceArray<char,128,hkContainerTempAllocator>   hkarray.h:389
namespace f4m_1414e3140 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerTempAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3140

// @f4 0x1414e3190
// hkStringBuf::~hkStringBuf
namespace f4m_1414e31a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray() {}
    T m_storage[N];
};
class hkStringBuf {
public:
    ~hkStringBuf();
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x1414e31a0
hkStringBuf::~hkStringBuf() {
}
}   // namespace f4m_1414e31a0

// @f4 0x1414e31f0
// hknpCompositeShape::operator delete   hknpcompositeshape.h:24
namespace f4m_1414e3200 {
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

void hknpCompositeShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414e3200

// @f4 0x1414e3260
// hknpCompositeShape::`scalar deleting destructor'
namespace f4m_1414e3270 {
struct Object_1414e3270
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t allocSize;   
    uint8_t unk0c[0x24];
    uint64_t unk30;
};

struct Allocator_1414e3270
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1414e3270
{
    uint8_t unk00[0x58];
    Allocator_1414e3270* allocator;   
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpSparseCompactMap_dtor(void* member);
void hknpShape_dtor(Object_1414e3270* object);

Object_1414e3270* hknpCompositeShape_scalar_deleting_destructor(Object_1414e3270* object, unsigned int deleteFlags)
{
    hknpSparseCompactMap_dtor(&object->unk30);
    hknpShape_dtor(object);

    if (deleteFlags & 1)
    {
        uint32_t size = 0x60;
        if (object->allocSize != 0xffff)
            size = object->allocSize;

        TlsBlock_1414e3270* tls = (TlsBlock_1414e3270*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1414e3270

// @f4 0x1414e32d0
// hkArrayBase<hknpSparseCompactMapUtil::Entry>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414e32e0 {
class Object_1414e32e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct ValueBuffer_1414e32e0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_1414e32e0* buffer, Object_1414e32e0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e32e0

// @f4 0x1414e3330
// hkArrayBase<hknpSparseCompactMapUtil::Entry>::_expandOne   hkarray.inl:361
namespace f4m_1414e3340 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1414e3340 (struct hknpSparseCompactMapUtil::Entry & hkArrayBase<struct hknpSparseCompactMapUtil::Entry>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        uint8_t unknown000[0x8];
    };
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

template hknpSparseCompactMapUtil::Entry& hkArrayBase<hknpSparseCompactMapUtil::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1414e3340

// @f4 0x1414e3380
// hkArrayBase<unsigned short>::_reserve   hkarray.inl:76
namespace f4m_1414e3390 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e3390
{
    uint32_t value;
};

struct HashTable_1414e3390
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e3390* hkArrayBase_reserve(HashTable_1414e3390* table, HashSlot_1414e3390* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e3390

// @f4 0x1414e33d0
// hkArrayBase<hknpSparseCompactMapUtil::Entry>::_reserve   hkarray.inl:76
namespace f4m_1414e33e0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e33e0
{
    uint32_t value;
};

struct HashTable_1414e33e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e33e0* hkArrayBase_reserve_2(HashTable_1414e33e0* table, HashSlot_1414e33e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e33e0

// @f4 0x1414e3420
// hkArrayBase<char>::_setSize   hkarray.inl:310
namespace f4m_1414e3430 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e3430 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e3430
template <>
void hkArrayBase<Elem_1414e3430>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e3430)));
    }
    m_size = n;
}
}   // namespace f4m_1414e3430

// @f4 0x1414e36f0
// hkArray<char,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e3700 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerTempAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3700

// @f4 0x1414e3750
// hkArray<hknpSparseCompactMapUtil::Entry,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e3760 {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e3760)

struct hkMemoryAllocator_1414e3760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1414e3760 {
    uint64_t f;
};

template <typename T>
struct hkArray_1414e3760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414e3760*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414e3760<Elem_1414e3760>;
}   // namespace f4m_1414e3760

// @f4 0x1414e37b0
// hkArray<hknpSparseCompactMapUtil::Entry,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414e37c0 {
struct QwordArray_1414e37c0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_1414e37c0* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_1414e37c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1414e37c0

// @f4 0x1414e3830
// hkArray<unsigned short,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414e3840 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1414e3840 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1414e3840 {
    uint8_t unk00[2];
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

// src: PC_PDB_2019 0x1414e3840
template <>
hkResult hkArray<Elem_1414e3840, Alloc_1414e3840>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1414e3840::get(), this, newCap, static_cast<int>(sizeof(Elem_1414e3840)));
    }
    return hkResult(0);
}
}   // namespace f4m_1414e3840

// @f4 0x1414e3890
// hkArray<hknpSparseCompactMapUtil::Entry,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414e38a0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1414e1450*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e38a0

// @f4 0x1414e38f0
// hkStringBuf::setLength   hkstringbuf.inl:10
namespace f4m_1414e3900 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkStringBuf_setLength(Object* apArg1, int apArg2)
{
    int tmp;
    int newSize = apArg2 + 1;
    int capacity = apArg1->mc & 0x3fffffff;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, apArg1, (newSize < doubled ? doubled : newSize), 1);
    }
    (&apArg1->m8)[0] = newSize;
    void* data = apArg1->m0;
    ((unsigned char*)data)[(__int64)apArg2] = 0;
}
}   // namespace f4m_1414e3900

// @f4 0x1414e3960
// hkArray<char,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_1414e3970 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e3970 (void hkArray<char,struct hkContainerTempAllocator>::setSize(int)); 0x1414d7140 (hkArrayUtil::_reserve)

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
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void setSize(int n);
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int n)
{
    hkArrayBase<T>::_setSize(AllocatorType().get(this), n);
}

template void hkArray<char, hkContainerTempAllocator>::setSize(int n);
}   // namespace f4m_1414e3970
