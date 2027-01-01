#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "NiObject.h"
#include <atomic>
#include "MemoryManager.h"
#include "havok_base.h"
#include <cstdlib>
#include <cstring>

// @f4 0x140f9e120
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>,NiPointer<bhkPhysicsSystem>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >,BSTScatterTableHea   bstscattertable.h:1098
namespace f4m_140f9e130 {
struct KeyObject;

void BSCRC32_GenerateCRC(uint32_t& crc, const KeyObject* value, uint32_t seed);

// Reference-counted key held by pointer.
struct KeyPointer
{
    KeyObject* object;
};

struct ScatterEntry
{
    KeyObject* key;
    ScatterEntry* next;
};

// Hash table keyed by an object pointer (entries at +0x20).
struct KeyedTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry* table, uint32_t hash, const KeyPointer& key, const void* value, const void* extra);
    void BSTScatterTableBase_Rehash();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl(const KeyPointer& key, const void* value, const void* extra);
};

// Inserts the key, growing the table until the insert finds room.
bool KeyedTable::BSTScatterTableBase_SetAtIfNotPresentImpl(const KeyPointer& key, const void* value, const void* extra)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key.object, 0);
    uint32_t hash = crc;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, key, value, extra)) == 0)
        BSTScatterTableBase_Rehash();
    return result == 1;
}
}   // namespace f4m_140f9e130

// @f4 0x140f9ee70
// hkRefPtr<BSRagdollContactListenerModifier>::~hkRefPtr<BSRagdollContactListenerModifier>   hkrefptr.inl:61
namespace f4m_140f9ee80 {
class hkClass;

class hkReferencedObject140f9ee80 {
public:
    virtual ~hkReferencedObject140f9ee80();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9ee80 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9ee80 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9ee80(hkReferencedObject140f9ee80*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9ee80* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9ee80

// @f4 0x140f9eed0
// hkRefPtr<hknpRagdoll>::~hkRefPtr<hknpRagdoll>   hkrefptr.inl:61
namespace f4m_140f9eee0 {
class hkClass;

class hkReferencedObject140f9eee0 {
public:
    virtual ~hkReferencedObject140f9eee0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9eee0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9eee0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9eee0(hkReferencedObject140f9eee0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9eee0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9eee0

// @f4 0x140f9f190
// hkRefPtr<hknpRagdoll>::operator=   hkrefptr.inl:109
namespace f4m_140f9f1a0 {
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
}   // namespace f4m_140f9f1a0
