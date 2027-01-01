#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140d57530
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d57540 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d57540

// @f4 0x140d57580
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d57590 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d57590 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d57590 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d57590* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d57590* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140d57590** item)
{
    EntryManager140d57590* manager = DAT_1458cd0a0;
    Entry140d57590* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d57590

// @f4 0x140d575e0
// <lambda_fbdc0466addcaa6442a8fce1d1c04ef6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d575f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fbdc0466_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d575f0

// @f4 0x140d57660
// <lambda_2a0642191653ff85d8c2f9171e920da5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d57670 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2a064219_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d57670

// @f4 0x140d576e0
// <lambda_5dd25053aa6a4056048df31f5b49f4da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d576f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5dd25053_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d576f0

// @f4 0x140d57770
// <lambda_e9183c9d5c67bf249389b90c0bc19e73>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d57780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e9183c9d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d57780

// @f4 0x140d57790
// <lambda_e9183c9d5c67bf249389b90c0bc19e73>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d577a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e9183c9d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d577a0

// @f4 0x140d577e0
// <lambda_441cc7a721b84617ebcefacda645cf6f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d577f0 {
struct ResourceCache {
    void* dispatch;
};

struct ResourceManager {
    uint8_t cacheHeader[0x100];
    ResourceCache cache;
};

struct ResourceEntry
{
    const void* dispatch;
    uint32_t resourceId;
    volatile long stateAndReferences;
};

struct ResourceHandle
{
    ResourceEntry* entry;
};

struct ResourceVisitor;
extern ResourceManager* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(ResourceCache* cache, ResourceEntry* entry);

bool lambda_441cc7a7_op_call(ResourceVisitor* visitor, const ResourceHandle& resource)
{
    ResourceEntry* entry = resource.entry;
    ResourceManager* manager = DAT_1438ccfd0;
    const uint32_t state = entry->stateAndReferences & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&manager->cache, entry);
        static_cast<void>(entry->stateAndReferences);
    }
    return true;
}
}   // namespace f4m_140d577f0

// @f4 0x140d57830
// <lambda_441cc7a721b84617ebcefacda645cf6f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d57840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_441cc7a7(ManagedObject* const& object)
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
}   // namespace f4m_140d57840

// @f4 0x140d57890
// <lambda_12215d0005be1258c5fe439edcbe5a7f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d578a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_12215d00_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d578a0

// @f4 0x140d578e0
// <lambda_12215d0005be1258c5fe439edcbe5a7f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d578f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_12215d00(ManagedObject* const& object)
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
}   // namespace f4m_140d578f0

// @f4 0x140d57940
// SpawnHazardEffect::SpawnHazardEffect   spawnhazardeffect.cpp:56
namespace f4m_140d57950 {
class Actor;
class MagicItem;
class EffectItem;
struct ActorCause;

extern "C" {
extern const unsigned char DAT_142d3e028[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
}

void ActiveEffect_ctor(void* effect, Actor* caster, MagicItem* spell, EffectItem* item);
void MemoryManager_UpdateInitState(unsigned char* state, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* pool, size_t size, unsigned alignment, bool aligned);
ActorCause* ActorCause_ctor(void* memory, Actor* actor);
void ActorCause_DecRefCount(ActorCause* cause);

struct ActorCause {
    char pad[0x14];
    long iRefCount;
};

struct ActorVtable {
    char pad[0x328];
    void (*SetActorCause)(Actor*, ActorCause*);
    ActorCause* (*GetActorCause)(Actor*);
};

class SpawnHazardEffect {
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    const void* vftable;
    char base[0x90];
    ActorCause* spActorCause;
    unsigned int hHazard;
};

// src: PC_PDB_2019 0x140d57950
SpawnHazardEffect::SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ActiveEffect_ctor(this, apCaster, apSpell, apEffect);
    vftable = DAT_142d3e028;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    spActorCause = 0;
    hHazard = 0;

    if (!apCaster)
        return;

    ActorCause* cause = (*(ActorVtable**)apCaster)->GetActorCause(apCaster);
    if (!cause) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
        cause = memory ? ActorCause_ctor(memory, apCaster) : 0;
        (*(ActorVtable**)apCaster)->SetActorCause(apCaster, cause);
    }

    ActorCause* oldCause = spActorCause;
    if (oldCause != cause) {
        if (cause)
            _InterlockedIncrement(&cause->iRefCount);
        spActorCause = cause;
        if (oldCause)
            ActorCause_DecRefCount(oldCause);
    }
}
}   // namespace f4m_140d57950

// @f4 0x140d57a40
// SpawnHazardEffect::~SpawnHazardEffect   spawnhazardeffect.cpp:72
namespace f4m_140d57a50 {
void ActorCause_DecRefCount(char*);
void ActiveEffect_dtor(char*);
extern char DAT_142d3e028[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SpawnHazardEffect_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3e028;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x98)) = 0;
        ActorCause_DecRefCount(value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value4 != 0) {
        ActorCause_DecRefCount(value4);
    }
    ActiveEffect_dtor(arg0);
}
}   // namespace f4m_140d57a50

// @f4 0x140d57a90
// SpawnHazardEffect::`scalar deleting destructor'
namespace f4m_140d57aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    void* m98; // +0x98
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3e028[];
extern unsigned char DAT_1438cc980[];
void* ActorCause_DecRefCount(void*);
void* ActiveEffect_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SpawnHazardEffect_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3e028;
    if (apArg1->m98 != 0)
    {
        void* value = apArg1->m98;
        apArg1->m98 = 0;
        ActorCause_DecRefCount(value);
    }
    if (apArg1->m98 != 0)
    {
        ActorCause_DecRefCount(apArg1->m98);
    }
    ActiveEffect_dtor(apArg1);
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
}   // namespace f4m_140d57aa0

// @f4 0x140d57ba0
// SpawnHazardEffect::HandleQueuedStart   spawnhazardeffect.cpp:90
namespace f4m_140d57bb0 {
// Handles a queued start: spawns the hazard unless bit 18 of the effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (SpawnHazardEffect)
class SpawnHazardEffect : public ActiveEffect
{
public:
    void SpawnHazardEffect_HandleQueuedStart();
    void SpawnHazardEffect_SpawnHazard();   // spawns the hazard
};

void SpawnHazardEffect::SpawnHazardEffect_HandleQueuedStart()
{
    if (!IsFlagSet(18))
        SpawnHazardEffect_SpawnHazard();
}
}   // namespace f4m_140d57bb0

// @f4 0x140d57bc0
// SpawnHazardEffect::Instantiate   spawnhazardeffect.cpp:45
namespace f4m_140d57bd0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140d57bd0
{
    explicit ScopedMemoryContext_140d57bd0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d57bd0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class Actor;
class MagicItem;
class EffectItem;

// src: RTTI.
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    char pad08[0x98 - 8];
};

// src: RTTI.
class SpawnHazardEffect : public ActiveEffect
{
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    char pad98[0xa8 - 0x98];
};

// src: PC_PDB_2019 0x140d57bd0
ActiveEffect* SpawnHazardEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140d57bd0 scope(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa8, 0, false);
    return memory ? new (memory) SpawnHazardEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140d57bd0

// @f4 0x140d57c70
// SpawnHazardEffect::SpawnHazard   spawnhazardeffect.cpp:97
namespace f4m_140d57c80 {
class HandleManager;
class ActorCause;
class BGSHazard;
class TESObjectCELL;
class MagicItem;
class EffectSetting;
class NiNode;
class TESBoundObject;
struct AddTargetData;

extern const NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

extern uint32_t BSUntypedPointerHandle_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject) {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = BSUntypedPointerHandle_hNull;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Hazard : public TESObjectREFR {
public:
    static Hazard* Spawn(const struct SpawnData& arData);
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSKeywordForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class ActorValueInfo;

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        uint32_t uiFlags;
        uint32_t uiUnknown04;
        BGSHazard* pHazard;
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
        uint64_t uiUnknown20;
        uint64_t uiUnknown28;
        uint64_t uiUnknown30;
        uint64_t uiUnknown38;
        uint64_t uiUnknown40;
        uint64_t uiUnknown48;
        uint64_t uiUnknown50;
        uint64_t uiUnknown58;
        int32_t eArchetype;
        uint32_t uiUnknown64;
        ActorValueInfo* pPrimaryActorValue;
        uint64_t uiUnknown70;
        uint64_t uiUnknown78;
        uint64_t uiUnknown80;
        ActorValueInfo* pSecondaryActorValue;
        uint64_t uiUnknown90;
        uint64_t uiUnknown98;
        uint64_t uiUnknownA0;
        uint64_t uiUnknownA8;
        uint64_t uiUnknownB0;
        float fHazardScale;
    };

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
};

struct SpawnData {
    SpawnData()
        : fDuration(0.0f)
        , fRadius(0.0f)
        , fMagnitude(0.0f)
        , bMustSpawn(true)
        , bPersistent(false)
    {
        ImpactNormal.x = NiPoint3_ZERO.x;
        ImpactNormal.y = NiPoint3_ZERO.y;
        ImpactNormal.z = NiPoint3_ZERO.z;
        ForwardVector.x = NiPoint3_ZERO.x;
        ForwardVector.y = NiPoint3_ZERO.y;
        ForwardVector.z = NiPoint3_ZERO.z;
    }

    void SetLocation(const NiPoint3& arLoc) {
        Location.x = arLoc.x;
        Location.y = arLoc.y;
        Location.z = arLoc.z;
    }

    void InheritAndScale(MagicItem* apSpell, EffectSetting* apEffectSetting, bool abFlag, float afScale);

    BGSHazard* pHazard;
    TESObjectCELL* pCell;
    NiPoint3 Location;
    NiPoint3 ImpactNormal;
    NiPoint3 ForwardVector;
    ActorCause* pActorCause;
    float fDuration;
    float fRadius;
    float fMagnitude;
    bool bMustSpawn;
    bool bPersistent;
    bool bIgnoreRadiusCheck;
};

class EffectItem {
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    EffectSetting* pEffectSetting;
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class BSSoundHandle {
public:
    uint32_t uiID;
    uint32_t uiUnknown04;
};

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<class Actor> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    int32_t eConditionStatus;
    uint16_t usUniqueID;
    int32_t eCastingSource;
};

class SpawnHazardEffect : public ActiveEffect {
public:
    void SpawnHazard();

    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<Hazard> hHazard;
};

// src: PC_PDB_2019 0x140d57c80
void SpawnHazardEffect::SpawnHazard() {
    TESObjectREFR* pTargetRef = pTarget->GetTargetStatsObject();
    BGSHazard* pHazard = QEffectSetting()->data.pHazard;
    if (pHazard && pTargetRef && pTargetRef->pParentCell) {
        SpawnData spawnData;
        spawnData.pHazard = pHazard;
        spawnData.pCell = pTargetRef->pParentCell;
        spawnData.SetLocation(pTargetRef->data.Location);
        spawnData.pActorCause = spActorCause;
        spawnData.bIgnoreRadiusCheck = true;
        spawnData.fMagnitude = GetMagnitude();
        float fScale = QEffectSetting()->data.fHazardScale;
        bool bDualCast = (uiFlags & 0x1000) != 0;
        MagicItem* pItem = pSpell;
        spawnData.InheritAndScale(pItem, QEffectSetting(), bDualCast, fScale);
        hHazard = BSPointerHandleManagerInterface<Hazard, HandleManager>::GetHandle(Hazard::Spawn(spawnData));
    }
}
}   // namespace f4m_140d57c80

// @f4 0x140d57e20
// SpawnHazardEffect::Start   spawnhazardeffect.cpp:78
namespace f4m_140d57e30 {
struct Object;
class Type1_58;
struct Result1;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};

struct Result1
{
	char pad00[0x78];
	unsigned __int64 u78;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
Result1* ActiveEffect_QEffectSetting(Object*);
void TaskQueueInterface_QueueActiveEffectStart(unsigned __int64, Object*);
void ActiveEffect_Dispel(Object*, unsigned char);

void SpawnHazardEffect_Start(Object* apThis)
{
	unsigned __int64 r0 = apThis->p58->V2();
	unsigned __int64 v0 = r0;
	Result1* r1 = ActiveEffect_QEffectSetting(apThis);
	if (r1->u78)
	{
	if (v0)
	{
	TaskQueueInterface_QueueActiveEffectStart(TaskQueueInterface_pInstance, apThis);
	return;
	}
	}
	ActiveEffect_Dispel(apThis, 1);
}
}   // namespace f4m_140d57e30

// @f4 0x142aa3c00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa3c10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa3c10

// @f4 0x142aa3c20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa3c30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa3c30

// @f4 0x142aa3c40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa3c50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa3c50

// @f4 0x142aa3c50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa3c60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa3c60

// @f4 0x142aa3c70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa3c80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa3c80

// @f4 0x142aa3c90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa3ca0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa3ca0

// @f4 0x142aa3cb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa3cc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa3cc0

// @f4 0x142aa3cd0
// `anonymous namespace'::`dynamic initializer for 'spawnHazardRegistrar''   spawnhazardeffect.cpp:141
namespace f4m_142aa3ce0 {
extern unsigned char DAT_145ac64b0[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);
void SpawnHazardEffect_Instantiate();

void init_spawnHazardRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145ac64b0, 40, SpawnHazardEffect_Instantiate, 0, 0);
}
}   // namespace f4m_142aa3ce0

// @f4 0x142aa3d00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa3d10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac64d4;
extern float DAT_145ac64d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac64d4 = fBS2HkScaleSC_f;
	DAT_145ac64d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa3d10

// @f4 0x142aa3d30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa3d40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac64c4;
extern float DAT_145ac64c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac64c4 = fHk2BSScaleSC;
	DAT_145ac64c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa3d40

// @f4 0x142bdc650
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdc660 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc660
