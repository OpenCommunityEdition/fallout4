#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "NiRefObject.h"
#include "Actor.h"
#include "Setting.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include <utility>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "NiPointer.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140f15ef0
// Find<NiPointer<BSTempEffect>,ArrayEqualFunctor<NiPointer<BSTempEffect>,BSTempEffect *>,BSTArrayHeapAllocator,BSTempEffect *>   bstarrayalg.h:197
namespace f4m_140f15f00 {
// A searchable registry: an array of tracked pointers plus the entry count.
struct Registry {
    void** entries;         // +0x00
    void* pad08;            // +0x08
    unsigned int count;     // +0x10
};

// Finds the first entry equal to *keyPtr, searching from start; returns its index or -1.
int Find_4(Registry* self, void** keyPtr, unsigned int start) {
    int result = -1;
    for (unsigned int i = start; i < self->count && result == -1; i++) {
        if (self->entries[i] == *keyPtr) {
            result = (int)i;
        }
    }
    return result;
}
}   // namespace f4m_140f15f00

// @f4 0x140f15f40
// Find<NiPointer<BSTempEffect>,BSTArrayHeapAllocator,BSTempEffect *>   bstarrayalg.h:220
namespace f4m_140f15f50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f15f50

// @f4 0x140f189d0
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f189e0 {
struct Counted_140f189e0
{
    virtual ~Counted_140f189e0();

    volatile long refCount; // 0x08
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array_140f189e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_6();
};

// Destructor: releases every element and frees the storage.
void Array_140f189e0::BSTArray_dtor_6()
{
    if (data)
    {
        Counted_140f189e0** element = static_cast<Counted_140f189e0**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            Counted_140f189e0* object = *element;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
            {
                delete object;
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f189e0

// @f4 0x140f18d70
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::operator=   bsautolock.h:118
namespace f4m_140f18d80 {
// Holds a locked BSSpinLock pointer; assigning a different lock locks the new one and releases the old one.
struct LockRef_140f18d80
{
    LockRef_140f18d80* BSAutoLock_op_assign(BSSpinLock* newLock);

    BSSpinLock* lock;
};

LockRef_140f18d80* LockRef_140f18d80::BSAutoLock_op_assign(BSSpinLock* newLock)
{
    if (newLock != lock)
    {
        newLock->Lock();
        if (lock)
            lock->Unlock();
        lock = newLock;
    }
    return this;
}
}   // namespace f4m_140f18d80

// @f4 0x140f198f0
// BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140f19900 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f19900

// @f4 0x140f1a660
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a670 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_6(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140f1a670

// @f4 0x140f1ab00
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f1ab10 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140f1ab10
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_4(RefObjectPtrArray_140f1ab10* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140f1ab10
