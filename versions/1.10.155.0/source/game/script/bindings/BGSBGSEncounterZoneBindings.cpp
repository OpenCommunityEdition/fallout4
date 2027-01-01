#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413a6580
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413a6590 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413a6590

// @f4 0x1413a65a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413a65b0 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413a65b0

// @f4 0x1413a65e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1413a65f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413a65f0

// @f4 0x1413a65f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a6600 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6600

// @f4 0x1413a6640
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a6650 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413a6650 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413a6650 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413a6650* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1413a6650* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1413a6650** item)
{
    EntryManager1413a6650* manager = DAT_1458cd0a0;
    Entry1413a6650* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413a6650

// @f4 0x1413a6690
// GameScript::`anonymous namespace'::mem_EncounterZone_Reset   bgsbgsencounterzonebindings.cpp:29
namespace f4m_1413a66a0 {
void BGSEncounterZone_SetDetachTime(void*, uint32_t);
void BGSEncounterZone_SetZoneLevel(void*, int);

void GameScript_mem_EncounterZone_Reset(void*, uint32_t value2, void* object)
{
    BGSEncounterZone_SetDetachTime(object, value2 | 0xffffffff);
    BGSEncounterZone_SetZoneLevel(object, 0);
}
}   // namespace f4m_1413a66a0

// @f4 0x1413a6870
// <lambda_ae89de014c9ac0de9be5861038cc5a8c>::operator()   bgsbgsencounterzonebindings.cpp:83
namespace f4m_1413a6880 {
// The block of a BSTArray on the scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapPointerCollector {
    uint32_t lambda_ae89de01_op_call(void* item);

    ScrapPointerArray* array;
};

// Appends item to the collected array; always continues.
uint32_t ScrapPointerCollector::lambda_ae89de01_op_call(void* item) {
    ScrapPointerArray* items = array;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items->allocator);
    uint32_t index = items->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}
}   // namespace f4m_1413a6880

// @f4 0x1413a68f0
// GameScript::`anonymous namespace'::mem_EncounterZone_CountActors   bgsbgsencounterzonebindings.cpp:101
namespace f4m_1413a6900 {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class BGSEncounterZone;
class Actor;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { if (size == 0) return 0; return static_cast<T*>(data); }
    BSTArrayIterator<T> end() { if (size == 0) return 0; return static_cast<T*>(data) + size; }
};
template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess
};
class PositionPlayerEvent;
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
};

extern ProcessLists* DAT_1458cee98;  // pinstanceS

namespace BSContainer {
    enum ForEachResult { STOP, CONTINUE };
}

// Counting visitor the lambda captures by reference (adds one per matching actor). Name is a guess.
struct CountActor {
    int& count;
};

struct lambda_8a7466084a65bc66e5a651a5a7392753 {
    BGSEncounterZone* apSelf;
    BGSKeyword*& required;
    BGSKeyword*& excluded;
    CountActor& visitor;
};

extern BSContainer::ForEachResult lambda_8a746608_op_call(
    const lambda_8a7466084a65bc66e5a651a5a7392753*, ActorHandle);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413a6900
int mem_EncounterZone_CountActors(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    BGSEncounterZone* apSelf, BGSKeyword* arg1, BGSKeyword* arg2)
{
    int count = 0;
    CountActor visitor = { count };
    BGSKeyword* required = arg1;
    BGSKeyword* excluded = arg2;
    lambda_8a7466084a65bc66e5a651a5a7392753 visit = { apSelf, required, excluded, visitor };
    ProcessLists* lists = DAT_1458cee98;
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    for (unsigned int level = 0; level < 4 && result == BSContainer::CONTINUE; ++level) {
        BSTArray<ActorHandle>* actors = lists->AllProcessArrays[level];
        for (ActorHandle handle : *actors) {
            result = lambda_8a746608_op_call(&visit, handle);
            if (result != BSContainer::CONTINUE)
                break;
        }
    }
    return count;
}
}
}
}   // namespace f4m_1413a6900

// @f4 0x1413a6a00
// GameScript::BindBGSEncounterZoneTypeToScript   bgsbgsencounterzonebindings.cpp:121
namespace f4m_1413a6a10 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 106 as "EncounterZone".  src: STRING "EncounterZone"
void GameScript_BindBGSEncounterZoneTypeToScript(Holder* holder)
{
    holder->sink->Report(106, "EncounterZone");
}
}   // namespace f4m_1413a6a10

// @f4 0x1413a6c10
// <lambda_2a34ea8cb78b55baa008ff9f3e0d66e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a6c20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2a34ea8c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6c20

// @f4 0x1413a6c90
// <lambda_5aef0fbe52b0fd9b65d7306b73dc0720>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a6ca0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5aef0fbe_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a6ca0

// @f4 0x1413a6d20
// <lambda_3e4d24b256b8b92d59f9ad7b7987f29c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a6d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3e4d24b2_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413a6d30

// @f4 0x1413a6d70
// <lambda_3e4d24b256b8b92d59f9ad7b7987f29c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a6d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3e4d24b2(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413a6d80

// @f4 0x1413a6df0
// <lambda_896736dce2bb6cd9eadd090063b9f23b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a6e00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_896736dc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a6e00

// @f4 0x1413a6e10
// <lambda_896736dce2bb6cd9eadd090063b9f23b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a6e20 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_896736dc(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a6e20

// @f4 0x1413a72a0
// BSScript::Internal::BindCObject<Actor>   bsscripttypetraitsobject.inl:21
namespace f4m_1413a72b0 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1413a72b0

// @f4 0x1413a7370
// ProcessLists::ForAllActors<<lambda_8a7466084a65bc66e5a651a5a7392753> >   processlists.h:546
namespace f4m_1413a7380 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult lambda_8a746608_op_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = lambda_8a746608_op_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ProcessLists_ForAllActors(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7380 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ProcessLists_ForAllActors(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7380

// @f4 0x1413a7400
// ProcessLists::ForAllActors<<lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f> >   processlists.h:546
namespace f4m_1413a7410 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult lambda_ceb76a2c_op_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = lambda_ceb76a2c_op_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ProcessLists_ForAllActors_2(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7410 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ProcessLists_ForAllActors_2(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7410

// @f4 0x1413a7490
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_8a7466084a65bc66e5a651a5a7392753> >   bstarray.h:700
namespace f4m_1413a74a0 {
class Visitor
{
public:
    uint32_t lambda_8a746608_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_8a746608_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413a74a0

// @f4 0x1413a7510
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f> >   bstarray.h:700
namespace f4m_1413a7520 {
struct FormVisitor;
struct FormId
{
    uint32_t value;
};

uint32_t lambda_ceb76a2c_op_call(FormVisitor* visitor, const FormId& id);

struct FormIdArray
{
    FormId* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t count;

    FormId* GetIterator(uint32_t index)
    {
        FormId* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_ForEach_2(FormVisitor* visitor);
};

uint32_t FormIdArray::BSTArray_ForEach_2(FormVisitor* visitor)
{
    FormId* begin = GetIterator(0);
    FormId* end = GetIterator(count);
    uint32_t result = 1;
    while (begin != end)
    {
        FormId id = *begin;
        result = lambda_ceb76a2c_op_call(visitor, id);
        if (result != 1)
        {
            break;
        }
        ++begin;
    }
    return result;
}
}   // namespace f4m_1413a7520

// @f4 0x1413a7590
// GameScript::`anonymous namespace'::ForEachEncounterZoneActor<<lambda_7d356661ac978a88bed37038154ffeb8> >   bgsbgsencounterzonebindings.cpp:42
namespace f4m_1413a75a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_8a7466084a65bc66e5a651a5a7392753
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return lambda_8a746608_op_call(ahActor); }
            BSContainer::ForEachResult lambda_8a746608_op_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_8a74...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_7d356661ac978a88bed37038154ffeb8
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a75a0
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_8a7466084a65bc66e5a651a5a7392753<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_7d356661ac978a88bed37038154ffeb8>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_7d356661ac978a88bed37038154ffeb8& functor);
    }
}
}   // namespace f4m_1413a75a0

// @f4 0x1413a7640
// GameScript::`anonymous namespace'::ForEachEncounterZoneActor<<lambda_ae89de014c9ac0de9be5861038cc5a8c> >   bgsbgsencounterzonebindings.cpp:42
namespace f4m_1413a7650 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return lambda_ceb76a2c_op_call(ahActor); }
            BSContainer::ForEachResult lambda_ceb76a2c_op_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_ceb7...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_ae89de014c9ac0de9be5861038cc5a8c
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a7650
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_ae89de014c9ac0de9be5861038cc5a8c>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_ae89de014c9ac0de9be5861038cc5a8c& functor);
    }
}
}   // namespace f4m_1413a7650

// @f4 0x1413a76f0
// BSScript::NativeFunction0<BGSEncounterZone,void>::NativeFunction0<BGSEncounterZone,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413a7700 {
struct EncounterZone;
typedef void (*EncounterZoneCallback)(EncounterZone* zone);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetNone()
    {
        rawType = 0;
    }
};

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    ScriptType resultType;
    uint8_t argumentMetadata[0x20];
    EncounterZoneCallback callback;
};

extern const void* DAT_142d98f88[];
extern __declspec(thread) int32_t etMemContextS;

void NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* className, bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = etMemContextS;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* function, const char* name,
                            const char* className, EncounterZoneCallback callback)
{
    NF_util_NativeFunctionBase_ctor(function, name, className, false, 0);
    function->callback = callback;
    function->vtable = DAT_142d98f88;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetNone();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace f4m_1413a7700

// @f4 0x1413a7ad0
// BSScript::NativeFunction0<BGSEncounterZone,void>::`scalar deleting destructor'
namespace f4m_1413a7ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413a7ae0

// @f4 0x1413a7b30
// BSScript::NativeFunction2<BGSEncounterZone,int,BGSKeyword *,BGSKeyword *>::`scalar deleting destructor'
namespace f4m_1413a7b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413a7b40

// @f4 0x1413a7b90
// BSScript::NativeFunction2<BGSEncounterZone,BSScript::ArrayWrapper<Actor *>,BGSKeyword *,BGSKeyword *>::`scalar deleting destructor'
namespace f4m_1413a7ba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413a7ba0

// @f4 0x1413a7dc0
// BSScript::NativeFunction0<BGSEncounterZone,void>::StubHandler<void,0,BSScript::NativeFunction0<BGSEncounterZone,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413a7dd0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413a7dd0)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413a7dd0(void* stack, NativeFunction1413a7dd0 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace f4m_1413a7dd0

// @f4 0x1413a7ea0
// BSScript::TypeTraits<BGSEncounterZone *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413a7eb0 {
struct ScriptObjectRef_1413a7eb0 {
    void* obj;
};

struct HandlePolicy_1413a7eb0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413a7eb0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413a7eb0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413a7eb0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6a)
void* UnpackScriptForm_1413a7eb0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a7eb0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6au, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6au, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a7eb0

// @f4 0x1413a7f60
// BSScript::NativeFunction0<BGSEncounterZone,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a7f70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f70

// @f4 0x1413a7f70
// BSScript::NativeFunction2<BGSEncounterZone,int,BGSKeyword *,BGSKeyword *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a7f80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f80

// @f4 0x1413a7f80
// BSScript::NativeFunction2<BGSEncounterZone,BSScript::ArrayWrapper<Actor *>,BGSKeyword *,BGSKeyword *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a7f90 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a7f90

// @f4 0x1413a7f90
// BSScript::SelfTraits<BGSEncounterZone>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413a7fa0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413a7fa0

// @f4 0x1413a7fa0
// BSScript::NativeFunction0<BGSEncounterZone,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a7fb0 {
struct ScriptVM;
struct ScriptArguments;
struct ScriptOutput;
struct ScratchAllocator;
struct ScriptResult;
typedef void (*ScriptCallback)(ScriptVM*, uint32_t stackId, ScriptArguments*);

struct ScratchBlock
{
    ScratchAllocator* allocator;
};

uint32_t BSScript_Stack_GetPageForFrame(ScratchAllocator* allocator, const ScratchBlock* block);
bool NativeFunction0_StubHandler_CallStub(ScriptOutput* output, ScriptCallback callback, ScriptVM* vm, uint32_t stackId, ScriptResult* result);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    ScriptCallback callback;
};

bool BSScript_NativeFunction0_MarshallAndDispatch(NativeScriptCall* call, ScriptOutput* output, ScriptVM* vm,
                    uint32_t stackId, ScriptResult* result, const ScratchBlock* block)
{
    BSScript_Stack_GetPageForFrame(block->allocator, block);
    return NativeFunction0_StubHandler_CallStub(output, call->callback, vm, stackId, result);
}
}   // namespace f4m_1413a7fb0

// @f4 0x1413a8000
// BSScript::NativeFunction2<BGSEncounterZone,int,BGSKeyword *,BGSKeyword *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a8010 {
class BGSEncounterZone;
class BGSKeyword;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSKeyword* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a8010

// @f4 0x1413a80e0
// BSScript::NativeFunction2<BGSEncounterZone,BSScript::ArrayWrapper<Actor *>,BGSKeyword *,BGSKeyword *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a80f0 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub_2(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor*>, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSKeyword* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub_2(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a80f0

// @f4 0x1413a81c0
// BSScript::TypeTraits<BGSEncounterZone *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413a81d0 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413a81d0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a81d0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a81d0(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6a, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a81d0

// @f4 0x142ad67e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad67f0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad67f0

// @f4 0x142ad6800
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad6810 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad6810

// @f4 0x142ad6820
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad6830 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad6830

// @f4 0x142ad6830
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad6840 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad6840

// @f4 0x142ad6850
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad6860 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad6860

// @f4 0x142ad6870
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad6880 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad6880

// @f4 0x142ad6890
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad68a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad68a0

// @f4 0x142ad68b0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad68c0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad68c0

// @f4 0x142ad68e0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad68f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad68f0

// @f4 0x142ad6910
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad6920 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad6920

// @f4 0x142ad6940
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad6950 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad6950

// @f4 0x142ad6970
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad6980 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad6980

// @f4 0x142ad69a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad69b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade024;
extern float DAT_145ade028;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade024 = fBS2HkScaleSC_f;
	DAT_145ade028 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad69b0

// @f4 0x142ad69d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad69e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade014;
extern float DAT_145ade018;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade014 = fHk2BSScaleSC;
	DAT_145ade018 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad69e0

// @f4 0x142bf8790
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf87a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf87a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf87a0

// @f4 0x142bf8820
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8830

// @f4 0x142bf8830
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf8840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf8840

// @f4 0x142bf8840
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf8850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf8850

// @f4 0x142bf8850
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf8860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf8860

// @f4 0x142bf8860
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf8870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf8870
