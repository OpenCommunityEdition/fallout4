#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140d20080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d20090 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d20090

// @f4 0x140d200d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d200e0 {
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
}   // namespace f4m_140d200e0

// @f4 0x140d20490
// ChainExplosion::Initialize   chainexplosion.cpp:108
namespace f4m_140d204a0 {
extern void* DAT_145a6ad70;
void Explosion_Manager_Add(void*, void*);

void ChainExplosion_Initialize(void* apArg1)
{
    Explosion_Manager_Add(DAT_145a6ad70, apArg1);
}
}   // namespace f4m_140d204a0

// @f4 0x140d20760
// ChainExplosion::LoadGame   chainexplosion.cpp:428
namespace f4m_140d20770 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;
class Projectile;
class BGSProjectile;
class MagicItem;
class TESObjectWEAP;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;

// src: PC_PDB_2019
class Explosion
{
public:
    virtual ~Explosion();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad008[0x600 - 0x008];
};

struct BeamProjectileImpactEvent;

// src: PC_PDB_2019
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
struct BGSObjectInstanceT
{
    T* pObject;                 // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019
namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
    };
}

// src: PC_PDB_2019
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 NextProjectileOrigin;                                  // 608
    BSTArray<ActorHandle, BSTArrayHeapAllocator> hPastTargetsA;     // 618
    ActorHandle hCurrentTarget;                                     // 630
    ProjectileHandle hProjectile;                                   // 634
    BGSProjectile* pOriginalProjectileBase;                         // 638
    MagicItem* pSpell;                                              // 640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                 // 648
    MagicSystem::CastingSource eCastingSource;                      // 658
    float fTimer;                                                   // 65c
    float fEffectiveness;                                           // 660
    float fProjectilePower;                                         // 664
    bool bWaiting;                                                  // 668
};

// src: PC_PDB_2019 0x140d20770
void ChainExplosion::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5d);
    Explosion::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveness, sizeof(fEffectiveness), sizeof(fEffectiveness));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&bWaiting, sizeof(bWaiting), sizeof(bWaiting));
    apLoadGameBuffer->LoadDataEndian(&fProjectilePower, sizeof(fProjectilePower), sizeof(fProjectilePower));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
    apLoadGameBuffer->LoadFormID(hProjectile);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<ActorHandle, BSTArrayHeapAllocator>& targets = hPastTargetsA;
    targets.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apLoadGameBuffer->LoadFormID(targets[i]);
    scope.Restore();
}
}   // namespace f4m_140d20770

// @f4 0x140d20890
// ChainExplosion::InitLoadGame   chainexplosion.cpp:446
namespace f4m_140d208a0 {
void Explosion_InitLoadGame();

void ChainExplosion_InitLoadGame(void)
{
    Explosion_InitLoadGame();
    return;
}
}   // namespace f4m_140d208a0

// @f4 0x140d208a0
// ChainExplosion::FinishLoadGame   chainexplosion.cpp:453
namespace f4m_140d208b0 {
void Explosion_FinishLoadGame();

void ChainExplosion_FinishLoadGame(void)
{
    Explosion_FinishLoadGame();
    return;
}
}   // namespace f4m_140d208b0

// @f4 0x140d208b0
// ChainExplosion::Revert   chainexplosion.cpp:460
namespace f4m_140d208c0 {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_hNull;  // BSUntypedPointerHandle<21,5>::hNull.iBits  // src: PDB 1.10.155

// Thread-local marker at .tls + 0x9c0: the load state of the form being reverted.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class BGSLoadFormBuffer;

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>: the actors this explosion already hit.
// src: PDB 1.10.155
struct PastTargetArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Deallocate() { allocator.Deallocate(); }
};

// ChainExplosion, virtual function slot 21.  // src: RTTI
struct ChainExplosion
{
    char pad_0000[0x618];                  // Explosion base object
    PastTargetArray hPastTargetsA;         // 0x618
    unsigned int hCurrentTarget;           // 0x630
    unsigned int hProjectile;              // 0x634
    char pad_0638[0x65c - 0x638];
    float fTimer;                          // 0x65c
    float fEffectiveness;                  // 0x660
    float fProjectilePower;                // 0x664
    bool bWaiting;                         // 0x668

    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);  // ChainExplosion::Revert  // src: PDB 1.10.155
};

// Remembers the thread-local revert marker and sets the new one.  // src: reasoned
struct RevertState
{
    int saved;

    RevertState(int aState) : saved(etMemContextS) { etMemContextS = aState; }
};

void Explosion_Revert(ChainExplosion* apThis, BGSLoadFormBuffer* apLoadGameBuffer);  // Explosion::Revert  // src: PDB 1.10.155

// ChainExplosion::Revert  // src: PDB 1.10.155
void ChainExplosion::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    PastTargetArray* pTargets = &hPastTargetsA;
    RevertState state(0x5d);

    Explosion_Revert(this, apLoadGameBuffer);

    if (pTargets->allocator.data != nullptr)
    {
        pTargets->Deallocate();
        pTargets->base.size = 0;
    }

    unsigned int& rTarget = hCurrentTarget;
    unsigned int& rProjectile = hProjectile;
    rTarget = BSUntypedPointerHandle_hNull;
    rProjectile = BSUntypedPointerHandle_hNull;
    fTimer = 0.0f;
    fEffectiveness = 1.0f;
    fProjectilePower = 1.0f;
    bWaiting = false;

    etMemContextS = state.saved;
}
}   // namespace f4m_140d208c0

// @f4 0x140d20aa0
// ChainExplosion::FindTargets   chainexplosion.cpp:475
namespace f4m_140d20ab0 {
class ChainExplosion;

// src: RTTI (slot 200 of ChainExplosion's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ChainExplosion_FindTargets(ChainExplosion* object)
{
}
}   // namespace f4m_140d20ab0

// @f4 0x140d20e40
// ChainExplosion::SetCurrentTarget   chainexplosion.cpp:402
namespace f4m_140d20e50 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

// One reference the tracker follows.  src: reasoned name
struct ObjectReference {
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, ObjectReference* reference);

// Remembers the references it is handed, one handle each.  src: reasoned name
class ReferenceTracker {
public:
    uint8_t unk0000[0x618];   // 0x000, fields this function does not touch
    HandleArray handles;      // 0x618
    uint32_t currentHandle;   // 0x630
};

void ChainExplosion_SetCurrentTarget(ReferenceTracker* tracker, ObjectReference* reference)
{
    uint32_t handle;
    if (reference != 0 && (reference->handleBits & 0x3FF) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, reference);
        handle = resolved;
    }

    tracker->currentHandle = handle;
    if (handle != BSUntypedPointerHandle_hNull)
    {
        HandleArray* array = &tracker->handles;
        HeapAllocatorFunctor allocator(array);
        uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(array->data) + index;
            if (slot)
                *slot = tracker->currentHandle;
        }
    }
}
}   // namespace f4m_140d20e50

// @f4 0x140d21230
// <lambda_c94c8a411083bbf30be842d11efce478>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d21240 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c94c8a41_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d21240

// @f4 0x140d212b0
// <lambda_41d2a338fc0dc2a64c1e819d562cb036>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d212c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_41d2a338_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d212c0

// @f4 0x140d21340
// <lambda_96ff56865ee3b96b9e8988a198d463b0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d21350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d21350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d21350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d21350* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140d21350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_96ff5686_op_call(void* context, Entry140d21350** item)
{
    EntryManager140d21350* manager = DAT_1438ccfd0;
    Entry140d21350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d21350

// @f4 0x140d21390
// <lambda_96ff56865ee3b96b9e8988a198d463b0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d213a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96ff5686(ManagedObject* const& object)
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
}   // namespace f4m_140d213a0

// @f4 0x140d21410
// <lambda_98aadadc7a55026002570d492588167a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d21420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_98aadadc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d21420

// @f4 0x140d21430
// <lambda_98aadadc7a55026002570d492588167a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d21440 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_98aadadc(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d21440

// @f4 0x140d21490
// Find<BSTEventSink<BeamProjectileImpactEvent> *,ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *,BSTEventSink<BeamProjectileImpactEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BeamProjectileI   bstarrayalg.h:197
namespace f4m_140d214a0 {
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
}   // namespace f4m_140d214a0

// @f4 0x140d214e0
// Find<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator,BSTEventSink<BeamProjectileImpactEvent> *>   bstarrayalg.h:220
namespace f4m_140d214f0 {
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
}   // namespace f4m_140d214f0

// @f4 0x140d21530
// IsInArray<BSTEventSink<BeamProjectileImpactEvent> *,ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent> *,BSTEventSink<BeamProjectileImpactEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BeamProjec   bstarrayalg.h:305
namespace f4m_140d21540 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BeamProjectileImpactEvent>*, BSTEventSink<BeamProjectileImpactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBeamProjectileImpactEventEqualFunctor {
    bool operator()(const BSTEventSinkBeamProjectileImpactEvent* a, const BSTEventSinkBeamProjectileImpactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& array, BSTEventSinkBeamProjectileImpactEvent*& key, BSTEventSinkBeamProjectileImpactEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBeamProjectileImpactEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d21540

// @f4 0x140d21590
// IsInArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator,BSTEventSink<BeamProjectileImpactEvent> *>   bstarrayalg.h:310
namespace f4m_140d215a0 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBeamProjectileImpactEventPtrArray& array, BSTEventSinkBeamProjectileImpactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBeamProjectileImpactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d215a0

// @f4 0x140d215f0
// BGSLoadGameBuffer::LoadFormID<Projectile>   bgsloadgamebuffer.h:123
namespace f4m_140d21600 {
// src: RTTI
class Projectile : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a Projectile; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, Projectile** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<Projectile*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140d21600

// @f4 0x140d21650
// BGSLoadGameBuffer::LoadFormID<Projectile,BSUntypedPointerHandle<21,5> >   bgsloadgamebuffer.h:136
namespace f4m_140d21660 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140d21660
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_14378a948[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_hNull;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_CreateHandle_2(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_3(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    TESObjectREFR_140d21660* ref = (TESObjectREFR_140d21660*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_14378a948, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_hNull;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_CreateHandle_2(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140d21660

// @f4 0x140d216f0
// BGSSaveGameBuffer::SaveFormID<Projectile,BSUntypedPointerHandle<21,5> >   bgssavegamebuffer.h:139
namespace f4m_140d21700 {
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
}   // namespace f4m_140d21700

// @f4 0x140d217a0
// ConcreteExplosionFactory<ChainExplosion,1>::ConcreteExplosionFactory<ChainExplosion,1>   explosion.h:111
namespace f4m_140d217b0 {
void IExplosionFactory_RegisterFactory(uint8_t kind, void* object);
extern char DAT_142d3afc0[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d3afc0, then registers the object with
// IExplosionFactory_RegisterFactory under kind 1).
void** ConcreteExplosionFactory_ctor(void** object)
{
    object[0] = DAT_142d3afc0;
    IExplosionFactory_RegisterFactory(1, object);
    return object;
}
}   // namespace f4m_140d217b0

// @f4 0x140d21810
// ConcreteExplosionFactory<ChainExplosion,1>::~ConcreteExplosionFactory<ChainExplosion,1>   explosion.h:118
namespace f4m_140d21820 {
uint64_t IExplosionFactory_UnregisterFactory(uint8_t);
uint64_t IExplosionFactory_dtor(uint64_t);

extern unsigned char DAT_142d3afc0[];

uint64_t ConcreteExplosionFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3afc0);
    IExplosionFactory_UnregisterFactory(1);
    return IExplosionFactory_dtor(arg1);
}
}   // namespace f4m_140d21820

// @f4 0x140d218f0
// BSTEventSink<BeamProjectileImpactEvent>::`scalar deleting destructor'
namespace f4m_140d21900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BeamProjectileImpactEvent;

// src: RTTI (BSTEventSink<BeamProjectileImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BeamProjectileImpactEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d21900

// @f4 0x140d21940
// ConcreteExplosionFactory<ChainExplosion,1>::`scalar deleting destructor'
namespace f4m_140d21950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3afc0[];
extern unsigned char DAT_1438cc980[];
void* IExplosionFactory_dtor(void*);
void* IExplosionFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteExplosionFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3afc0;
    IExplosionFactory_UnregisterFactory(1, apArg2);
    IExplosionFactory_dtor(apArg1);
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
}   // namespace f4m_140d21950

// @f4 0x140d219b0
// `anonymous namespace'::ActorTargetCheck::`scalar deleting destructor'
namespace f4m_140d219c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d30200[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* ActorTargetCheck_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d30200;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d219c0

// @f4 0x140d21a00
// ChainExplosion::`scalar deleting destructor'
namespace f4m_140d21a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ChainExplosion_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* ChainExplosion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ChainExplosion_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140d21a10

// @f4 0x140d21a60
// IExplosionFactory::`scalar deleting destructor'
namespace f4m_140d21a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IExplosionFactory_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IExplosionFactory_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IExplosionFactory_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d21a70

// @f4 0x140d21ac0
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d21ad0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140d21ad0

// @f4 0x140d21b20
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d21b30 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBeamProjectileImpactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace f4m_140d21b30

// @f4 0x140d21b60
// ConcreteExplosionFactory<ChainExplosion,1>::Create   explosion.h:126
namespace f4m_140d21b70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void ChainExplosion_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteExplosionFactory_Create(void*, void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 1648, 16, true);
    if (result != 0) {
        ChainExplosion_ctor(result, object);
    }
}
}   // namespace f4m_140d21b70

// @f4 0x140d21bc0
// BSPointerHandleManagerInterface<Projectile,HandleManager>::CreateHandle   bspointerhandlemanager.h:269
namespace f4m_140d21bd0 {
struct VolU32_140d21bd0 {
    volatile uint32_t v;
};

struct HandleEntry_140d21bd0 {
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

struct BSHandleRefObject_140d21bd0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140d21bd0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140d21bd0 kRefObj;
};

struct BSPointerHandle_140d21bd0 {
    uint32_t uiHandle;
    BSPointerHandle_140d21bd0() : uiHandle(0) {}
    BSPointerHandle_140d21bd0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140d21bd0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140d21bd0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140d21bd0 BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleManagerLock[];
extern HandleEntry_140d21bd0 BSPointerHandleManager_HandleEntries[];
extern BSPointerHandle_140d21bd0 BSUntypedPointerHandle_hNull_2;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_op_assign(void** dst, BSHandleRefObject_140d21bd0* obj);
}

__forceinline BSPointerHandle_140d21bd0 GetHandle_140d21bd0(Object_140d21bd0* apObject) {
    BSPointerHandle_140d21bd0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140d21bd0
BSPointerHandle_140d21bd0 __fastcall CreateHandle_140d21bd0(Object_140d21bd0* apObject) {
    BSPointerHandle_140d21bd0 outHandle;
    if (apObject) {
        outHandle = GetHandle_140d21bd0(apObject);
        if (outHandle == BSUntypedPointerHandle_hNull_2) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_HandleManagerLock);

            outHandle = GetHandle_140d21bd0(apObject);
            if (outHandle == BSUntypedPointerHandle_hNull_2) {
                if (BSPointerHandleManager_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140d21bd0& entry = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_iFreeListHead.v | age;
                    NiPointer_op_assign(&entry.pObject, &apObject->kRefObj);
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
}   // namespace f4m_140d21bd0

// @f4 0x140d21db0
// BSPointerHandleManagerInterface<Projectile,HandleManager>::GetHandle   bspointerhandlemanager.h:534
namespace f4m_140d21dc0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle_2(void* self);

struct Param_140d21dc0 {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* BSPointerHandleManagerInterface_GetHandle(uint32_t* self, Param_140d21dc0* param)
{
    if (param != nullptr && (param->unk28 & 0x3FF) == 0) {
        *self = BSUntypedPointerHandle_hNull;
        return self;
    }
    BSPointerHandleManagerInterface_CreateHandle_2(self);
    return self;
}
}   // namespace f4m_140d21dc0

// @f4 0x140d22030
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d22040 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBeamProjectileImpactEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace f4m_140d22040

// @f4 0x140d220a0
// BSTEventSource<BeamProjectileImpactEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d220b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d220b0

// @f4 0x140d22250
// BSTArray<BSTEventSink<BeamProjectileImpactEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d22260 {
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
}   // namespace f4m_140d22260

// @f4 0x140d222f0
// BSTEventSource<BeamProjectileImpactEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d22300 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d22300

// @f4 0x142a9ec00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9ec10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9ec10

// @f4 0x142a9ec20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9ec30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9ec30

// @f4 0x142a9ec40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9ec50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9ec50

// @f4 0x142a9ecb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9ecc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9ecc0

// @f4 0x142a9ecd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9ece0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9ece0

// @f4 0x142a9ecf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9ed00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9ed00

// @f4 0x142a9ed10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9ed20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9ed20

// @f4 0x142a9ed30
// `anonymous namespace'::`dynamic initializer for 'sDefaultChainExplosionFactory''   chainexplosion.cpp:49
namespace f4m_142a9ed40 {
extern unsigned char sDefaultChainExplosionFactory_f[];
void IExplosionFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDefaultChainExplosionFactory();

void init_sDefaultChainExplosionFactory()
{
    IExplosionFactory_RegisterFactory(1, sDefaultChainExplosionFactory_f);
    atexit_f(destroy_sDefaultChainExplosionFactory);
}
}   // namespace f4m_142a9ed40

// @f4 0x142a9ed60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9ed70 {
struct UniformFloatVector {
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_f;
extern UniformFloatVector vBS2HkScaleSC_f;

// src: reasoned name from initializing all three global vector components from one scale.
void InitializeUniformGlobalVector()
{
    const float scale = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.x = scale;
    vBS2HkScaleSC_f.y = scale;
    vBS2HkScaleSC_f.z = scale;
}
}   // namespace f4m_142a9ed70

// @f4 0x142a9ed90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9eda0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73c64;
extern float DAT_145a73c68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73c64 = fHk2BSScaleSC;
	DAT_145a73c68 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9eda0

// @f4 0x142bd9400
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd9410 {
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
void DestroyNiPtrArray_142bd9410() {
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
}   // namespace f4m_142bd9410

// @f4 0x142bd94d0
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultChainExplosionFactory''
namespace f4m_142bd94e0 {
extern unsigned char DAT_142d3afc0[];
extern void* sDefaultChainExplosionFactory_f;
void IExplosionFactory_dtor(void*);
void IExplosionFactory_UnregisterFactory(unsigned char);

void destroy_sDefaultChainExplosionFactory()
{
    sDefaultChainExplosionFactory_f = DAT_142d3afc0;
    IExplosionFactory_UnregisterFactory(1);
    IExplosionFactory_dtor(&sDefaultChainExplosionFactory_f);
}
}   // namespace f4m_142bd94e0
