#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1402a7cf0
// BSCRC32::CRC<BGSCharacterTint::Entry *>   bscrc32.h:107
namespace f4m_1402a7d00 {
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
}   // namespace f4m_1402a7d00

// @f4 0x1402a7d10
// BSCRC32::CRC<BGSCharacterTint::Entry *>   bscrc32.h:96
namespace f4m_1402a7d20 {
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
}   // namespace f4m_1402a7d20

// @f4 0x1402a7d30
// ClearArray<BGSCharacterTint::Entry,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1402a7d40 {
struct OwnedEntry;

struct OwnedEntryDispatch
{
    void (*destroy)(OwnedEntry*, uint32_t flags);
};

struct OwnedEntry
{
    OwnedEntryDispatch* dispatch;
};

struct OwnedEntryArray
{
    OwnedEntry** entries;
    size_t capacity;
    uint32_t count;

    OwnedEntry** Begin()
    {
        return count == 0 ? 0 : entries;
    }

    OwnedEntry** End()
    {
        return count == 0 ? 0 : entries + count;
    }
};

void BSTArrayHeapAllocator_Deallocate(OwnedEntryArray* array);

void ClearArray_f(OwnedEntryArray* array, bool freeStorage)
{
    OwnedEntry** first = array->Begin();
    OwnedEntry** last = array->End();
    for (; first != last; ++first)
    {
        OwnedEntry* entry = *first;
        if (entry)
            entry->dispatch->destroy(entry, 1);
    }

    if (array->entries)
    {
        if (freeStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1402a7d40

// @f4 0x1402a7dc0
// ClearArray<BGSCharacterTint::Template::Group,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1402a7dd0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_4(RecordArray* array, DestroyFunctor* functor);

void ClearArray_2(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_4(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1402a7dd0

// @f4 0x1402a8560
// Find<BGSCharacterTint::Entry *,ArrayEqualFunctor<BGSCharacterTint::Entry *,BGSCharacterTint::Entry *>,BSTArrayHeapAllocator,BGSCharacterTint::Entry *>   bstarrayalg.h:197
namespace f4m_1402a8570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a8570

// @f4 0x1402a85b0
// Find<BGSCharacterTint::Entry *,BSTArrayHeapAllocator,BGSCharacterTint::Entry *>   bstarrayalg.h:220
namespace f4m_1402a85c0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BGSCharacterTint_EntryPtrArray& array, BGSCharacterTint_Entry*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSCharacterTint_Entry**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a85c0

// @f4 0x1402a8600
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry> >   bstarray.h:676
namespace f4m_1402a8610 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_6();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_6()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402a8610

// @f4 0x1402a8660
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group> >   bstarray.h:676
namespace f4m_1402a8670 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Base_FUN_141b427e0
{
public:
    ~Base_FUN_141b427e0() throw();
    char pad[0x10];
};

class RawArray_1402a8670 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~RawArray_1402a8670() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Entry_1402a8670 : public Base_FUN_141b427e0
{
public:
    ~Entry_1402a8670() throw() {}

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }

    RawArray_1402a8670 items;   // 0x10
};

class EntryArray_1402a8670 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Entry_1402a8670** begin() { return size == 0 ? 0 : (Entry_1402a8670**)data; }
    Entry_1402a8670** end() { return size == 0 ? 0 : (Entry_1402a8670**)data + size; }

    int BSTArray_ForEach_4();
};

int EntryArray_1402a8670::BSTArray_ForEach_4()
{
    Entry_1402a8670** it = begin();
    Entry_1402a8670** last = end();
    for (; it != last; ++it)
    {
        Entry_1402a8670* entry = *it;
        if (entry)
            delete entry;
    }
    return 1;
}
}   // namespace f4m_1402a8670

// @f4 0x1402a9040
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:342
namespace f4m_1402a9050 {
struct Node
{
    void* key;
    uint32_t value;
    uint8_t unknown00c[4];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* sentinel;
};

bool BSTScatterTableKernel_GetAt(BucketTable* table, Node* buckets, uint32_t mask, void** key, uint32_t* result)
{
    Node* found = NULL;
    if (buckets != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & mask;
        Node* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            void* searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->sentinel);
        }
    }
    bool foundAny = (found != NULL);
    if (foundAny)
        *result = found->value;
    return foundAny;
}
}   // namespace f4m_1402a9050

// @f4 0x1402a90b0
// TESFile::GetChunkDataStructArrayStream<BGSCharacterTint::Template::Palette::ColorValue>   tesfile.h:665
namespace f4m_1402a90c0 {
// addr: 0x1402a90c0
// src: reasoned

struct ScrapStreamer_1402a90c0
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;
};

struct FormHeader_1402a90c0
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

struct ColorValue_1402a90c0
{
    void*    color;
    float    value;
    int32_t  blendOp;
    uint16_t swatchID;

    void Palette_ColorValue_LoadFrom(const ScrapStreamer_1402a90c0& streamer);
};

struct FileStream_1402a90c0
{
    bool TESFile_GetChunkData(void* data, uint32_t size);

    char                 pad0[0x29C];
    FormHeader_1402a90c0 currentForm;
    int32_t              currentChunkID;
    uint32_t             actualChunkSize;
};

extern "C" void __fastcall BSStreamer_ScrapAllocator_Allocate(void* streamer);
extern "C" void __fastcall BSStreamer_ScrapAllocator_Free(void* streamer);

bool __fastcall TESFile_GetChunkDataStructArrayStream(FileStream_1402a90c0* file, ColorValue_1402a90c0* data, uint32_t count)
{
    ScrapStreamer_1402a90c0 streamer;
    streamer.size = file->actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&streamer);
    streamer.cursor = streamer.buffer;
    streamer.version = file->currentForm.formVersion;
    bool ok = file->TESFile_GetChunkData(streamer.buffer, file->actualChunkSize);
    if (ok && count != 0)
    {
        for (uint64_t i = count; i != 0; --i)
        {
            data->Palette_ColorValue_LoadFrom(streamer);
            ++data;
        }
    }
    BSStreamer_ScrapAllocator_Free(&streamer);
    return ok;
}
}   // namespace f4m_1402a90c0

// @f4 0x1402a91e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_1402a91f0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1402a91f0

// @f4 0x1402a9530
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402a9540 {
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
}   // namespace f4m_1402a9540

// @f4 0x1402a9550
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402a9560 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402a9560

// @f4 0x1402a9630
// BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int>::BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int>   bstscraphashmap.h:61
namespace f4m_1402a9640 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9640

// @f4 0x1402a9690
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *,unsigned int,BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry    bsthashmap.h:151
namespace f4m_1402a96a0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a96a0

// @f4 0x1402a96f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1004
namespace f4m_1402a9700 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9700

// @f4 0x1402a97b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry   bstscraphashmap.h:32
namespace f4m_1402a97c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1402a97c0

// @f4 0x1402a97f0
// BSTScrapHashMap<BGSCharacterTint::Entry *,unsigned int>::BSTScrapHashMap<BGSCharacterTint::Entry *,unsigned int>   bstscraphashmap.h:81
namespace f4m_1402a9800 {
// The two handles the object takes from the database.
struct DatabaseHandles_1402a9800
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1402a9800
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1402a9800 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1402a9800* BSTScrapHashMap_ctor(InitObject_1402a9800* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1402a9800 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a9800

// @f4 0x1402a9b10
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9b20 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9b20

// @f4 0x1402a9b50
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9b60 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9b60

// @f4 0x1402a9b90
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9ba0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9ba0

// @f4 0x1402a9c70
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_1402a9c80 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1402a9c80

// @f4 0x1402aa0d0
// BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry>::operator()   bstarrayalg.h:114
namespace f4m_1402aa0e0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402aa0e0

// @f4 0x1402aa1d0
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402aa1e0 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402aa1e0

// @f4 0x1402aa2e0
// BGSCharacterTint::Template::Group::`scalar deleting destructor'
namespace f4m_1402aa2f0 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402aa2f0 {
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator allocator;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" Cls_1402aa2f0* Template_Group_scalar_deleting_destructor(Cls_1402aa2f0* self, uint32_t flags)
{
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
    BSTArrayHeapAllocator_dtor(&self->allocator);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa2f0

// @f4 0x1402aa5d0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1402aa5e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402aa5e0

// @f4 0x1402aa630
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa640 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BGSCharacterTint_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_EntryPtrArray::BSTArray_Add_2(BGSCharacterTint_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Entry**>(data)[index]) BGSCharacterTint_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa640

// @f4 0x1402aa690
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa6a0 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BGSCharacterTint_Template_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_EntryPtrArray::BSTArray_Add_3(BGSCharacterTint_Template_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Entry**>(data)[index]) BGSCharacterTint_Template_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa6a0

// @f4 0x1402aa6f0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa700 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BGSCharacterTint_Template_Group* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_GroupPtrArray::BSTArray_Add_4(BGSCharacterTint_Template_Group* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Group*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Group**>(data)[index]) BGSCharacterTint_Template_Group*(item);
    }
    return index;
}
}   // namespace f4m_1402aa700

// @f4 0x1402aa750
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa760 {
// BGSCharacterTint::Template::Palette::ColorValue
struct BGSCharacterTint_Template_Palette_ColorValue {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::Add(const BGSCharacterTint_Template_Palette_ColorValue& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Palette_ColorValue));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Palette_ColorValue*>(data)[index]) BGSCharacterTint_Template_Palette_ColorValue(item);
    }
    return index;
}
}   // namespace f4m_1402aa760

// @f4 0x1402aa7d0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa7e0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aa7e0

// @f4 0x1402aa810
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa820 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_1402aa820

// @f4 0x1402aa850
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa860 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_1402aa860

// @f4 0x1402aa890
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa8a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aa8a0

// @f4 0x1402aa8f0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa900 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa900

// @f4 0x1402aa920
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa930 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa930

// @f4 0x1402aa950
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa960 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_GroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa960

// @f4 0x1402aa980
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa990 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_Palette_ColorValueArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa990

// @f4 0x1402aaa70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_1402aaa80 {
struct S { void* f0; uint32_t f8; char pc[4]; void* f10; };
void BSTScatterTableKernel_ConstructEntry(S* self, void* b, void* c, uint32_t* d)
{
    if (!self) return;
    self->f0 = *(void**)c;
    self->f8 = *d;
    self->f10 = b;
}
}   // namespace f4m_1402aaa80

// @f4 0x1402aaa90
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_1402aaaa0 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_1402aaaa0

// @f4 0x1402aaaa0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:211
namespace f4m_1402aaab0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1402aaab0

// @f4 0x1402aaab0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaac0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1402aaac0

// @f4 0x1402aaac0
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaad0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1402aaad0

// @f4 0x1402aaad0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaae0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1402aaae0

// @f4 0x1402aaae0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaaf0 {
// Empty function: no references from any vtable, purpose unknown.
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1402aaaf0

// @f4 0x1402aaaf0
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *,unsigned int,BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_1402aab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1402aab00

// @f4 0x1402aab00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:301
namespace f4m_1402aab10 {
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
}   // namespace f4m_1402aab10

// @f4 0x1402aab60
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_1402aab70 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    void* key;
    uint32_t value;   // 0x08
    uint32_t pad0c;
    MapEntry* next;   // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

// Hash map keyed by pointer with 32-bit values.
struct PointerMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad08[8];
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    // Walks the chain for hash looking for key; returns the entry or null.
    MapEntry* FindEntry(uint32_t hash, void* const* key) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == *key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const;
};

// Looks key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    MapEntry* entry = FindEntry(hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_1402aab70

// @f4 0x1402aac40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_1402aac50 {
// BSTScatterTableEntry<BGSCharacterTint::Entry*, uint>: one slot of the hash table.
struct BGSCharacterTint_EntryUintEntry {
    void* key;
    uint32_t value;
    BGSCharacterTint_EntryUintEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterTint::Entry* and values uint: the counts of a hash table.
struct BGSCharacterTint_EntryUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterTint_EntryUintEntry* BSTScatterTableKernel_GetNewEntry(BGSCharacterTint_EntryUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterTint_EntryUintEntry* BGSCharacterTint_EntryUintEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSCharacterTint_EntryUintEntry* entries)
{
    BGSCharacterTint_EntryUintEntry* entry = nullptr;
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
}   // namespace f4m_1402aac50

// @f4 0x1402aacf0
// BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>::Hash   bstscattertable.h:1634
namespace f4m_1402aad00 {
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
}   // namespace f4m_1402aad00

// @f4 0x1402aad80
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1402aad90 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1402aad90

// @f4 0x1402aadf0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1402aae00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1402aae00

// @f4 0x1402aae30
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402aae40 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_EntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aae40

// @f4 0x1402aae60
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402aae70 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_Template_Palette_ColorValueArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aae70

// @f4 0x1402aae90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_1402aaea0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402aaea0

// @f4 0x1402aaea0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1402aaeb0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaeb0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_1402aaeb0* p) { return p->value; }
}   // namespace f4m_1402aaeb0

// @f4 0x1402aaeb0
// BGSCharacterTint::Template::Entry::QChargenConditions   bgscharactertint.h:253
namespace f4m_1402aaec0 {
struct ObjectWithField10 {
  void *unk00;
  void *unk08;
  void *field10;
};

void *Template_Entry_QChargenConditions(ObjectWithField10 *object) { return &object->field10; }
}   // namespace f4m_1402aaec0

// @f4 0x1402aaef0
// BGSCharacterTint::Template::Group::QEntriesA   bgscharactertint.h:445
namespace f4m_1402aaf00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Template_Group_QEntriesA(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1402aaf00

// @f4 0x1402aaf00
// BGSCharacterTint::Template::Entry::QID   bgscharactertint.h:238
namespace f4m_1402aaf10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
};

unsigned int Template_Entry_QID(UnkObject* self) {
    return self->unk1C;
}
}   // namespace f4m_1402aaf10

// @f4 0x1402aaf10
// BGSCharacterTint::Entry::QIDLink   bgscharactertint.h:108
namespace f4m_1402aaf20 {
struct Object_1402aaf20
{
    uint8_t unk00[0x10];
    uint16_t value; // 0x10
};

// Returns the 16-bit field at offset 0x10.
uint32_t BGSCharacterTint_Entry_QIDLink(const Object_1402aaf20* object)
{
    return object->value;
}
}   // namespace f4m_1402aaf20

// @f4 0x1402aaf20
// BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_1402aaf30 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1402aaf30

// @f4 0x1402aaf30
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402aaf40 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1402aaf40

// @f4 0x1402aaf40
// BGSCharacterTint::Template::Entry::QOnOffOnly   bgscharactertint.h:244
namespace f4m_1402aaf50 {
struct Record_1402aaf50
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned int unk18;
    unsigned short unk1c;
    unsigned char flags;
};

bool Template_Entry_QOnOffOnly(const Record_1402aaf50* record)
{
    return (record->flags & 1u) > 0u;
}
}   // namespace f4m_1402aaf50

// @f4 0x1402aaf60
// BGSCharacterTint::Template::Entry::QSlot   bgscharactertint.h:241
namespace f4m_1402aaf70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf70 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int Template_Entry_QSlot(Owner_1402aaf70* p) { return p->value; }
}   // namespace f4m_1402aaf70

// @f4 0x1402aaf70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:163
namespace f4m_1402aaf80 {
// src: reasoned name

extern unsigned char DAT_1436dfe24[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436dfe24;
}
}   // namespace f4m_1402aaf80

// @f4 0x1402aaf80
// BGSCharacterTint::PaletteEntry::QTintingColor   bgscharactertint.h:159
namespace f4m_1402aaf90 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf90 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BGSCharacterTint_PaletteEntry_QTintingColor(Owner_1402aaf90* p) { return p->value; }
}   // namespace f4m_1402aaf90

// @f4 0x1402aaf90
// BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_1402aafa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafa0

// @f4 0x1402aafa0
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402aafb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafb0

// @f4 0x1402aafb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_1402aafc0 {
// Element of the hashed array (0x18 bytes).
struct Node1402aafc0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402aafc0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1402aafc0* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls1402aafc0*, Node1402aafc0*, int, Node1402aafc0*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls1402aafc0::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node1402aafc0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1402aafc0* data = (Node1402aafc0*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node1402aafc0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1402aafc0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1402aafc0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_1402aafc0

// @f4 0x1402ab080
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402ab090 {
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
}   // namespace f4m_1402ab090

// @f4 0x1402ab0e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402ab0f0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402ab0f0

// @f4 0x1402ab140
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402ab150 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402ab150

// @f4 0x1402ab1e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402ab1f0 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt_2(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt_2(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_1402ab1f0

// @f4 0x1402ab2f0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1402ab300 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402ab300

// @f4 0x1402ab380
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1402ab390 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_EntryPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSCharacterTint_Entry*));
    size -= count;
}
}   // namespace f4m_1402ab390

// @f4 0x1402ab3e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1402ab3f0 {
struct Item_1402ab3f0 {
    uint8_t unk00[0x18];
};

struct Arr_1402ab3f0 {
    Item_1402ab3f0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_1402ab3f0** BSTArray_RemoveFast_3(Arr_1402ab3f0* arr, Item_1402ab3f0** out, Item_1402ab3f0** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_1402ab3f0));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_1402ab3f0

// @f4 0x1402ab490
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1402ab4a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_4(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_RemoveFast_4(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
    size -= count;
}
}   // namespace f4m_1402ab4a0

// @f4 0x1402ab4f0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1402ab500 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1402ab500

// @f4 0x1402ab540
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_1402ab550 {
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
}   // namespace f4m_1402ab550

// @f4 0x1402ab690
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1077
namespace f4m_1402ab6a0 {
struct HashMap_1402ab6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402ab6a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402ab6a0* map);

void BSTScatterTableBase_SetAtImpl(HashMap_1402ab6a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402ab6a0

// @f4 0x1402ab740
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402ab750 {
extern "C" bool BSTArrayHeapAllocator_Allocate(void *self, unsigned int count, unsigned int elementSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void *self, unsigned int count, unsigned int old, unsigned int a4,
                              unsigned int a5, unsigned int elementSize);
extern "C" void BSTArray_ConstructDefaultItems(void *self, unsigned int old, unsigned int added);

struct VectorStub
{
    void *data;
    unsigned int capacity;
    unsigned int unk0c;
    unsigned int count;

    bool BSTArray_SetSize(unsigned int wanted);
};

bool VectorStub::BSTArray_SetSize(unsigned int wanted)
{
    bool ok = true;

    if (!wanted) {
        if (this->data)
            this->count = 0;
    } else if (wanted == this->count) {
        ok = true;
    } else {
        unsigned count = this->count;

        if (wanted > this->capacity) {
            ok = this->capacity == 0 ? BSTArrayHeapAllocator_Allocate(this, wanted, 24) : BSTArrayHeapAllocator_Reallocate(this, wanted, count, 0, 0, 24);

            if (!ok)
                goto ret;

            count = this->count;
            BSTArray_ConstructDefaultItems(this, count, wanted - count);
        } else if (wanted >= count) {
            BSTArray_ConstructDefaultItems(this, count, wanted - count);
        }
    }

    this->count = wanted;
ret:
    return ok;
}
}   // namespace f4m_1402ab750
