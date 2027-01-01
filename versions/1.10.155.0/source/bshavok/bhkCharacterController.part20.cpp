#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <new>
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x141da1130
// BSScrapArray<hknpBody const *>::BSScrapArray<hknpBody const *>   bsscraparray.inl:35
namespace f4m_141da1140 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1140

// @f4 0x141da1230
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141da1240 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_ctor_4(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1240

// @f4 0x141da1a80
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::~BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141da1a90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141da1a90

// @f4 0x141da1f00
// hkRefPtr<hknpCapsuleShape>::~hkRefPtr<hknpCapsuleShape>   hkrefptr.inl:61
namespace f4m_141da1f10 {
struct FUN_141da1f10_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_dtor_2(FUN_141da1f10_Object** pointer)
{
    FUN_141da1f10_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_141da1f10

// @f4 0x141da1fc0
// hkRefPtr<hknpConvexShape>::~hkRefPtr<hknpConvexShape>   hkrefptr.inl:61
namespace f4m_141da1fd0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_4(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1fd0

// @f4 0x141da2260
// hknpCharacterState::operator new   hknpcharacterstate.h:49
namespace f4m_141da2270 {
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
void* hknpCharacterState_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da2270

// @f4 0x141da2290
// hknpCharacterStateManager::operator new   hknpcharacterstatemanager.h:25
namespace f4m_141da22a0 {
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
void* hknpCharacterStateManager_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da22a0

// @f4 0x141da23c0
// hknpCharacterState::operator delete   hknpcharacterstate.h:49
namespace f4m_141da23d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct IndexedObject;

// Per-thread handler reached through the thread's TLS block.
class IndexedObjectHandler
{
public:
    virtual ~IndexedObjectHandler();
    virtual void Unk01();
    virtual void Handle(IndexedObject* object, uint32_t index);
};

struct ThreadBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    IndexedObjectHandler* handler;
};

struct IndexedObject
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;

    void hknpCharacterState_op_delete(size_t defaultIndex);
};

// Passes the object to the thread's handler with its own index, or the given one when it has none.
void IndexedObject::hknpCharacterState_op_delete(size_t defaultIndex)
{
    size_t used = defaultIndex;
    if (index != 0xFFFF)
        used = index;
    ThreadBlock* block = static_cast<ThreadBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    block->handler->Handle(this, static_cast<uint32_t>(used));
}
}   // namespace f4m_141da23d0

// @f4 0x141da2410
// hkRefPtr<hknpCapsuleShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2420 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2420

// @f4 0x141da2530
// hkRefPtr<hknpConvexShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2540 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2540

// @f4 0x141da2fe0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_3(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_141da2ff0

// @f4 0x141da48f0
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141da4900 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4900

// @f4 0x141da4950
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141da4960 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4960

// @f4 0x141da49b0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141da49c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace f4m_141da49c0

// @f4 0x141da4a40
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141da4a50 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a50

// @f4 0x141da4a70
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141da4a80 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a80

// @f4 0x141da4af0
// BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::QBuffer   bstsingleton.h:212
namespace f4m_141da4b00 {
extern unsigned char DAT_146543ea0[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return DAT_146543ea0;
}
}   // namespace f4m_141da4b00

// @f4 0x141da4b60
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141da4b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141da4b70

// @f4 0x141da4b70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:360
namespace f4m_141da4b80 {
struct BSTScatterTableEntryUnsignedFloat {
    uint32_t key;
    uint32_t pad04;
    BSTScatterTableEntryUnsignedFloat* next;
};

struct BSTScatterTableKernelUnsignedFloat {
    uint8_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntryUnsignedFloat* pTerminator;

    bool QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x141da4b80
bool BSTScatterTableKernelUnsignedFloat::QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntryUnsignedFloat const* result = 0;
    if (apTable) {
        BSTScatterTableEntryUnsignedFloat const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4b80

// @f4 0x141da4bc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1138
namespace f4m_141da4bd0 {
extern "C" void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_uint_float_8 {
    uint32_t key;
    float value;
    BSTScatterTableEntry_uint_float_8* next;
};

struct BSTScatterTableBase_uint_float_8 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_uint_float_8* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_uint_float_8* pTable;

    bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x141da4bd0
bool BSTScatterTableBase_uint_float_8::QContainsKeyImpl(const uint32_t& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, aKey, 0);
    BSTScatterTableEntry_uint_float_8* result = nullptr;
    if (pTable) {
        BSTScatterTableEntry_uint_float_8* entry = pTable + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4bd0

// @f4 0x141da4f30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::RemoveAt   bsthashmap.h:410
namespace f4m_141da4f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(Object* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(&apArg1->m8, apArg2);
    return apArg2;
}
}   // namespace f4m_141da4f40

// @f4 0x141da5280
// hkArrayBase<hknpBSMaterial>::_pushBack   hkarray.inl:274
namespace f4m_141da5290 {
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5290 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5290 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5290 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArrayBase_pushBack(hknpBSMaterialTable_141da5290* table, void* lock, hknpBSMaterialSource_141da5290* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(lock, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5290* entry =
        (hknpBSMaterialEntry_141da5290*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5290

// @f4 0x141da5500
// hknpCharacterState::enterState   hknpcharacterstate.h:61
namespace f4m_141da5510 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_enterState() {
}
}   // namespace f4m_141da5510

// @f4 0x141da5520
// hknpCharacterState::leaveState   hknpcharacterstate.h:64
namespace f4m_141da5530 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_leaveState() {
}
}   // namespace f4m_141da5530

// @f4 0x141da5530
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141da5540 {
extern void* hkContainerHeapAllocator_s_alloc;
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5540 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5540 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5540 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArray_pushBack(hknpBSMaterialTable_141da5540* table, hknpBSMaterialSource_141da5540* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5540* entry =
        (hknpBSMaterialEntry_141da5540*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5540

// @f4 0x141da55b0
// hkRefPtr<bhkCharacterState>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141da55c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141da55c0
