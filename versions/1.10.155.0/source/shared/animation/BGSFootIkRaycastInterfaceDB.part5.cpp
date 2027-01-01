#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x1408086c0
// BSCRC32::CRC<hkbCharacter const *>   bscrc32.h:107
namespace f4m_1408086d0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1408086d0

// @f4 0x1408086e0
// BSCRC32::CRC<hkbCharacter const *>   bscrc32.h:96
namespace f4m_1408086f0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1408086f0

// @f4 0x140808fd0
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::BSTArray<CachedRaycastData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140808fe0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140808fe0

// @f4 0x140809600
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::~BSTArray<CachedRaycastData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140809610 {
// src: reasoned name. A 0x28-byte polymorphic item stored in place in the array.
class InPlaceArrayItem28 {
public:
    virtual ~InPlaceArrayItem28();

    char unk08[0x20];  // 08
};

// A BSTArray of 0x28-byte polymorphic items on the engine heap.
struct InPlaceItemArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray of in-place polymorphic items, one instance of the template, written out
// as a free function). Destroys every item in place, frees the block, then runs the base destructors.
void BSTArray_dtor(InPlaceItemArray28* array)
{
    InPlaceArrayItem28* items = static_cast<InPlaceArrayItem28*>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            items->~InPlaceArrayItem28();
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140809610

// @f4 0x1408098e0
// hkaRaycastInterface::operator delete   hkafootplacementiksolver.h:22
namespace f4m_1408098f0 {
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
void hkaRaycastInterface_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1408098f0

// @f4 0x140809920
// hkbSpatialQueryInterface::operator delete   hkbspatialqueryinterface.h:33
namespace f4m_140809930 {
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
void hkbSpatialQueryInterface_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_140809930

// @f4 0x14080a270
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14080a280 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 5;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14080a280

// @f4 0x14080a3c0
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14080a3d0 {
struct Element_14080a3d0
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner_14080a3d0
{
    Element_14080a3d0* elements;
};

void BSTArray_DestructItems(Owner_14080a3d0* owner, uint32_t index, uint32_t count)
{
    Element_14080a3d0* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_14080a3d0

// @f4 0x14080a5a0
// BSTScatterTableDefaultHashPolicy<hkbCharacter const *>::Hash   bstscattertable.h:1634
namespace f4m_14080a5b0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14080a5b0

// @f4 0x14080ac00
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14080ac10 {
// src: PC_PDB_2019 0x14080ac10

// The element type of the cached raycast array. This unit only needs its stride (0x28 bytes) and its
// virtual destructor: the array destroys items through the vtable.
class CachedRaycastData
{
public:
    virtual ~CachedRaycastData();

private:
    uint8_t m_body[0x20];
};

// The engine's dynamic array: the heap block of BSTArrayHeapAllocator, the element count of BSTArrayBase.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
    void DestructItems(uint32_t aiStart, uint32_t aiCount);
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t aiMinCount, uint32_t aiFrontCount,
                   uint32_t aiShiftCount, uint32_t aiBackCount, uint32_t aiItemSize);

// src: PC_PDB_2019 0x14080ac10
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bOK = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            if (size)
            {
                T* pItem = static_cast<T*>(data);
                size_t uiCount = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--uiCount);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bOK = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bOK = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bOK = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bOK)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (bOK)
        size = aiNewSize;
    return bOK;
}

template bool BSTArray<CachedRaycastData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace f4m_14080ac10
