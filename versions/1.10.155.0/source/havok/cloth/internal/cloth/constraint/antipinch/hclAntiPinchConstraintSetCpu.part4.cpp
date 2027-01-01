#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141f792f0
// hkArray<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char>,hkContainerHeapAllocator>::~hkArray<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char>,hkContainerHeapAll   hkarray.inl:533
namespace f4m_141f79300 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f79300

// @f4 0x141f79360
// hclAntiPinchConstraintInstanceData::~hclAntiPinchConstraintInstanceData
namespace f4m_141f79370 {
// Reference: FNV hkxsparselyanimatedenumclass.cpp array destruction. Target contains three arrays; final base type from target vtable binding.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object:hkBaseObject {unsigned __int64 field8;Array<int> first,second;Array<char> third;void hclAntiPinchConstraintInstanceData_dtor();};
void Object::hclAntiPinchConstraintInstanceData_dtor(){third.Clear(hkContainerHeapAllocator_s_alloc);second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);hkBaseObject::~hkBaseObject();}
}   // namespace f4m_141f79370

// @f4 0x141f79430
// hclAntiPinchConstraintInstanceData::operator new   hclantipinchconstraintset.h:28
namespace f4m_141f79440 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclAntiPinchConstraintInstanceData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f79440

// @f4 0x141f79460
// hclAntiPinchConstraintInstanceData::operator delete   hclantipinchconstraintset.h:28
namespace f4m_141f79470 {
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
void hclAntiPinchConstraintInstanceData_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f79470

// @f4 0x141f79550
// hkArrayBase<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f79560 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate(MemoryInterface& memory) throw();
};
void Buffer::hkArrayBase_clearAndDeallocate(MemoryInterface& memory) throw() {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*1);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141f79560

// @f4 0x141f795f0
// hkArrayBase<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char> >::_reserve   hkarray.inl:76
namespace f4m_141f79600 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f79600

// @f4 0x141f79640
// hkArrayBase<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char> >::_setSize   hkarray.inl:319
namespace f4m_141f79650 {
// Growable byte array: data pointer, element count, capacity with flag bits in the top two bits.
struct ByteArray141f79650
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_setSize(void* allocator, int n, const uint8_t& fill);
};

// Grows the storage of an array to hold at least the requested number of elements.
void hkArrayUtil_reserve(int* result, void* allocator, void* array, int capacity, int elementSize);

// src: reasoned name unknown; kept as the placeholder.
// Resizes the array to n elements, filling every newly added element with the given byte.
void ByteArray141f79650::hkArrayBase_setSize(void* allocator, int n, const uint8_t& fill)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity * 2;
        int result;
        hkArrayUtil_reserve(&result, allocator, this, n < doubled ? doubled : n, 1);
    }
    int count = n - size;
    uint8_t* p = data + size;
    for (int i = 0; i < count; ++i)
    {
        new (p + i) uint8_t(fill);
    }
    size = n;
}
}   // namespace f4m_141f79650

// @f4 0x141f796d0
// hkArray<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f796e0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f796e0

// @f4 0x141f797a0
// hkArray<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char>,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141f797b0 {
struct GrowResult {
    uint32_t status;
};

extern const uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(GrowResult* result, const void* allocator, void* array, int32_t capacity, int32_t elementSize);

// A Havok-style byte array.  src: modding community (hkArray)
struct ByteArray {
    uint8_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

inline void ConstructFill(uint8_t* bytes, int32_t count, const uint8_t& fill) {
    for (int32_t i = 0; i < count; ++i) {
        new (bytes + i) uint8_t(fill);
    }
}

// Resizes the array to size, filling new bytes with *fill (growing the buffer, at least doubling, when needed).
void hkArray_setSize(ByteArray* array, int32_t size, const uint8_t* fill) {
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, array, size < doubled ? doubled : size, 1);
    }
    ConstructFill(array->data + array->size, size - array->size, *fill);
    array->size = size;
}
}   // namespace f4m_141f797b0
