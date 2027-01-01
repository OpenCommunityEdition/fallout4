#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <string.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <string>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141290d00
// BSCRC32::CRC<Inventory3DManager *>   bscrc32.h:107
namespace f4m_141290d10 {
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
}   // namespace f4m_141290d10

// @f4 0x141290d20
// BSCRC32::CRC<Inventory3DManager *>   bscrc32.h:96
namespace f4m_141290d30 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141290d30

// @f4 0x141290d40
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:606
namespace f4m_141290d50 {
struct ScatterTableEntry141290d50
{
    uint64_t key;
    ScatterTableEntry141290d50* next;
};

struct ScatterTable141290d50
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141290d50* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141290d50(ScatterTable141290d50* table, ScatterTableEntry141290d50* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141290d50* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141290d50* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141290d50* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141290d50

// @f4 0x141290ef0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::ConstructItems<TESForm *,TESBoundObject *,NiPointer<NiAVObject>,float,unsigned __int64,NiCamera *>   bstarray.inl:1422
namespace f4m_141290f00 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Elem_141290f00
{
    char pad[0xa0];
};

struct Obj_141290f00
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Holder_141290f00
{
    Elem_141290f00* elems;
};

struct Ref_141290f00
{
    Obj_141290f00* p;
};

void LoadedInventoryModel_ctor(Elem_141290f00* elem, void* a, void* b, Ref_141290f00* ref, float f, void* c, void* d);

void BSTArray_ConstructItems(Holder_141290f00* self, uint32_t index, uint32_t count, void* a, void* b, Ref_141290f00* ref, float f, void* c, void* d)
{
    Elem_141290f00* elem = &self->elems[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (elem)
            LoadedInventoryModel_ctor(elem, a, b, ref, f, c, d);
        ++elem;
    }
    Obj_141290f00* p = ref->p;
    if (p)
    {
        if (AtomicDecrement(&p->refCount) == 0)
            p->Destroy();
    }
}
}   // namespace f4m_141290f00

// @f4 0x141291910
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_141291920 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141291920

// @f4 0x141292ad0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141292ae0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForA0ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0xa0);
    return fields;
}
}   // namespace f4m_141292ae0

// @f4 0x141293130
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask   inventory3dmanager.h:336
namespace f4m_141293140 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);

enum IO_TASK_PRIORITY {
    kPriority_3 = 3
};

class QueuedFile {
public:
    virtual void vfn0();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual void vfn0();
    };
};

template <class T>
class EntryDB {};
}

namespace BSMaterialDB {
struct DBTraits {};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);

    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct SmallArrayStandin {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSTArrayBase base;
    uint32_t unk24;

    SmallArrayStandin() : capacityAndFlags(0x80000000) {
        BSTArrayBase_ctor(&base);
    }
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abFlag),
          unkb0(0xffffffff) {}

    SmallArrayStandin entries;
    uint32_t unkb0;
    uint32_t unkb4;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapTextureLoadTask : public QueuedFile {};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);

    HeapArrayStandin MaterialsToLoadA;
};

// src: PC_PDB_2019 0x141293140
NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask(
    NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>(kPriority_3, apParent, true) {}
}
}   // namespace f4m_141293140

// @f4 0x1412934c0
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1024
namespace f4m_1412934d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1412934d0

// @f4 0x141293840
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::~NewInventoryMenuItemMaterialSwapMaterialLoadTask
namespace f4m_141293850 {
// Fixed string element stored in the array.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Heap array of fixed strings.  src: reasoned name
struct FixedStringArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Resets the string array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Destroys the object at +0x88.  src: reasoned name
void BSTArray_Clear(void* object, uint8_t mode);

// Destroys the object at +0x60.  src: reasoned name
void IEntryDB_PostFlushNotify_dtor(void* object);

// Base destructor.  src: reasoned name
void QueuedFile_dtor(void* self);

// Object teardown.  src: reasoned name
struct TeardownOwner {
    char pad000[0x60];
    char member060[0x28];   // +0x60
    char member088[0x20];   // +0x88
    char member0a8[0x10];   // +0xa8
    FixedStringArray strings;   // +0xb8
};

// Destroys the object and its string array.  src: reasoned name
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(TeardownOwner* self)
{
    FixedStringArray* strings = &self->strings;
    if (strings->allocator.data) {
        uint32_t count = strings->size;
        if (count) {
            BSFixedString* element = (BSFixedString*)strings->allocator.data;
            for (uint32_t i = 0; i < count; ++i)
                element[i].~BSFixedString();
        }
        strings->allocator.Deallocate();
        strings->size = 0;
    }

    BSTArrayBase_dtor(&strings->size);
    BSTArrayHeapAllocator_dtor(strings);
    BSTArray_Clear(self->member088, 1);
    BSTArrayBase_dtor((uint32_t*)self->member0a8);
    IEntryDB_PostFlushNotify_dtor(self->member060);
    QueuedFile_dtor(self);
}
}   // namespace f4m_141293850

// @f4 0x1412939a0
// NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::operator=   nismartpointer.h:155
namespace f4m_1412939b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1412939b0

// @f4 0x1412939e0
// NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::operator=   nismartpointer.h:155
namespace f4m_1412939f0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1412939f0

// @f4 0x141293f70
// BSTScatterTableEntry<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141293f80 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141293f80

// @f4 0x1412941f0
// Inventory3DManager::`scalar deleting destructor'
namespace f4m_141294200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Inventory3DManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Inventory3DManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Inventory3DManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294200

// @f4 0x141294250
// LoadedInventoryModel::`scalar deleting destructor'
namespace f4m_141294260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BaseLoadedInventoryModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedInventoryModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BaseLoadedInventoryModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294260

// @f4 0x1412942b0
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask::`scalar deleting destructor'
namespace f4m_1412942c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_scalar_deleting_dest(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412942c0

// @f4 0x141294310
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::`scalar deleting destructor'
namespace f4m_141294320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_scalar_deleting_destr(void* apArg1, int apArg2)
{
    nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_141294320

// @f4 0x141294900
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141294910 {
struct LoadedInventoryModel;  // LoadedInventoryModel

// BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>
struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedInventoryModelArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 160  /* sizeof(LoadedInventoryModel) */);
}
}   // namespace f4m_141294910

// @f4 0x141294940
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_141294950 {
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
}   // namespace f4m_141294950

// @f4 0x141294cd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141294ce0 {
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
}   // namespace f4m_141294ce0

// @f4 0x1412951a0
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1340
namespace f4m_1412951b0 {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* BSTScatterTableBase_EndImpl(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace f4m_1412951b0

// @f4 0x1412954b0
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:236
namespace f4m_1412954c0 {
struct HashEntry_1412954c0
{
    uint64_t value;     // 00
    HashEntry_1412954c0* next;    // 08
};

struct HashTable_1412954c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1412954c0* BSTScatterTableKernel_GetNewEntry(HashTable_1412954c0* table, HashEntry_1412954c0* entries)
{
    HashEntry_1412954c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1412954c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1412954c0

// @f4 0x141295610
// BSTScatterTableDefaultHashPolicy<Inventory3DManager *>::Hash   bstscattertable.h:1634
namespace f4m_141295620 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141295620

// @f4 0x141295690
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1412956a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 160);
}
}   // namespace f4m_1412956a0

// @f4 0x141295730
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141295740 {
struct LoadedInventoryModel;  // LoadedInventoryModel

// BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>
struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedInventoryModelArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 160  /* sizeof(LoadedInventoryModel) */);
}
}   // namespace f4m_141295740

// @f4 0x141295760
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:148
namespace f4m_141295770 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141295770

// @f4 0x1412957b0
// Inventory3DManager::QActive   inventory3dmanager.h:94
namespace f4m_1412957c0 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

bool Inventory3DManager_QActive(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1412957c0

// @f4 0x1412957c0
// nsInventory3DManager::NewInventoryMenuItemLoadTask::QBound   inventory3dmanager.h:266
namespace f4m_1412957d0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* nsInventory3DManager_NewInventoryMenuItemLoadTask_QBound(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1412957d0

// @f4 0x1412957f0
// Inventory3DManager::QInputEnabled   inventory3dmanager.h:122
namespace f4m_141295800 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Inventory3DManager_QInputEnabled(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
    bool value2 = value1 == 0;
    return value2;
}
}   // namespace f4m_141295800

// @f4 0x141295810
// BSTScatterTableEntry<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_141295820 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141295820

// @f4 0x141295830
// BSTSetKeyValuePolicy<Inventory3DManager *,Inventory3DManager *>::QKey   bstset.h:32
namespace f4m_141295840 {
// Returns the pointer it is given (an identity accessor).
void* BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace f4m_141295840

// @f4 0x1412958b0
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:163
namespace f4m_1412958c0 {
extern char DAT_143808000;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143808000;
}
}   // namespace f4m_1412958c0

// @f4 0x1412958e0
// BSTScatterTableEntry<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_1412958f0 {
void* BSTScatterTableEntry_QValue(void* value)
{
    return value;
}
}   // namespace f4m_1412958f0

// @f4 0x141295900
// BSTSetKeyValuePolicy<Inventory3DManager *,Inventory3DManager *>::QValue   bstset.h:33
namespace f4m_141295910 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_141295910

// @f4 0x141295910
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::RBegin   bstarray.inl:328
namespace f4m_141295920 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* BSTArray_RBegin(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)(apThis->u10 - 1) * 5) << 5) + apThis->u0;
	return apArg1;
}
}   // namespace f4m_141295920

// @f4 0x141295bb0
// BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:691
namespace f4m_141295bc0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, entries, count, key, &removed);
}
}   // namespace f4m_141295bc0

// @f4 0x141295bf0
// BSTSetBase<BSTSetTraits<Inventory3DManager *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_141295c00 {
struct UnkTable_141295c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141295c00
{
    uint64_t unk00;
    UnkTable_141295c00 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_141295c00* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_141295c00* owner, uint64_t* key)
{
    UnkTable_141295c00* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141295c00

// @f4 0x141295c90
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1159
namespace f4m_141295ca0 {
struct HashMap_141295ca0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_141295ca0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141295ca0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141295ca0

// @f4 0x141296030
// BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *,Inventory3DManager *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<Inventory3DManager *>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_141296040 {
struct HashMap_141296040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141296040* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141296040* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_141296040* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141296040

// @f4 0x1412963d0
// BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1412963e0 {
// A 0xA0-byte record kept by value in an array.
struct Entry
{
    char bytes[0xA0];
};

struct EntryArray
{
    Entry* entries;

    void BSTArray_Swap(uint32_t first, uint32_t second);
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);

// Swaps two entries through a stack buffer.
void EntryArray::BSTArray_Swap(uint32_t first, uint32_t second)
{
    Entry scratch;
    BSTArrayInternal_SwapElements(&entries[first], &entries[second], &scratch, sizeof(Entry));
}
}   // namespace f4m_1412963e0

// @f4 0x141296410
// BSTArrayInternal::SwapItems<LoadedInventoryModel,160>::Swap   bstarray.inl:1231
namespace f4m_141296420 {
void BSTArrayInternal_SwapElements(void* a, void* b, void* buffer, uint32_t size);

void BSTArrayInternal_SwapItems_Swap(void* a, void* b)
{
    uint8_t buffer[0xa0];
    BSTArrayInternal_SwapElements(a, b, buffer, sizeof(buffer));
}
}   // namespace f4m_141296420
