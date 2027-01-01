#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <ctype.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include <windows.h>
#include <cstdlib>
#include <stddef.h>

// @f4 0x141379950
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add<BSScript::Object *>   bstobjectarena.h:195
namespace f4m_141379960 {
extern void** BSTObjectArena_Reserve(void* array);
extern void BSScript_Object_IncRef(void* object);
// src: reasoned name; appends and retains an object, returning its final index.
unsigned int AppendRetainedObject(void* array, void* object)
{
    void** slot = BSTObjectArena_Reserve(array);
    if (slot) {
        *slot = object;
        if (object)
            BSScript_Object_IncRef(object);
    }
    return *reinterpret_cast<unsigned int*>(static_cast<char*>(array) + 0x38) - 1;
}
}   // namespace f4m_141379960

// @f4 0x141379d90
// Find<BSTEventSink<GameScript::StatsEvent> *,ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *,BSTEventSink<GameScript::StatsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent>    bstarrayalg.h:197
namespace f4m_141379da0 {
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
}   // namespace f4m_141379da0

// @f4 0x141379de0
// Find<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent> *>   bstarrayalg.h:220
namespace f4m_141379df0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141379df0

// @f4 0x14137a560
// IsInArray<BSTEventSink<GameScript::StatsEvent> *,ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *,BSTEventSink<GameScript::StatsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEv   bstarrayalg.h:305
namespace f4m_14137a570 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent>*, BSTEventSink<GameScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkGameScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkGameScript_StatsEvent* a, const BSTEventSinkGameScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key, BSTEventSinkGameScript_StatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a570

// @f4 0x14137a5c0
// IsInArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator,BSTEventSink<GameScript::StatsEvent> *>   bstarrayalg.h:310
namespace f4m_14137a5d0 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGameScript_StatsEventPtrArray& array, BSTEventSinkGameScript_StatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGameScript_StatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14137a5d0

// @f4 0x14137c460
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c470 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_14137c470

// @f4 0x14137c480
// BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSFixedString,unsigned __int64>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c490 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c490

// @f4 0x14137c4a0
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::BSTArray<unsigned __int64,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14137c4b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c4b0

// @f4 0x14137c740
// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>   bstevent.h:126
namespace f4m_14137c750 {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct StatsSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct StatsEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    StatsSinkArray pSinksA;                  // 0x08
    StatsSinkArray pPendingRegistersA;       // 0x20
    StatsSinkArray pPendingUnregistersA;     // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>.  src: PDB 1.10.155
StatsEventSource* BSTEventSource_ctor(StatsEventSource* self)
{
    StatsSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    BSTArrayHeapAllocator_ctor(&pSinks->allocator);
    BSTArrayBase_ctor(&pSinks->base);
    BSTArrayHeapAllocator_ctor(&self->pPendingRegistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingRegistersA.base);
    BSTArrayHeapAllocator_ctor(&self->pPendingUnregistersA.allocator);
    BSTArrayBase_ctor(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace f4m_14137c750

// @f4 0x14137cb30
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObj   bstobjectarena.h:145
namespace f4m_14137cb40 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14137cb40

// @f4 0x14137da60
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_14137da70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14137da70

// @f4 0x14137da70
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_14137da80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_14137da80

// @f4 0x14137df40
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::~BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>
namespace f4m_14137df50 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Entry_14137df50
{
    uint64_t key;                           // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

// Allocator with its own header word; its destructor is BSScrapArrayAllocator_Deallocate.
class Allocator_14137df50
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();

    void* header;                           // 0x00
    Entry_14137df50* data;                  // 0x08
    uint32_t capacity;                      // 0x10
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class EntryArray_14137df50 : public Allocator_14137df50, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~EntryArray_14137df50() throw();
};

EntryArray_14137df50::~EntryArray_14137df50() throw()
{
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Entry_14137df50* p = data;
            for (uint64_t i = n; i != 0; --i)
            {
                p->name.~BSFixedString_FUN_141b41e60();
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14137df50

// @f4 0x14137dfa0
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14137dfb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14137dfb0

// @f4 0x14137dfe0
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::~BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14137dff0 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct _14137dff0_Elem {
    uint8_t pad0[0x8];
    void* name;
};

struct _14137dff0_Arr {
    uint64_t pad0;
    _14137dff0_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14137dff0_Arr::Clear() {
    _14137dff0_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_14137dff0

// @f4 0x14137e040
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::~BSTArray<unsigned __int64,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14137e050 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14137e050

// @f4 0x14137e590
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::~BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaSc   bstobjectarena.h:149
namespace f4m_14137e5a0 {
struct QueueItem
{
    char bytes[0x1010];
};

struct QueueBlock
{
    QueueItem   items[1];
    QueueBlock* next;
};

struct BlockQueue
{
    void*        unk00;
    QueueBlock*  head;      // 08
    QueueBlock** tailLink;  // 10
    QueueBlock*  tail;      // 18
    QueueBlock*  freeList;  // 20
    QueueItem*   writePos;  // 28
    QueueItem*   readPos;   // 30
    uint32_t     count;     // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

void BSTObjectArena_dtor_2(BlockQueue* queue)
{
    while (queue->count != 0)
    {
        QueueBlock* block = queue->head;
        queue->readPos++;
        if (queue->readPos >= &block->items[1])
        {
            QueueBlock* next = block->next;
            if (block == queue->tail)
            {
                queue->writePos = 0;
                queue->readPos = 0;
                queue->tailLink = &queue->head;
                queue->tail = 0;
            }
            else
            {
                queue->readPos = (QueueItem*)next;
            }
            BSTObjectArenaScrapAlloc_Deallocate(queue, block);
            queue->head = next;
        }
        queue->count--;
    }

    while (queue->head != 0)
    {
        QueueBlock* next = queue->head->next;
        if (queue->head == queue->tail)
        {
            queue->writePos = 0;
            queue->readPos = 0;
            queue->tailLink = &queue->head;
            queue->tail = 0;
        }
        else
        {
            queue->readPos = (QueueItem*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
        queue->head = next;
    }

    queue->tail = 0;
    queue->writePos = 0;
    queue->readPos = 0;
    queue->tailLink = &queue->head;

    while (queue->freeList != 0)
    {
        QueueBlock* next = queue->freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
        queue->freeList = next;
    }

    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_14137e5a0

// @f4 0x14137e870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_14137e880 {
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

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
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
}   // namespace f4m_14137e880

// @f4 0x14137ed10
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1398
namespace f4m_14137ed20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_14137ed20

// @f4 0x14137f1b0
// BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14137f1c0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14137f1c0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14137f1c0 {
    RefCounted14137f1c0* object;

    SmartPointer14137f1c0* BSTSmartPointer_op_assign(const SmartPointer14137f1c0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14137f1c0* SmartPointer14137f1c0::BSTSmartPointer_op_assign(const SmartPointer14137f1c0& other)
{
    RefCounted14137f1c0* newObject = other.object;
    RefCounted14137f1c0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14137f1c0

// @f4 0x14137f420
// std::_Func_class<void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_14137f430 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f430

// @f4 0x14137f440
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_14137f450 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f450

// @f4 0x14137f460
// std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> >::operator()   memory:1149
namespace f4m_14137f470 {
extern void BSFixedString_dtor(void* value);
extern void BSScrapArrayAllocator_Deallocate(void* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void ScrapHeap_Deallocate(void* allocator, void* allocation);
struct StringPairEntry { void* key; void* value; };
// src: reasoned name; destroys pair values and releases their owning allocation.
void DestroyAllocatedStringPairs(void* context, void* pairs)
{
    if (pairs) {
        char* state = static_cast<char*>(pairs);
        StringPairEntry* entry = *reinterpret_cast<StringPairEntry**>(state + 8);
        if (entry) {
            unsigned int count = *reinterpret_cast<unsigned int*>(state + 0x18);
            if (count) {
                unsigned __int64 remaining = count;
                do {
                    BSFixedString_dtor(&entry->value);
                    ++entry;
                } while (--remaining);
            }
            BSScrapArrayAllocator_Deallocate(pairs);
            *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(state + 0x18));
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(state - 8), state - 8);
    }
}
}   // namespace f4m_14137f470

// @f4 0x14137f4e0
// std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1> >::operator()   memory:1149
namespace f4m_14137f4f0 {
struct ObjectPool;

// Allocator instance used for the block and the lock word that guards it.
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTObjectArena_dtor_2(void* object);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call_2(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSTObjectArena_dtor_2(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);

    MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, object, false);
}
}   // namespace f4m_14137f4f0

// @f4 0x141380de0
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141380df0 {
struct ScriptValue;
struct ScriptValueArray;
extern const void* const DAT_142c4a948[];

struct ArrayAllocator
{
    const void* dispatch;
    ScriptValueArray* array;

    explicit ArrayAllocator(ScriptValueArray* owner) : dispatch(DAT_142c4a948), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

struct ScriptValueArray
{
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_Add(ScriptValue* const& value);
};

uint32_t ScriptValueArray::BSTArray_Add(ScriptValue* const& value)
{
    const uint32_t available = capacity;
    ArrayAllocator allocator(this);
    const uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, available, sizeof(*entries));
    if (index != UINT32_MAX)
        new (entries + index) ScriptValue*(value);
    return index;
}
}   // namespace f4m_141380df0

// @f4 0x141380e40
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141380e50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGameScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141380e50

// @f4 0x141380f10
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141380f20 {
struct PageOwner;

struct RecordPage
{
    unsigned char data[0x100];
    unsigned char* next;
};

struct RecordIterator
{
    unsigned char* position;
    PageOwner* owner;
};

struct RecordRange
{
    void* dispatch;
    PageOwner* owner;
    RecordPage* firstPage;
    RecordPage* currentPage;
    unsigned char* first;
    unsigned char* position;
    unsigned char* boundary;

    RecordIterator EndOfPage(unsigned char* position) const
    {
        if (currentPage && position >= reinterpret_cast<const unsigned char*>(&currentPage->next))
        {
            if (currentPage->next)
                position = currentPage->next;
        }
        RecordIterator result = {position, 0};
        return result;
    }

    RecordIterator CurrentEnd(unsigned char* boundary) const
    {
        PageOwner* pageOwner = owner;
        RecordIterator result = {pageOwner ? boundary : 0, pageOwner};
        return result;
    }

    RecordIterator BSTObjectArena_Begin() const;
};

RecordIterator RecordRange::BSTObjectArena_Begin() const
{
    unsigned char* end = boundary;
    unsigned char* current = position;
    return end == current ? EndOfPage(current) : CurrentEnd(end);
}
}   // namespace f4m_141380f20

// @f4 0x141381040
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141381050 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGameScript_StatsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141381050

// @f4 0x141381070
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141381080 {
struct BSFixedString
{
    uint64_t unknown000;
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_Clear(Object* object, bool flag)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (flag)
            BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
}
}   // namespace f4m_141381080

// @f4 0x141381280
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::Clear   bstobjectarena.h:367
namespace f4m_141381290 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[4112];
    };

    struct Page {
        Elem items[1];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void BSTObjectArena_Clear_2(bool freePages);
};

void BSTObjectArena::BSTObjectArena_Clear_2(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 1) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_141381290

// @f4 0x1413816a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage> >::Dea   bstscattertable.h:1666
namespace f4m_1413816b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413816b0

// @f4 0x141381850
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141381860 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Element_141381860
{
    void* first;                            // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

struct Container_141381860
{
    void* pad;                              // 0x00
    Element_141381860* elements;            // 0x08
    void BSTArray_DestructItems(uint32_t start, uint32_t count);
};

void Container_141381860::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Element_141381860* item = elements + start;
    for (uint32_t i = 0; i < count; ++i)
        item[i].~Element_141381860();
}
}   // namespace f4m_141381860

// @f4 0x141381ac0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_141381ad0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_141381ad0

// @f4 0x141381c70
// BSScript::SimpleAllocMemoryPagePolicy::GetCurrentMemorySize   bsscriptmemorypagepolicy.h:162
namespace f4m_141381c80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int BSScript_SimpleAllocMemoryPagePolicy_GetCurrentMemorySize(const UnknownRecord* record)
{
    return record->unk24;
}
}   // namespace f4m_141381c80

// @f4 0x141382310
// BSScript::SimpleAllocMemoryPagePolicy::IgnoreUpperMemoryLimit   bsscriptmemorypagepolicy.h:174
namespace f4m_141382320 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char unk18;
};
void BSScript_SimpleAllocMemoryPagePolicy_IgnoreUpperMemoryLimit(UnknownRecord* record, unsigned char value)
{
    record->unk18 = value;
}
}   // namespace f4m_141382320

// @f4 0x1413823e0
// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1413823f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_1459da220)
        DAT_1459da220 = GameScript_DistanceEventHandler_ctor(&DAT_145add500);
}
}   // namespace f4m_1413823f0

// @f4 0x141382410
// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141382420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_1459da228)
        DAT_1459da228 = GameScript_LOSEventHandler_ctor(&DAT_145add540);
}
}   // namespace f4m_141382420

// @f4 0x1413825c0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_1413825d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da220;
extern SingletonSource DAT_145add500;
Singleton* GameScript_DistanceEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_1459da220)
        DAT_1459da220 = GameScript_DistanceEventHandler_ctor(&DAT_145add500);
}
}   // namespace f4m_1413825d0

// @f4 0x1413825f0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_141382600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da228;
extern SingletonSource DAT_145add540;
Singleton* GameScript_LOSEventHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_1459da228)
        DAT_1459da228 = GameScript_LOSEventHandler_ctor(&DAT_145add540);
}
}   // namespace f4m_141382600

// @f4 0x141382760
// BSTSingletonSDM<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382770 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145add3b8;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145add3b8) {
        DAT_145add3b8->Destroy(false);
        DAT_145add3b8 = nullptr;
    }
}
}   // namespace f4m_141382770

// @f4 0x1413827f0
// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382800 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_DistanceEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDM::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382800

// @f4 0x141382820
// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382830 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_FragmentEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDM::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382830

// @f4 0x141382880
// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141382890 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>
struct GameScript_LOSEventHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDM::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382890

// @f4 0x1413829d0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_1413829e0 {
// GameScript::BasicEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_BasicEventHandler {
public:
    virtual ~GameScript_BasicEventHandler();
};

extern GameScript_BasicEventHandler* g_145add3b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>
struct GameScript_BasicEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_BasicEventHandlerSDMBase::KillSDM()
{
    if (g_145add3b8) {
        g_145add3b8->~GameScript_BasicEventHandler();
        g_145add3b8 = nullptr;
    }
}
}   // namespace f4m_1413829e0

// @f4 0x141382a60
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382a70 {
// GameScript::DistanceEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_DistanceEventHandler {
public:
    virtual ~GameScript_DistanceEventHandler();
};

extern GameScript_DistanceEventHandler* g_1459da220;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>
struct GameScript_DistanceEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_DistanceEventHandlerSDMBase::KillSDM()
{
    if (g_1459da220) {
        g_1459da220->~GameScript_DistanceEventHandler();
        g_1459da220 = nullptr;
    }
}
}   // namespace f4m_141382a70

// @f4 0x141382a90
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382aa0 {
// GameScript::FragmentEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_FragmentEventHandler {
public:
    virtual ~GameScript_FragmentEventHandler();
};

extern GameScript_FragmentEventHandler* g_145adcc80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>
struct GameScript_FragmentEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_FragmentEventHandlerSDMBase::KillSDM()
{
    if (g_145adcc80) {
        g_145adcc80->~GameScript_FragmentEventHandler();
        g_145adcc80 = nullptr;
    }
}
}   // namespace f4m_141382aa0

// @f4 0x141382af0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_141382b00 {
// GameScript::LOSEventHandler: the singleton object (destroyed through its virtual destructor).
class GameScript_LOSEventHandler {
public:
    virtual ~GameScript_LOSEventHandler();
};

extern GameScript_LOSEventHandler* g_1459da228;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>
struct GameScript_LOSEventHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_LOSEventHandlerSDMBase::KillSDM()
{
    if (g_1459da228) {
        g_1459da228->~GameScript_LOSEventHandler();
        g_1459da228 = nullptr;
    }
}
}   // namespace f4m_141382b00

// @f4 0x141382c40
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141382c50 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGameScript_StatsEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkGameScript_StatsEvent*));
}
}   // namespace f4m_141382c50

// @f4 0x141382c70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:148
namespace f4m_141382c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_13()
{
}
}   // namespace f4m_141382c80

// @f4 0x141382cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:148
namespace f4m_141382d00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_19()
{
}
}   // namespace f4m_141382d00

// @f4 0x141383850
// BSTArray<BSTEventSink<GameScript::StatsEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141383860 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141383860

// @f4 0x1413838b0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1413838c0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1413838c0

// @f4 0x141383930
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141383940 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_141383940 {
    uint8_t items[0x1010];
    Page_141383940* next;
};

struct ChunkQueue_141383940 {
    uint64_t unk00;
    Page_141383940* head;
    Page_141383940** tailNext;
    Page_141383940* tail;
    Page_141383940* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141383940(ChunkQueue_141383940* queue, bool freePages) {
    Page_141383940* cur = queue->head;
    Page_141383940* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141383940

// @f4 0x141383a00
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141383a10 {
// A block of 32 eight-byte slots followed by the link to the next block.
struct SlotBlock
{
    uint64_t slots[32];
    SlotBlock* next;  // 0x100
};

// Grows in fixed blocks; freed blocks are kept on a list for reuse.
struct SlotAllocator
{
    uint8_t unk00[0x10];
    SlotBlock** tailLink;    // 0x10
    SlotBlock* current;      // 0x18
    SlotBlock* freeBlocks;   // 0x20
    uint64_t* cursor;        // 0x28
    SlotBlock* firstBlock;   // 0x30
    uint32_t count;          // 0x38

    uint64_t* BSTObjectArena_Reserve();
};

SlotBlock* BSTObjectArenaScrapAlloc_Allocate(SlotAllocator* allocator, size_t size);

// Hands out the next slot, starting a new (reused or freshly allocated) block when the current one is full.
uint64_t* SlotAllocator::BSTObjectArena_Reserve()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!firstBlock)
            firstBlock = block;
    }
    uint64_t* slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141383a10

// @f4 0x1413840d0
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1442
namespace f4m_1413840e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_Delete(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1413840e0

// @f4 0x1413844a0
// BSTObjectArena<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1413844b0 {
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
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413844b0
