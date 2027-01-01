#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>

// @f4 0x140722230
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140722240 {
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
}   // namespace f4m_140722240

// @f4 0x1407222d0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::~BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407222e0 {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1407222e0

// @f4 0x140722340
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140722350 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BGSPackageDataNameMap_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BGSPackageDataNameMap_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140722350

// @f4 0x1407223a0
// BGSPackageDataNameMap::~BGSPackageDataNameMap
namespace f4m_1407223b0 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct NameMapData_1407223b0
{
    BSFixedString name;
    uint64_t value;
};

class NameMapArray_1407223b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~NameMapArray_1407223b0() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                NameMapData_1407223b0* e = (NameMapData_1407223b0*)data;
                uint64_t i = n;
                do {
                    e->name.~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSPackageDataNameMap
{
public:
    ~BGSPackageDataNameMap() throw();

    uint64_t refCount;                 // 0x00
    NameMapArray_1407223b0 NameMap;    // 0x08
};

// src: PC_PDB_2019 0x1407223b0
BGSPackageDataNameMap::~BGSPackageDataNameMap() throw()
{
}
}   // namespace f4m_1407223b0

// @f4 0x140722410
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140722420 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BGSPackageDataNameMap_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BGSPackageDataNameMap_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140722420

// @f4 0x140722490
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1407224a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSPackageDataNameMap_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BGSPackageDataNameMap_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1407224a0

// @f4 0x140722550
// BGSPackageDataNameMap::`scalar deleting destructor'
namespace f4m_140722560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSPackageDataNameMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSPackageDataNameMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSPackageDataNameMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140722560

// @f4 0x1407225b0
// TESCustomPackageData::`scalar deleting destructor'
namespace f4m_1407225c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESCustomPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESCustomPackageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESCustomPackageData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407225c0

// @f4 0x140722660
// TESCustomPackageData::QData   packagedatacustom.h:75
namespace f4m_140722670 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* TESCustomPackageData_QData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140722670

// @f4 0x140722690
// BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Release   bstsmartpointer.h:428
namespace f4m_1407226a0 {
struct SharedData
{
    volatile long referenceCount;
};

struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSPackageDataNameMap_dtor(SharedData* data);
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* allocation, bool aligned);

void BSTSmartPointerIntrusiveRefCount_Release(SharedData* data)
{
    if (data && _InterlockedDecrement(&data->referenceCount) == 0)
    {
        BGSPackageDataNameMap_dtor(data);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
}
}   // namespace f4m_1407226a0

// @f4 0x142a62f90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a62fa0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a62fa0

// @f4 0x142a62fb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a62fc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a62fc0
