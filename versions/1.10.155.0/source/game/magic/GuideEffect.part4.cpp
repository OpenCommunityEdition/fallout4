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

// @f4 0x140c5f770
// GuideEffect::Update   guideeffect.cpp:251
namespace f4m_140c5f780 {
class GuideEffect;

// src: RTTI (slot 5 of GuideEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void GuideEffect_Update(GuideEffect* object)
{
}
}   // namespace f4m_140c5f780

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

// @f4 0x142bd5180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5190
