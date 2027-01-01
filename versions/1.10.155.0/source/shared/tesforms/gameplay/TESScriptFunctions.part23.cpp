#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <limits.h>
#include "BSFixedString.h"
#include <emmintrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <functional>

// @f4 0x1405150b0
// BSAnimationGraphManager::VisitActiveGraph<RequestIdleFunctor>   bsanimationgraphmanager.h:183
namespace f4m_1405150c0 {
struct SelectedObject;
struct ObjectHandle;
struct SpinLock;

extern __declspec(thread) int32_t etMemContextS;

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
void RequestIdleFunctor_op_call(ObjectHandle* output, SelectedObject* const* object);

struct SpinLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct SelectionAccess
{
    SpinLock* lock;

    void Enter(SpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};

struct SelectionArray
{
    uint32_t storageFlags;
    union
    {
        SelectedObject** allocated;
        SelectedObject* embedded[1];
    };
    uint32_t count;

    SelectedObject** Data()
    {
        return storageFlags & 0x80000000u ? embedded : allocated;
    }
};

struct ObjectSelection
{
    static const size_t objectsOffset = 0x40;
    static const size_t lockOffset = 0xc8;
    static const size_t selectedIndexOffset = 0xd8;

    SelectionArray& Objects()
    {
        return *reinterpret_cast<SelectionArray*>(reinterpret_cast<char*>(this) + objectsOffset);
    }

    SpinLock& Lock()
    {
        return *reinterpret_cast<SpinLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }

    uint32_t SelectedIndex() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + selectedIndexOffset);
    }

    void BSAnimationGraphManager_VisitActiveGraph(ObjectHandle* output);
};

void ObjectSelection::BSAnimationGraphManager_VisitActiveGraph(ObjectHandle* output)
{
    AllocationContextScope allocation;
    allocation.Enter(0x73);

    SelectionAccess access;
    access.Enter(Lock());
    const uint32_t index = SelectedIndex();
    if (index < Objects().count)
        RequestIdleFunctor_op_call(output, Objects().Data() + index);
    access.Leave();

    allocation.Leave();
}
}   // namespace f4m_1405150c0

// @f4 0x140515790
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::~BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1405157a0 {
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

    void BSTArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1405157a0

// @f4 0x1405157c0
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1405157d0 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x8];
    RefCounted** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor(Object* object)
{
    RefCounted** entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* entry = *entries;
                if (entry != NULL && _InterlockedDecrement(&entry->refCount) == 0)
                    entry->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_1405157d0

// @f4 0x140515960
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:515
namespace f4m_140515970 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140515970

// @f4 0x1405159a0
// std::function<void __cdecl(BSFixedString &)>::~function<void __cdecl(BSFixedString &)>   functional:637
namespace f4m_1405159b0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1405159b0

// @f4 0x1405169d0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405169e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405169e0

// @f4 0x140516a00
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140516a10 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

class ScrapHeap;

// src: reasoned name. A scrap-heap array of NiPointers: the allocator (heap, block, capacity) and the count at +0x18.
class ScrapPointerArray {
public:
    void BSScrapArrayAllocator_Deallocate();  // returns the block to its scrap heap (the scrap allocator's Deallocate)
    void BSTArray_Clear_5(bool freeMemory);

    ScrapHeap* heap;    // 00
    NiPointer* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Drops every element's reference, optionally gives the block back, and empties the array.
void ScrapPointerArray::BSTArray_Clear_5(bool freeMemory)
{
    if (data) {
        NiPointer* item = data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            item[i].~NiPointer();
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140516a10

// @f4 0x140516ad0
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140516ae0 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_140516ae0

// @f4 0x1405174e0
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_1405174f0 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_1405174f0

// @f4 0x140517580
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_140517590 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140517590
