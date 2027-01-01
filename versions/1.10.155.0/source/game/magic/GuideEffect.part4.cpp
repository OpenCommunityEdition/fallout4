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
