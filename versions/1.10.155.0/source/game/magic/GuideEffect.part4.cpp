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
