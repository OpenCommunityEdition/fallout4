#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec2c90
// hkArrayUtil::construct<hclSimClothData::ParticleData>   hkarrayutil.inl:15
namespace f4m_141ec2ca0 {
void hclSimClothData_ParticleData_ctor(uint64_t);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)



{

  uint64_t value1;

  

  if (0 < (int)argument2) {

    value1 = (uint64_t)argument2;

    do {

      if (argument1 != 0) {

        hclSimClothData_ParticleData_ctor((uint64_t)(argument1));

      }

      argument1 = argument1 + 0x10;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}
}   // namespace f4m_141ec2ca0

// @f4 0x141ec2e10
// hclSimClothInstance::operator new   hclsimclothinstance.h:34
namespace f4m_141ec2e20 {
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
void* hclSimClothInstance_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ec2e20

// @f4 0x141ec2e70
// hkArrayBase<hclSimClothData::CollidablePinchingData>::_pushBack   hkarray.inl:274
namespace f4m_141ec2e80 {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { int a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace f4m_141ec2e80

// @f4 0x141ec2ed0
// hkArrayBase<hclSimClothData::ParticleData>::_reserve   hkarray.inl:76
namespace f4m_141ec2ee0 {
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
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141ec2ee0

// @f4 0x141ec2fc0
// hkArray<hclSimClothData::CollidablePinchingData,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141ec2fd0 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls_141ec2fd0 {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void hkArray_pushBack(Cls_141ec2fd0* self, void** item)
{
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (self->size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 8);
    }
    int32_t index = static_cast<int32_t>(self->size);
    void** slot = &self->data[index];
    if (slot != nullptr) {
        *slot = *item;
    }
    self->size++;
}
}   // namespace f4m_141ec2fd0

// @f4 0x141ec3020
// hkArray<hclSimClothData::ParticleData,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141ec3030 {
struct Elem_141ec3030
{
    char pad[0x10];
};

struct Array_141ec3030
{
    Elem_141ec3030* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_setSize(int newSize);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, Array_141ec3030* self, int newCapacity, int elemSize);
void hclSimClothData_ParticleData_ctor(Elem_141ec3030* e);

void Array_141ec3030::hkArray_setSize(int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int wanted = newSize;
        if (newSize < grown)
            wanted = grown;
        bool result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, wanted, 0x10);
    }
    int count = newSize - size;
    Elem_141ec3030* e = &data[size];
    for (int i = 0; i < count; ++i)
    {
        if (e)
            hclSimClothData_ParticleData_ctor(e);
        ++e;
    }
    size = newSize;
}
}   // namespace f4m_141ec3030
