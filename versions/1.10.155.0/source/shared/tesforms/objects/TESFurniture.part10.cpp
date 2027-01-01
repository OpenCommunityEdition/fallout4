#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1403178a0
// BSCRC32::CRC<TESFurniture *>   bscrc32.h:107
namespace f4m_1403178b0 {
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
}   // namespace f4m_1403178b0

// @f4 0x1403178c0
// BSCRC32::CRC<TESFurniture *>   bscrc32.h:96
namespace f4m_1403178d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1403178d0

// @f4 0x1403182a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_1403182b0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1403182b0

// @f4 0x140318350
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140318360 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140318360
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140318620
// BSScrapArray<char>::BSScrapArray<char>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140318630 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace f4m_140318630
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140318690
// BSScrapArray<BSFurnitureMarkerSaveStruct>::BSScrapArray<BSFurnitureMarkerSaveStruct>   bsscraparray.inl:48
namespace f4m_1403186a0 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403186a0

// @f4 0x1403186d0
// BSTArray<char,BSScrapArrayAllocator>::BSTArray<char,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1403186e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace f4m_1403186e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140318740
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140318750 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_140318750 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor_140318750 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_140318750* BSTArray_ctor(BSScrapArrayAllocator_140318750* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->size);
    Functor_140318750 functor;
    functor.vtable = &DAT_142c49db8;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace f4m_140318750

// @f4 0x140318860
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140318870 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140318870

// @f4 0x140318880
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140318890 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140318890

// @f4 0x140318a40
// ConcreteFormFactory<TESFurniture,42>::ConcreteFormFactory<TESFurniture,42>   tesform.h:206
namespace f4m_140318a50 {
class TESForm;
class TESFurniture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFurniture, 42>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(42, this);
}
}   // namespace f4m_140318a50

// @f4 0x140318c30
// BSTArray<char,BSScrapArrayAllocator>::~BSTArray<char,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140318c40 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140318c40

// @f4 0x140318c60
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::~BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140318c70 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140318c70

// @f4 0x140318cc0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::~BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140318cd0 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFurniture_EntryPointDataArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140318cd0

// @f4 0x140318da0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_140318db0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140318db0

// @f4 0x140318ed0
// ConcreteFormFactory<TESFurniture,42>::~ConcreteFormFactory<TESFurniture,42>   tesform.h:207
namespace f4m_140318ee0 {
class TESForm;
class TESFurniture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(42);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140318ee0

// @f4 0x1403191e0
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403191f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403191f0

// @f4 0x1403192a0
// ConcreteFormFactory<TESFurniture,42>::`scalar deleting destructor'
namespace f4m_1403192b0 {
struct FurnitureFormFactory
{
    const void* const* vtable;
};

struct FormMemoryManager;
extern const void* const DAT_142c77008[];
extern FormMemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(FurnitureFormFactory* factory);
extern void MemoryManager_UpdateInitState(FormMemoryManager* manager, unsigned int* state);
extern void MemoryManager_Deallocate(FormMemoryManager* manager, void* object, bool aligned);

FurnitureFormFactory* ConcreteFormFactory_scalar_deleting_destructor(FurnitureFormFactory* factory, unsigned int flags)
{
    factory->vtable = DAT_142c77008;
    IFormFactory_UnregisterFormFactory(42);
    IFormFactory_dtor(factory);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1403192b0

// @f4 0x140319310
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140319320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFurniture;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESFurniture, 42>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140319480
// BSTArray<char,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140319490 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(char&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CharArrayScrap::Add(char&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    new (&static_cast<char*>(data)[index]) char(static_cast<char&&>(item));
    return index;
}
}   // namespace f4m_140319490

// @f4 0x1403194e0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403194f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1403194f0

// @f4 0x140319540
// BSTArray<char,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140319550 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace f4m_140319550

// @f4 0x140319580
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140319590 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFurniture_EntryPointDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_140319590

// @f4 0x1403195c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403195d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture*, TESContainer*>>
struct TESFurnitureTESContainerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFurnitureTESContainerEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFurnitureTESContainerEntry), 0, false);
}
}   // namespace f4m_1403195d0

// @f4 0x1403197b0
// BSTArray<char,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403197c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197c0

// @f4 0x1403197e0
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403197f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197f0

// @f4 0x140319840
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140319850 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFurniture_EntryPointDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140319850

// @f4 0x140319920
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_140319930 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140319930

// @f4 0x140319940
// ConcreteFormFactory<TESFurniture,42>::Create   tesform.h:210
namespace f4m_140319950 {
class MemoryManager;
class TESFurniture;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFurniture* TESFurniture_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFurniture* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFurniture* ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESFurniture_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140319950

// @f4 0x140319990
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403199a0 {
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
}   // namespace f4m_1403199a0

// @f4 0x140319a70
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_140319a80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140319a80

// @f4 0x140319ad0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140319ae0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140319ae0

// @f4 0x140319b70
// ConcreteFormFactory<TESFurniture,42>::GetFormID   tesform.h:219
namespace f4m_140319b80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFurnitureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2a);
}
}   // namespace f4m_140319b80

// @f4 0x140319b80
// ConcreteFormFactory<TESFurniture,42>::GetFormName   tesform.h:215
namespace f4m_140319b90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319b90

// @f4 0x140319b90
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_140319ba0 {
// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableKernel for keys TESFurniture* and values TESContainer*: the counts of a hash table.
struct TESFurnitureTESContainerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableKernel_GetNewEntry(TESFurnitureTESContainerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntryKernel::BSTScatterTableKernel_GetNewEntry(TESFurnitureTESContainerEntry* entries)
{
    TESFurnitureTESContainerEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140319ba0

// @f4 0x140319bf0
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectCategory   tesform.h:235
namespace f4m_140319c00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFurnitureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140319c00

// @f4 0x140319c00
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectName   tesform.h:233
namespace f4m_140319c10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319c10

// @f4 0x140319c10
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectType   tesform.h:234
namespace f4m_140319c20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESFurnitureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x16);
}
}   // namespace f4m_140319c20

// @f4 0x140319de0
// BSTScatterTableDefaultHashPolicy<TESFurniture *>::Hash   bstscattertable.h:1634
namespace f4m_140319df0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140319df0

// @f4 0x140319e50
// BSTArray<char,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140319e60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 1);
}
}   // namespace f4m_140319e60

// @f4 0x140319e90
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140319ea0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140319ea0

// @f4 0x140319f10
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140319f20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base140319f20 {
    uint32_t size;          // +0x00
};

class Cls140319f20 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base140319f20 f18;      // +0x18

    void BSTArray_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF_140319f20 {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base140319f20*, FunctorF_140319f20*, uint32_t, uint32_t);

void Cls140319f20::BSTArray_InitialSetup(uint32_t a2, uint32_t a3)
{
    FunctorF_140319f20 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_140319f20

// @f4 0x140319ff0
// BSTArray<char,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_14031a000 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* items;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

class ByteArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(ByteArray* array, uint32_t position, const uint8_t* value)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, 1);
    if (inserted)
    {
        uint8_t* slot = static_cast<uint8_t*>(array->items) + position;
        if (slot)
            *slot = *value;
    }
    return inserted;
}
}   // namespace f4m_14031a000

// @f4 0x14031a060
// BSTArray<char,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14031a070 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 1);
    return callResult1;
}
}   // namespace f4m_14031a070

// @f4 0x14031a0a0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14031a0b0 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFurniture_EntryPointDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_14031a0b0

// @f4 0x14031a0d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_14031a0e0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14031a0e0

// @f4 0x14031a0f0
// TESFurniture::QAttachParents   tesfurniture.h:128
namespace f4m_14031a100 {
void* TESFurniture_QAttachParents(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace f4m_14031a100

// @f4 0x14031a150
// TESFurniture::QDropStaticAvoidNode   tesfurniture.h:123
namespace f4m_14031a160 {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned TESFurniture_QDropStaticAvoidNode(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace f4m_14031a160

// @f4 0x14031a180
// BSTScatterTableDefaultKVStorage<TESFurniture *,TESContainer *>::QKey   bstscattertable.h:1615
namespace f4m_14031a190 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_14031a190

// @f4 0x14031a190
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14031a1a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14031a1a0

// @f4 0x14031a1d0
// BGSMod::Attachment::Mod::QTarget   bgsmod_object.h:270
namespace f4m_14031a1e0 {
// movzx eax, byte ptr [rcx + 0xc2]. // src: reasoned name

unsigned char Attachment_Mod_QTarget(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc2);
}
}   // namespace f4m_14031a1e0

// @f4 0x14031a1e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:163
namespace f4m_14031a1f0 {
// src: reasoned name

extern unsigned char DAT_1436e3418[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e3418;
}
}   // namespace f4m_14031a1f0

// @f4 0x14031a1f0
// BSTScatterTableDefaultKVStorage<TESFurniture *,TESContainer *>::QValue   bstscattertable.h:1616
namespace f4m_14031a200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a200

// @f4 0x14031a200
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14031a210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a210

// @f4 0x14031a210
// TESFurniture::QWorkbenchType   tesfurniture.h:126
namespace f4m_14031a220 {
int32_t TESFurniture_QWorkbenchType(const void* self)
{
    return *reinterpret_cast<const int8_t*>(static_cast<const unsigned char*>(self) + 0x178);
}
}   // namespace f4m_14031a220

// @f4 0x14031a220
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14031a230 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14031a230
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031a330
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14031a340 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14031a340

// @f4 0x14031a480
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_14031a490 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14031a490

// @f4 0x14031a5d0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14031a5e0 {
struct HashMap_14031a5e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14031a5e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14031a5e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14031a5e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14031a5e0
