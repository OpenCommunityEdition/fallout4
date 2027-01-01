#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720930
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::StoreCast<hkbNode const *>   hkpointermap.h:91
namespace f4m_141720940 {
void* hkPointerMap_StoreCast(void* value)
{
    return value;
}
}   // namespace f4m_141720940

// @f4 0x1417209a0
// hkRefPtr<hkbPhysicsInterface>::hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:49
namespace f4m_1417209b0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1417209b0 {
    hkRefPtr_1417209b0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_1417209b0::hkRefPtr_1417209b0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_1417209b0

// @f4 0x1417209f0
// hkRefPtr<hkbPhysicsInterface>::hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:11
namespace f4m_141720a00 {
struct C141720a00 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor step that clears the vtable and returns the object
C141720a00* hkRefPtr_ctor(C141720a00* self)
{
    self->vptr = 0;
    return self;
}
}   // namespace f4m_141720a00

// @f4 0x141720a50
// hkRefPtr<hkbPhysicsInterface>::~hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:61
namespace f4m_141720a60 {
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
void hkRefPtr_dtor(SharedObject** slot)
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
}   // namespace f4m_141720a60

// @f4 0x141720ab0
// hkRefPtr<hkbPhysicsInterface>::operator=   hkrefptr.inl:73
namespace f4m_141720ac0 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_141720ac0 {
    RefCountedObject* object;
};

void hkRefPtr_op_assign(RefPtr_141720ac0* self, RefPtr_141720ac0* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_141720ac0

// @f4 0x141720b50
// hkRefPtr<hkbPhysicsInterface>::operator=   hkrefptr.inl:109
namespace f4m_141720b60 {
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

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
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
}   // namespace f4m_141720b60

// @f4 0x141720de0
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141720df0 {
int hkMapBase_findKey(void* object, long long key);

struct Object_141720df0 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey(Object_141720df0* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_141720df0
