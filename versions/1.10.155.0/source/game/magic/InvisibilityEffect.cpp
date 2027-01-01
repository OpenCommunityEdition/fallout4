#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5fe20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5fe30 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5fe30

// @f4 0x140c5fe70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5fe80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5fe80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5fe80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5fe80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5fe80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c5fe80** item)
{
    EntryManager140c5fe80* manager = DAT_1458cd0a0;
    Entry140c5fe80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5fe80

// @f4 0x140c5fec0
// InvisibilityEffect::InvisibilityEffect   invisibilityeffect.cpp:40
namespace f4m_140c5fed0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2f8a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* InvisibilityEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::InvisibilityEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = DAT_142d2f8a8;
    return this;
}
}   // namespace f4m_140c5fed0

// @f4 0x140c5fef0
// InvisibilityEffect::Instantiate   invisibilityeffect.cpp:112
namespace f4m_140c5ff00 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2f8a8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5ff00_Tls {
    uint32_t prev;
    _140c5ff00_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5ff00_Tls() { etMemContextS = prev; }
};

struct _140c5ff00_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5ff00(void* a, void* b, void* c) {
    _140c5ff00_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5ff00_Obj* obj = (_140c5ff00_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2f8a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5ff00

// @f4 0x140c5ffb0
// InvisibilityEffect::FinishLoadGame   invisibilityeffect.cpp:122
namespace f4m_140c5ffc0 {
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

namespace MagicSystem
{
    // src: PC_PDB_2019 0x14007b900
    float GetInvisibilityMaxRefraction();
    // src: PC_PDB_2019 0x14007b910
    float GetInvisibilityMinRefraction();
}

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget* apTarget);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float afDelta);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3& arLocation);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class ValueModifierEffect : public ActiveEffect
{
};

class InvisibilityEffect : public ValueModifierEffect
{
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Actor virtual slots not yet declared in Actor.h: SetAlpha (slot 252, +0x7e0) and SetRefraction (slot 232, +0x740).
typedef void (*ActorSetAlphaFn)(Actor*, float);
typedef void (*ActorSetRefractionFn)(Actor*, bool, float);

// Q14: separate min/max inline helpers with !(afValue >= afMin) so the lower clamp keeps `comiss xmm7, xmm6; jae` under both /O2 and /O2 /fp:fast
static inline float ClampUpperFloat(float afValue, float afMax)
{
    return afValue > afMax ? afMax : afValue;
}

static inline float ClampLowerFloat(float afValue, float afMin)
{
    return !(afValue >= afMin) ? afMin : afValue;
}

// src: PC_PDB_2019 0x140c5ffc0
void InvisibilityEffect::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    (*(ActorSetAlphaFn**)pActor)[252](pActor, 1.0f);

    ActorValueInfo* pInvisibility = ActorValue::QInstance().pINVISIBILITY;
    float fInvisibility = static_cast<ActorValueOwner*>(pActor)->GetActorValue(*pInvisibility) * 0.01f;

    float fRefraction = 0.0f;
    // Q14: clamp inside the condition so the compiler threads the 1.0f branch past the > 0.0f test and places the upper check after the tail jump
    if ((fInvisibility = ClampUpperFloat(ClampLowerFloat(fInvisibility, 0.0f), 1.0f)) > 0.0f)
    {
        float fMaxRefraction = MagicSystem::GetInvisibilityMaxRefraction();
        float fMinRefraction = MagicSystem::GetInvisibilityMinRefraction();
        fRefraction = (fMaxRefraction - fMinRefraction) * (1.0f - fInvisibility) + fMinRefraction;
    }

    (*(ActorSetRefractionFn**)pActor)[232](pActor, true, fRefraction);
}
}   // namespace f4m_140c5ffc0

// @f4 0x140c600a0
// InvisibilityEffect::Revert   invisibilityeffect.cpp:143
namespace f4m_140c600b0 {
// The effect context getter.  src: traced callee
extern "C" void* BGSLoadFormData_GetActor(void* p);

// The effect reset.  src: traced callee
extern "C" void ActiveEffect_Revert(void* self, void* a2);

// The context's virtual table; slot 232 is the apply.  src: reasoned name
struct VTable {
    void* m_pad000[0xe8];
    void (*m_pMethod232)(void* self, bool a2, float a3);   // +0x740
};

// The context.  src: reasoned name
struct Result {
    VTable* m_pVTable;   // +0x00
};

// Resets the effect and applies the context.  src: reasoned name
void InvisibilityEffect_Revert(void* self, void* a2)
{
    Result* r = (Result*)BGSLoadFormData_GetActor((char*)a2 + 0x28);
    ActiveEffect_Revert(self, a2);
    r->m_pVTable->m_pMethod232(r, true, 0.0f);
}
}   // namespace f4m_140c600b0

// @f4 0x140c60100
// InvisibilityEffect::Update   invisibilityeffect.cpp:71
namespace f4m_140c60110 {
void ValueModifierEffect_Update();

void InvisibilityEffect_Update(void)
{
    ValueModifierEffect_Update();
    return;
}
}   // namespace f4m_140c60110

// @f4 0x140c60110
// InvisibilityEffect::Start   invisibilityeffect.cpp:46
namespace f4m_140c60120 {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0x108];
    const ActorValueInfo* invisibility;  // src: STRING "Invisibility"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class Actor {
public:
    void SetAlpha(float alpha)
    {
        typedef void (*SetAlphaFn)(Actor*, float);
        reinterpret_cast<SetAlphaFn>(vtable[0x7e0 / sizeof(void*)])(this, alpha);
    }

    void SetRefraction(bool enabled, float amount)
    {
        typedef void (*SetRefractionFn)(Actor*, bool, float);
        reinterpret_cast<SetRefractionFn>(vtable[0x740 / sizeof(void*)])(this, enabled, amount);
    }

    const ActorValueOwner& GetActorValueOwner() const { return actorValues; }

private:
    const void* const* vtable;
    char beforeActorValues[0x58 - sizeof(void*)];
    ActorValueOwner actorValues;
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect {
protected:
    virtual void Start();

    char beforeTarget[0x58 - sizeof(void*)];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Start();
};

class InvisibilityEffect : public ValueModifierEffect {
protected:
    virtual void Start();
};

namespace MagicSystem {
float GetInvisibilityMaxRefraction();
float GetInvisibilityMinRefraction();
}

// src: PC_PDB_2019 0x140c60120
void InvisibilityEffect::Start()
{
    Actor* actor = target ? target->GetTargetAsActor() : 0;
    ValueModifierEffect::Start();
    if (actor) {
        actor->SetAlpha(1.0f);
        const ActorValueInfo& invisibilityValue = *ActorValue::QInstance().invisibility;
        const float value = actor->GetActorValueOwner().GetActorValue(invisibilityValue) * 0.01f;
        float invisibility = 0.0f;
        if (value >= 0.0f) {
            invisibility = value;
            if (invisibility > 1.0f)
                invisibility = 1.0f;
        }
        const float maximum = MagicSystem::GetInvisibilityMaxRefraction();
        const float minimum = MagicSystem::GetInvisibilityMinRefraction();
        actor->SetRefraction(true, minimum + (maximum - minimum) * (1.0f - invisibility));
    }
}
}   // namespace f4m_140c60120

// @f4 0x140c60320
// <lambda_c8101d8100302300c930faa3e7628b35>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c60330 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_c8101d81_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c60330

// @f4 0x140c603a0
// <lambda_e3971847b8e501fa9982781e11f4615c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c603b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e3971847_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c603b0

// @f4 0x140c60430
// <lambda_778ffc267ae04a97cdaa1373c55b28fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c60440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_778ffc26_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c60440

// @f4 0x140c60450
// <lambda_778ffc267ae04a97cdaa1373c55b28fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c60460 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_778ffc26(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c60460

// @f4 0x140c604a0
// <lambda_f072ad22f31a3134dc4705240b696147>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c604b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c604b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c604b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c604b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c604b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f072ad22_op_call(void* context, Entry140c604b0** item)
{
    EntryManager140c604b0* manager = DAT_1438ccfd0;
    Entry140c604b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c604b0

// @f4 0x140c604f0
// <lambda_f072ad22f31a3134dc4705240b696147>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c60500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f072ad22(ManagedObject* const& object)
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
}   // namespace f4m_140c60500

// @f4 0x140c60560
// InvisibilityEffect::`scalar deleting destructor'
namespace f4m_140c60570 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class InvisibilityEffect;

void ActiveEffect_dtor(InvisibilityEffect* object);  // InvisibilityEffect's destructor

// src: RTTI (slot 0 of InvisibilityEffect's vtable, .?AVInvisibilityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InvisibilityEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c60570

// @f4 0x142a96300
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a96310 {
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
}   // namespace f4m_142a96310

// @f4 0x142a96330
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a96340 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a96340

// @f4 0x142a96340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a96350 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a96350

// @f4 0x142a96350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a96360 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a96360

// @f4 0x142a96360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a96370 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a96370

// @f4 0x142a96370
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a96380 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a96380

// @f4 0x142a96390
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a963a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a963a0

// @f4 0x142a963b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a963c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a963c0

// @f4 0x142a963c0
// `anonymous namespace'::`dynamic initializer for 'chameleonRegistrar''   invisibilityeffect.cpp:32
namespace f4m_142a963d0 {
extern unsigned char DAT_145a6a411[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_chameleonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a411, 49, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a963d0

// @f4 0x142a963f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a96400 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a96400

// @f4 0x142a96410
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96420 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96420

// @f4 0x142a96430
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96440 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96440

// @f4 0x142a96450
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a96460 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a96460

// @f4 0x142a96470
// `anonymous namespace'::`dynamic initializer for 'invisibilityRegistrar''   invisibilityeffect.cpp:31
namespace f4m_142a96480 {
extern unsigned char DAT_145a6a410[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_invisibilityRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a410, 11, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a96480

// @f4 0x142a964a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a964b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a434;
extern float DAT_145a6a438;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a434 = fBS2HkScaleSC_f;
	DAT_145a6a438 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a964b0

// @f4 0x142a964d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a964e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a424;
extern float DAT_145a6a428;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a424 = fHk2BSScaleSC;
	DAT_145a6a428 = fHk2BSScaleSC;
}
}   // namespace f4m_142a964e0

// @f4 0x142bd5220
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5230 {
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
void DestroyNiPtrArray_142bd5230() {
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
}   // namespace f4m_142bd5230

// @f4 0x142bd5280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5290

// @f4 0x142bd5290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd52a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd52a0

// @f4 0x142bd52a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd52b0
