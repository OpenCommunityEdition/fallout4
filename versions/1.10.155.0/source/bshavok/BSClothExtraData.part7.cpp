#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141da7ec0
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::Add<hclClothData *>   bstarray.inl:629
namespace f4m_141da7ed0 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(RefCountedObject* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    RefCountedObject* object;
};

struct RefCountedPointerArray_141da7ed0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t BSTArray_Add(RefCountedPointerArray_141da7ed0* array, RefCountedObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(item);
    }
    return index;
}
}   // namespace f4m_141da7ed0

// @f4 0x141da7fe0
// BSCRC32::CRC<hkRefPtr<hkaSkeleton> >   bscrc32.h:107
namespace f4m_141da7ff0 {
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
}   // namespace f4m_141da7ff0

// @f4 0x141da8000
// BSCRC32::CRC<hkRefPtr<hkaSkeleton> >   bscrc32.h:96
namespace f4m_141da8010 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141da8010

// @f4 0x141da8af0
// BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_141da8b00 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141da8b00

// @f4 0x141da8c20
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da8c30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da8c30

// @f4 0x141da9120
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da9130 {
void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear_2(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_141da9130

// @f4 0x141da9310
// BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy>::~BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy>   bstscattertable.h:73
namespace f4m_141da9320 {
// Releases a handle: clears its second word, then, when the object is live (upper half of its count word set),
// atomically decrements the 16-bit reference count in the low half of +8 and destroys the object (virtual slot 3)
// when it reaches zero; finally clears the object pointer. Real names unknown.

class Counted141da9320
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Destroy();   // slot 3

    bool DecRef() throw()
    {
        long oldValue, newValue;
        do {
            oldValue = refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(&refCount, newValue, oldValue) != oldValue);
        return (uint16_t)newValue == 0;
    }

    union
    {
        volatile long refCount;   // 08: low 16 bits count, high 16 bits live marker
        struct
        {
            uint16_t count;       // 08
            uint16_t live;        // 0a
        };
    };
};

struct CountedPtr141da9320
{
    void Reset() throw()
    {
        Counted141da9320* p = object;
        if (p && p->live != 0) {
            if (p->DecRef())
                p->Destroy();
        }
        object = 0;
    }

    Counted141da9320* object;   // 00
};

struct Handle141da9320
{
    void Release();

    CountedPtr141da9320 ptr;    // 00
    void* extra;                // 08
};

void Handle141da9320::Release()
{
    extra = 0;
    ptr.Reset();
}
}   // namespace f4m_141da9320

// @f4 0x141da93f0
// BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton> >::~BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton> >   bstset.h:31
namespace f4m_141da9400 {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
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
}   // namespace f4m_141da9400

// @f4 0x141da9450
// hkRefPtr<hclClothData>::~hkRefPtr<hclClothData>   hkrefptr.inl:61
namespace f4m_141da9460 {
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
}   // namespace f4m_141da9460

// @f4 0x141da9660
// hkRefPtr<hclClothData>::operator=   hkrefptr.inl:73
namespace f4m_141da9670 {
// A reference-counted object with a packed 32-bit word: the low half is the
// reference count and the high half is a lock/flag word.
struct RefCountedObject {
    void* vtable;            // 0x00
    uint16_t refCount;       // 0x08
    uint16_t refFlags;       // 0x0a
};

struct RefHandle {
    RefCountedObject* object; // 0x00

    // src: reasoned name from interlocked intrusive-refcount reassignment
    void assign(const RefHandle& other);
};

static uint32_t adjustRefCount(RefCountedObject* object, uint32_t delta)
{
    uint32_t* word = (uint32_t*)&object->refCount;
    uint32_t old;
    uint32_t next;
    for (;;) {
        old = *word;
        next = (old & 0xFFFF0000u) | ((old + delta) & 0xFFFFu);
        if (_InterlockedCompareExchange((long*)word, (long)next, (long)old) == (long)old)
            break;
    }
    return next;
}

void RefHandle::assign(const RefHandle& other)
{
    RefHandle* self = this;
    RefCountedObject* incoming = other.object;
    if (incoming && incoming->refFlags)
        adjustRefCount(incoming, 1u);

    RefCountedObject* previous = self->object;
    if (previous && previous->refFlags) {
        uint32_t left = adjustRefCount(previous, 0xFFFFFFFFu);
        if ((uint16_t)left == 0) {
            void** vt = (void**)previous->vtable;
            ((void (__fastcall*)(RefCountedObject*))vt[3])(previous);
        }
    }
    self->object = other.object;
}
}   // namespace f4m_141da9670

// @f4 0x141da9840
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyValues<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatte   bstset.h:171
namespace f4m_141da9850 {
void BSTScatterTableBase_SetAtImpl_2(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_op_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_2(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_141da9850

// @f4 0x141da9860
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTable   bstset.h:155
namespace f4m_141da9870 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_2(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_op_call(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_2(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_141da9870

// @f4 0x141da98a0
// BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141da98b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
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
}   // namespace f4m_141da98b0

// @f4 0x141da9900
// hkRefPtr<hclClothData>::`scalar deleting destructor'
namespace f4m_141da9910 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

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
struct hkRefPtr_141da9910 {
    hkRefPtr_141da9910& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141da9910& hkRefPtr_141da9910::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141da9910

// @f4 0x141da9ac0
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141da9ad0 {
// Reference-counted base of the Havok objects held by the array.  src: Havok 2014.1.0 SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    int getMemorySizeAndFlags() const
    {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    uint32_t m_memSizeAndRefCount;
};

inline void hkReferencedObject::addReference() const
{
    if (getMemorySizeAndFlags() != 0)
    {
        uint32_t* address = const_cast<uint32_t*>(&m_memSizeAndRefCount);
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = *address;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) + 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(address), static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
    }
}

// Smart pointer that adds a reference to the object it copies.  src: Havok 2014.1.0 SDK
template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_3(ArrayStorage* array, const hkRefPtr<hkReferencedObject>& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(hkRefPtr<hkReferencedObject>));
    if (index != static_cast<uint32_t>(-1))
    {
        hkRefPtr<hkReferencedObject>* slot = static_cast<hkRefPtr<hkReferencedObject>*>(array->allocator.data) + index;
        if (slot)
        {
            new (slot) hkRefPtr<hkReferencedObject>(value);
        }
    }
    return index;
}
}   // namespace f4m_141da9ad0

// @f4 0x141da9b60
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141da9b70 {
struct HkRefPtrHclClothData;  // hkRefPtr<hclClothData>

// BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothData>) */);
}
}   // namespace f4m_141da9b70

// @f4 0x141da9be0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_141da9bf0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141da9bf0

// @f4 0x141da9c30
// BSTObjectArena<hkRefPtr<hclClothData>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141da9c40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141da9c40

// @f4 0x141da9d10
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da9d20 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray_141da9d20 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_2(RefCountedArray_141da9d20* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141da9d20

// @f4 0x141daa100
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141daa110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141daa110

// @f4 0x141daa160
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141daa170 {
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

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141daa170 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141daa170(hkRefPtrArray_141daa170* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141daa170

// @f4 0x141daa2d0
// BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:236
namespace f4m_141daa2e0 {
struct HashEntry_141daa2e0
{
    uint64_t value;     // 00
    HashEntry_141daa2e0* next;    // 08
};

struct HashTable_141daa2e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141daa2e0* BSTScatterTableKernel_GetNewEntry(HashTable_141daa2e0* table, HashEntry_141daa2e0* entries)
{
    HashEntry_141daa2e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141daa2e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141daa2e0

// @f4 0x141daa320
// BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:171
namespace f4m_141daa330 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141daa330 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141daa330(const Entry_141daa330* a_it, const Entry_141daa330* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141daa330* BSTScatterTableKernel_GetOccupied(Entry_141daa330* a_begin, Entry_141daa330* a_end)
{
    while (IsEmpty_141daa330(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141daa330

// @f4 0x141daa350
// BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >::Hash   bstscattertable.h:1634
namespace f4m_141daa360 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141daa360

// @f4 0x141daa3c0
// BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:148
namespace f4m_141daa3d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141daa3d0

// @f4 0x141daa3d0
// BSTObjectArena<hkRefPtr<hclClothData>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_141daa3e0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141daa3e0

// @f4 0x141daa3e0
// BSTObjectArena<hkRefPtr<hclClothData>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_141daa3f0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141daa3f0

// @f4 0x141daa3f0
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141daa400 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141daa400

// @f4 0x141daa410
// BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_141daa420 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141daa420

// @f4 0x141daa420
// BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton> >::QKey   bstset.h:32
namespace f4m_141daa430 {
void* BSTSetKeyValuePolicy_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141daa430

// @f4 0x141daa460
// BSTScatterTableKernel<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:163
namespace f4m_141daa470 {
extern char DAT_1438537d8;

char *BSTScatterTableKernel_QTerminatorAddr() { return &DAT_1438537d8; }
}   // namespace f4m_141daa470

// @f4 0x141daa470
// BSTScatterTableEntry<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_141daa480 {
void* BSTScatterTableEntry_QValue(void* value)
{
    return value;
}
}   // namespace f4m_141daa480

// @f4 0x141daa480
// BSTSetKeyValuePolicy<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton> >::QValue   bstset.h:33
namespace f4m_141daa490 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_141daa490

// @f4 0x141daa630
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141daa640 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141daa640

// @f4 0x141daa810
// BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1077
namespace f4m_141daa820 {
struct HashMap_141daa820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141daa820* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141daa820* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141daa820* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141daa820

// @f4 0x141daab70
// BSTObjectArena<hkRefPtr<hclClothData>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141daab80 {
struct StreamBlock
{
    uint8_t bytes[256];
    const uint8_t* continuation;
};

struct StreamSource;
struct StreamCursor
{
    const uint8_t* position;
    StreamSource* source;

    StreamCursor(const uint8_t* cursor, StreamSource* owner)
        : position(cursor), source(owner)
    {
    }

    StreamCursor(const StreamCursor& other)
        : position(other.position), source(other.source)
    {
    }
};

struct StreamReader
{
    void* dispatch;
    StreamSource* source;
    StreamBlock* firstBlock;
    StreamBlock* activeBlock;
    StreamBlock* finalBlock;
    const uint8_t* position;
    const uint8_t* limit;

    const uint8_t* GetContinuation() const
    {
        const uint8_t* cursor = position;
        if (activeBlock && cursor >= activeBlock->bytes + sizeof(activeBlock->bytes))
        {
            if (activeBlock->continuation)
                cursor = activeBlock->continuation;
        }
        return cursor;
    }

    StreamCursor BSTObjectArena_begin() const;
};

StreamCursor StreamReader::BSTObjectArena_begin() const
{
    return limit == position
        ? StreamCursor(GetContinuation(), 0)
        : StreamCursor(source ? limit : 0, source);
}
}   // namespace f4m_141daab80
