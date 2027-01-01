#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141ff0010
// hkAllocateStack<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_141ff0020 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ff0020)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141ff0020 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141ff0020* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_141ff0020* s = reinterpret_cast<StackAlloc_141ff0020*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141ff0020

// @f4 0x141ff0060
// hkDeallocateStack<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_141ff0070 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141ff0070)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141ff0070 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141ff0070* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_141ff0070* s = reinterpret_cast<StackAlloc_141ff0070*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141ff0070

// @f4 0x141ff05c0
// hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>::~hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ff05d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff05d0)

struct hkMemoryAllocator_141ff05d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ff05d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff05d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff05d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff05d0<Elem_141ff05d0>;
}   // namespace f4m_141ff05d0

// @f4 0x141ff0620
// hkArray<hkndPlanarSimplificationImpl::PolyMtlPair,hkContainerHeapAllocator>::~hkArray<hkndPlanarSimplificationImpl::PolyMtlPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ff0630 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0630)

struct hkMemoryAllocator_141ff0630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ff0630 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0630<Elem_141ff0630>;
}   // namespace f4m_141ff0630

// @f4 0x141ff0760
// hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>::~hkcdConvexCellsTree<hkcdPlana
namespace f4m_141ff0770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdConvexCellsTree_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ff0770

// @f4 0x141ff09d0
// hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ff09e0 {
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
}   // namespace f4m_141ff09e0

// @f4 0x141ff0a30
// hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ff0a40 {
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

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141ff0a40

// @f4 0x141ff0a90
// hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_expandOne   hkarray.inl:361
namespace f4m_141ff0aa0 {
// src: PC_PDB_2019 0x141ff0aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0aa0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>;
}   // namespace f4m_141ff0aa0

// @f4 0x141ff0ae0
// hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::_expandOne   hkarray.inl:361
namespace f4m_141ff0af0 {
// src: PC_PDB_2019 0x141ff0af0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct PolyMtlPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0af0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>;
}   // namespace f4m_141ff0af0

// @f4 0x141ff0b30
// hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_pushBack   hkarray.inl:274
namespace f4m_141ff0b40 {
struct QwordArray_141ff0e30;

struct PtrArray_141ff0b40 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

void hkArrayBase_pushBack(PtrArray_141ff0b40* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray_141ff0e30*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141ff0b40

// @f4 0x141ff0b90
// hkArrayBase<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_141ff0ba0 {
namespace hkcdVertexGeometry {
class VPolygonCollectionBase {
public:
    struct VPolygonIdDiscriminant;
};
}

class hkMemoryAllocator;

struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);
};

template <typename T, int N, typename D>
struct hkHandle;

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

template <>
// src: PC_PDB_2019 0x141ff0ba0
hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int newCapacity = n;
        if (n < capacity * 2) {
            newCapacity = capacity * 2;
        }
        return hkArrayUtil::_reserve(alloc, this, newCapacity, 4);
    }
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace f4m_141ff0ba0

// @f4 0x141ff0be0
// hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_reserve   hkarray.inl:76
namespace f4m_141ff0bf0 {
struct HashSlot_141ff0bf0
{
    uint32_t value;
};

struct HashTable_141ff0bf0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ff0bf0* slot, void* key, HashTable_141ff0bf0* table, int capacity, int mode);

HashSlot_141ff0bf0* hkArrayBase_reserve(HashTable_141ff0bf0* table, HashSlot_141ff0bf0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ff0bf0

// @f4 0x141ff0c30
// hkArrayBase<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_setSize   hkarray.inl:310
namespace f4m_141ff0c40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ff0c40 {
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

// src: PC_PDB_2019 0x141ff0c40
template <>
void hkArrayBase<Elem_141ff0c40>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ff0c40)));
    }
    m_size = n;
}
}   // namespace f4m_141ff0c40

// @f4 0x141ff0c90
// hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_setSize   hkarray.inl:310
namespace f4m_141ff0ca0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ff0ca0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ff0ca0
template <>
void hkArrayBase<Elem_141ff0ca0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ff0ca0)));
    }
    m_size = n;
}
}   // namespace f4m_141ff0ca0

// @f4 0x141ff0d30
// hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ff0d40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0d40)

struct hkMemoryAllocator_141ff0d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ff0d40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0d40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0d40<Elem_141ff0d40>;
}   // namespace f4m_141ff0d40

// @f4 0x141ff0d90
// hkArray<hkndPlanarSimplificationImpl::PolyMtlPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ff0da0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0da0)

struct hkMemoryAllocator_141ff0da0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ff0da0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ff0da0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ff0da0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ff0da0<Elem_141ff0da0>;
}   // namespace f4m_141ff0da0

// @f4 0x141ff0e20
// hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141ff0e30 {
struct QwordArray_141ff0e30 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141ff0e30* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_141ff0e30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141ff0e30

// @f4 0x141ff0e70
// hkArray<hkndPlanarSimplificationImpl::PolyMtlPair,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141ff0e80 {
struct QwordArray_141ff0e30;

struct QwordArray_141ff0e80 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

uint64_t* hkArray_expandOne_2(QwordArray_141ff0e80* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141ff0e80

// @f4 0x141ff0f80
// hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141ff0f90 {
struct QwordArray_141ff0e30;

struct EntryArray_141ff0f90 {
    uint64_t* items;          
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

void hkArray_pushBack(EntryArray_141ff0f90* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_141ff0f90

// @f4 0x141ff0fe0
// hkArray<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141ff0ff0 {
struct HashSlot_141ff0bf0;
struct HashTable_141ff0bf0;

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
void hkArrayUtil_reserve(HashSlot_141ff0bf0*,void*,HashTable_141ff0bf0*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ff0bf0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_141ff0bf0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ff0ff0

// @f4 0x141ff1040
// hkArray<hkHandle<unsigned int,0,hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141ff1050 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ff1050 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141ff1050 {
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

// src: PC_PDB_2019 0x141ff1050
template <>
void hkArray<Elem_141ff1050, Alloc_141ff1050>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ff1050::get(), this, newCap, static_cast<int>(sizeof(Elem_141ff1050)));
    }
    m_size = n;
}
}   // namespace f4m_141ff1050

// @f4 0x141ff10a0
// hkArray<hkndPlanarSimplificationImpl::EdgePolyPair,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141ff10b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ff10b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141ff10b0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141ff10b0
template <>
void hkArray<Elem_141ff10b0, Alloc_141ff10b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ff10b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ff10b0)));
    }
    m_size = n;
}
}   // namespace f4m_141ff10b0
