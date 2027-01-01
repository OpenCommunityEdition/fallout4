#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5d940
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5d950 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d950

// @f4 0x140c5d990
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5d9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5d9a0

// @f4 0x140c5d9e0
// <lambda_3b7089d2dead3025fe4df3786a1b728a>::operator()   bgsbasealias.h:166
namespace f4m_140c5d9f0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_3b7089d2_op_call: notify the optional object, then report success.
int lambda_3b7089d2_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c5d9f0

// @f4 0x140c5da10
// <lambda_3b7089d2dead3025fe4df3786a1b728a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140c5da20 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_3b7089d2(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c5da20

// @f4 0x140c5dc40
// <lambda_73202aea41f8ec84576325751a21d005>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5dc50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_73202aea_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dc50

// @f4 0x140c5dcc0
// <lambda_a96e544efa26b4f07b48b052f36393f6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5dcd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a96e544e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dcd0

// @f4 0x140c5dd40
// <lambda_582031e8eab81e7f075791a941abbd2b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5dd50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_582031e8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dd50

// @f4 0x140c5ddd0
// <lambda_ebf47faa9c986caaffbb9ace3abce1eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5dde0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ebf47faa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5dde0

// @f4 0x140c5ddf0
// <lambda_ebf47faa9c986caaffbb9ace3abce1eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5de00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ebf47faa(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5de00

// @f4 0x140c5de40
// <lambda_c81bac20e784d788d356700bff8d677c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5de50 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(AssetRegistry* registry, Asset* asset);

bool lambda_c81bac20_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1438ccfd0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // Apply the registry operation to the first two asset kinds.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c5de50

// @f4 0x140c5de90
// <lambda_c81bac20e784d788d356700bff8d677c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5dea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c81bac20(ManagedObject* const& object)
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
}   // namespace f4m_140c5dea0

// @f4 0x140c5def0
// <lambda_b27ff77c7baeb93efa13627049ec4ba7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5df00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5df00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5df00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5df00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5df00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b27ff77c_op_call(void* context, Entry140c5df00** item)
{
    EntryManager140c5df00* manager = DAT_1458cd0a0;
    Entry140c5df00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5df00

// @f4 0x140c5df40
// <lambda_b27ff77c7baeb93efa13627049ec4ba7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5df50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b27ff77c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5df50

// @f4 0x140c5e070
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,QuestTargetArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1520
namespace f4m_140c5e080 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FindNearestObjectiveFunctor_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FindNearestObjectiveFunctor_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140c5e080

// @f4 0x140c5e110
// PlayerCharacter::ForEachQuestTarget<`anonymous namespace'::FindNearestObjectiveFunctor>   playercharacter.h:772
namespace f4m_140c5e120 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class TableVisitor;

// src: reasoned name. A table walked under the manager's spin lock.
class GuardedTable {
public:
    // Visits each entry. The game keeps no unwind state across this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl(TableVisitor& visitor) throw();
};

// src: reasoned name. A manager with a spin lock at +0x630 that guards the table at +0x7f8.
class GuardedTableOwner {
public:
    void PlayerCharacter_ForEachQuestTarget(TableVisitor& visitor);

    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x7f8 - 0x638];
    GuardedTable table;  // 7f8
};

// Visits the table while holding the spin lock.
void GuardedTableOwner::PlayerCharacter_ForEachQuestTarget(TableVisitor& visitor)
{
    BSAutoSpinLock locker(&lock);
    table.BSTScatterTableBase_ForEachImpl(visitor);
}
}   // namespace f4m_140c5e120

// @f4 0x140c5e1a0
// BGSLoadGameBuffer::LoadFormID<Hazard>   bgsloadgamebuffer.h:123
namespace f4m_140c5e1b0 {
class Hazard : public TESForm
{
public:
	virtual ~Hazard();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_2(void* a_stream, Hazard** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<Hazard*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace f4m_140c5e1b0

// @f4 0x140c5e200
// BGSLoadGameBuffer::LoadFormID<Hazard,BSUntypedPointerHandle<21,5> >   bgsloadgamebuffer.h:136
namespace f4m_140c5e210 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140c5e210
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_143786d68[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_hNull;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_3(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    TESObjectREFR_140c5e210* ref = (TESObjectREFR_140c5e210*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_143786d68, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_hNull;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140c5e210

// @f4 0x140c5e2a0
// BGSSaveGameBuffer::SaveFormID<Hazard,BSUntypedPointerHandle<21,5> >   bgssavegamebuffer.h:139
namespace f4m_140c5e2b0 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct BSHandleRefObject_140c5e2b0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct Hazard_140c5e2b0 {
    char pad00[0x20];
    BSHandleRefObject_140c5e2b0 handleRefObject; // 0x20
};

struct BGSSaveGameBuffer_140c5e2b0;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_2(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &hazard);
    BGSSaveGameBuffer_SaveFormID(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140c5e2b0

// @f4 0x140c5e350
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard,HandleManager> >   bspointerhandlesmartpointer.h:69
namespace f4m_140c5e360 {
void BSPointerHandleManagerInterface_GetSmartPointer(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSPointerHandleSmartPointer_ctor(char* arg0, void* arg1)
{
    *reinterpret_cast<char**>(arg0) = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(arg1, arg0);
    return arg0;
}
}   // namespace f4m_140c5e360

// @f4 0x140c5e380
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c5e390 {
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
}   // namespace f4m_140c5e390

// @f4 0x140c5e3e0
// GuideEffect::GuideEffect   guideeffect.cpp:146
namespace f4m_140c5e3f0 {
struct ArrayHeap;
struct ArrayCount;
struct ActiveEffect;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();
void ActiveEffect_ctor(ActiveEffect* effect) throw();

// src: RTTI GuideEffect
extern void* DAT_142d2f468[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct ActiveEffect {
    void** vtable;
    char unknown008[0x90];
    ActiveEffect() { ActiveEffect_ctor(this); }
};

// src: RTTI GuideEffect
struct GuideEffectHead : ActiveEffect {
    GuideEffectHead() { vtable = DAT_142d2f468; }
};

// src: RTTI GuideEffect
struct GuideEffect : GuideEffectHead {
    void* target;
    void* path;
    uint32_t step;
    Array points;

    GuideEffect();
};

GuideEffect::GuideEffect()
    : target(0), path(0), step(0)
{
}
}   // namespace f4m_140c5e3f0

// @f4 0x140c5e470
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c5e480 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c5e480

// @f4 0x140c5e4e0
// GuideEffect::~GuideEffect
namespace f4m_140c5e4f0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0xb0.  src: reasoned name
struct ArrayOwner {
    char unknown000[0xb0];
    HeapArray array;

    void GuideEffect_dtor();
};

void ActiveEffect_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::GuideEffect_dtor()
{
    array.Destroy();
    ActiveEffect_dtor(this);
}
}   // namespace f4m_140c5e4f0

// @f4 0x140c5e550
// NiPointer<Hazard>::operator=   nismartpointer.h:155
namespace f4m_140c5e560 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c5e560

// @f4 0x140c5e720
// GuideEffect::`scalar deleting destructor'
namespace f4m_140c5e730 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw(); // BSTArrayHeapAllocator destructor

// src: modding community (BSTArray)
struct BSTArray_140c5e730 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI
class GuideEffect
{
public:
    GuideEffect* GuideEffect_scalar_deleting_destructor(uint32_t flags);

    uint8_t            base[0xB0]; // the ActiveEffect part
    BSTArray_140c5e730 targets;    // 0xB0
};

void ActiveEffect_dtor(GuideEffect* effect) throw(); // ActiveEffect destructor

// Virtual slot 0, the scalar deleting destructor: destroys the target array and the base part, then frees the block
// when asked.
GuideEffect* GuideEffect::GuideEffect_scalar_deleting_destructor(uint32_t flags)
{
    targets.Destroy();
    ActiveEffect_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140c5e730

// @f4 0x140c5e7d0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140c5e7e0 {
// BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleHazardBSUntypedPointerHandle215 {
    BSPointerHandleHazardBSUntypedPointerHandle215(const BSPointerHandleHazardBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleHazardBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::Add(BSPointerHandleHazardBSUntypedPointerHandle215&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleHazardBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleHazardBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleHazardBSUntypedPointerHandle215(static_cast<BSPointerHandleHazardBSUntypedPointerHandle215&&>(item));
    return index;
}
}   // namespace f4m_140c5e7e0

// @f4 0x140c5e830
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c5e840 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleHazardBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140c5e840

// @f4 0x140c5e870
// GuideEffect::CheckTarget   guideeffect.cpp:152
namespace f4m_140c5e880 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char GuideEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	if (v1 == TESObjectREFR_pPlayerRefr)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5e880

// @f4 0x140c5e8a0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c5e8b0 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c5e8b0

// @f4 0x140c5ee20
// BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle   bspointerhandlemanager.h:269
namespace f4m_140c5ee30 {
struct VolU32_140c5ee30 {
    volatile uint32_t v;
};

struct HandleEntry_140c5ee30 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_140c5ee30 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140c5ee30 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140c5ee30 kRefObj;
};

struct BSPointerHandle_140c5ee30 {
    uint32_t uiHandle;
    BSPointerHandle_140c5ee30() : uiHandle(0) {}
    BSPointerHandle_140c5ee30(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140c5ee30& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140c5ee30& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140c5ee30 BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleManagerLock[];
extern HandleEntry_140c5ee30 BSPointerHandleManager_HandleEntries[];
extern BSPointerHandle_140c5ee30 BSUntypedPointerHandle_hNull_2;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_op_assign_2(void** dst, BSHandleRefObject_140c5ee30* obj);
}

__forceinline BSPointerHandle_140c5ee30 GetHandle_140c5ee30(Object_140c5ee30* apObject) {
    BSPointerHandle_140c5ee30 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140c5ee30
BSPointerHandle_140c5ee30 __fastcall CreateHandle_140c5ee30(Object_140c5ee30* apObject) {
    BSPointerHandle_140c5ee30 outHandle;
    if (apObject) {
        outHandle = GetHandle_140c5ee30(apObject);
        if (outHandle == BSUntypedPointerHandle_hNull_2) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_HandleManagerLock);

            outHandle = GetHandle_140c5ee30(apObject);
            if (outHandle == BSUntypedPointerHandle_hNull_2) {
                if (BSPointerHandleManager_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140c5ee30& entry = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_iFreeListHead.v | age;
                    NiPointer_op_assign_2(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_iFreeListHead.v) {
                        BSPointerHandleManager_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace f4m_140c5ee30

// @f4 0x140c5f090
// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetHandle   bspointerhandlemanager.h:534
namespace f4m_140c5f0a0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_hNull;

Object* BSPointerHandleManagerInterface_CreateHandle(Object* object, const Source* source);

Object* BSPointerHandleManagerInterface_GetHandle(Object* object, const Source* source)
{
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object->unknown000 = BSUntypedPointerHandle_hNull;
        return object;
    }
    BSPointerHandleManagerInterface_CreateHandle(object, source);
    return object;
}
}   // namespace f4m_140c5f0a0

// @f4 0x140c5f0d0
// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_140c5f0e0 {
// src: PC_PDB_2019 0x140c5f0e0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries_2[];

// Owns the slot table BSPointerHandleManager_HandleEntries_2; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c5f0e0(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c5f0e0(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries_2[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c5f0e0

// @f4 0x140c5f2f0
// GuideEffect::LoadGame   guideeffect.cpp:183
namespace f4m_140c5f300 {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Hazard;
class TESObjectREFR;
class Actor;

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x140c5f300 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class ActiveEffect;

// src: PC_PDB_2019 ReferenceEffectController
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// A playing sound.  src: PC_PDB_2019 BSSoundHandle
class BSSoundHandle {
public:
    uint32_t iSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

class NiNode;
class MagicItem;
class EffectItem;
class MagicTarget;
class TESBoundObject;
class ReferenceEffect;
template <class T>
class BSSimpleList;

// A counted pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
    // src: PC_PDB_2019 MagicSystem::CastingSource
    enum CastingSource {
    };
}

// A magic effect active on a target.  src: PC_PDB_2019 ActiveEffect
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 ActiveEffect::ConditionStatus
    enum ConditionStatus {
    };

    virtual ~ActiveEffect();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    ConditionStatus eConditionStatus;
    uint16_t usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

class TESQuest;
class TESQuestTarget;

// The quest target closest to the player.  src: PC_PDB_2019 ClosestQuestTarget
class ClosestQuestTarget {
public:
    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;
};

// A BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown140c5f300HazardArray {
public:
    // BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
    bool BSTArray_SetSize(uint32_t auiSize);

    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >*>(allocator.data)[auiIndex];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An effect that guides the player toward a quest target past hazards.  src: PC_PDB_2019 GuideEffect
class GuideEffect : public ActiveEffect {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ClosestQuestTarget closestTarget;
    Unknown140c5f300HazardArray hazardsA;
};

// Reads the hazards to avoid (saves from version 52 on), then the active effect.  src: PC_PDB_2019 0x140c5f300
void GuideEffect::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 52) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        hazardsA.BSTArray_SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(hazardsA[i]);
        }
    }
    ActiveEffect::LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140c5f300

// @f4 0x140c5f4b0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140c5f4c0 {
struct Array_140c5f4c0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140c5f4c0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140c5f4c0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_140c5f4c0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140c5f4c0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140c5f4c0

// @f4 0x140c5f770
// GuideEffect::Update   guideeffect.cpp:251
namespace f4m_140c5f780 {
class GuideEffect;

// src: RTTI (slot 5 of GuideEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void GuideEffect_Update(GuideEffect* object)
{
}
}   // namespace f4m_140c5f780

// @f4 0x142a95f60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a95f70 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a95f70

// @f4 0x142a95f90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a95fa0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock_2[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock_2);
}
}   // namespace f4m_142a95fa0

// @f4 0x142a95fa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a95fb0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a95fb0

// @f4 0x142a95fb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a95fc0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a95fc0

// @f4 0x142a95fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95fd0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95fd0

// @f4 0x142a95fd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a95fe0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a95fe0

// @f4 0x142a95ff0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a96000 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a96000

// @f4 0x142a96010
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a96020 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a96020

// @f4 0x142a96020
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a96030 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a96030

// @f4 0x142a96040
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96050 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96050

// @f4 0x142a96060
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96070 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96070

// @f4 0x142a96080
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a96090 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a96090

// @f4 0x142a960a0
// `anonymous namespace'::`dynamic initializer for 'guideRegistrar''   guideeffect.cpp:345
namespace f4m_142a960b0 {
extern unsigned char DAT_145a6a370[];

void GuideEffect_CheckTarget();
void GuideEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_guideRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a370, 25, GuideEffect_Instantiate, 0, GuideEffect_CheckTarget);
}
}   // namespace f4m_142a960b0

// @f4 0x142a960d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a960e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a394;
extern float DAT_145a6a398;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a394 = fBS2HkScaleSC_f;
	DAT_145a6a398 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a960e0

// @f4 0x142a96100
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a96110 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a384;
extern float DAT_145a6a388;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a384 = fHk2BSScaleSC;
	DAT_145a6a388 = fHk2BSScaleSC;
}
}   // namespace f4m_142a96110

// @f4 0x142bd5100
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5110 {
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
void DestroyNiPtrArray_142bd5110() {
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
}   // namespace f4m_142bd5110

// @f4 0x142bd5160
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5170

// @f4 0x142bd5170
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5180

// @f4 0x142bd5180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5190
