#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x140c7ac00
// <lambda_347ff46a781a1c35f6791eb6ddc06865>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7ac10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_347ff46a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ac10

// @f4 0x140c7ac80
// <lambda_8cb51f919bbab5651b3920c9697537a3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7ac90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8cb51f91_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ac90

// @f4 0x140c7ad00
// <lambda_cc1d1b7e5065a800b607eb643c3606df>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7ad10 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cc1d1b7e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ad10

// @f4 0x140c7ad90
// <lambda_d9a4ba23f2703bed64744d79e29ed3b0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7ada0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7ada0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7ada0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7ada0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c7ada0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d9a4ba23_op_call(void* context, Entry140c7ada0** item)
{
    EntryManager140c7ada0* manager = DAT_1438ccfd0;
    Entry140c7ada0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7ada0

// @f4 0x140c7ade0
// <lambda_d9a4ba23f2703bed64744d79e29ed3b0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7adf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d9a4ba23(ManagedObject* const& object)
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
}   // namespace f4m_140c7adf0

// @f4 0x140c7ae60
// <lambda_3aaa7fdf03fa6e62987c7f784bb244de>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7ae70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3aaa7fdf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7ae70

// @f4 0x140c7ae80
// <lambda_3aaa7fdf03fa6e62987c7f784bb244de>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7ae90 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_3aaa7fdf(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7ae90

// @f4 0x140c7aed0
// <lambda_264cb8b7ee16701d1fc2b32025aeb0e2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7aee0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7aee0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7aee0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7aee0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c7aee0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_264cb8b7_op_call(void* context, Entry140c7aee0** item)
{
    EntryManager140c7aee0* manager = DAT_1458cd0a0;
    Entry140c7aee0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7aee0

// @f4 0x140c7b070
// ReanimateEffect::ReanimateEffect   reanimateeffect.cpp:60
namespace f4m_140c7b080 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x98];
	unsigned char ua0;
	unsigned char ua1;
};

extern void* DAT_142d31408[];
void CommandEffect_ctor();

Object* ReanimateEffect_ctor(Object* apThis, void*, void*, void*, unsigned char auiArg4)
{
	CommandEffect_ctor();
	apThis->pVtable = DAT_142d31408;
	apThis->ua0 = 1;
	apThis->ua1 = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}
}   // namespace f4m_140c7b080

// @f4 0x140c7b0c0
// ReanimateEffect::`scalar deleting destructor'
namespace f4m_140c7b0d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ReanimateEffect;

void CommandEffect_dtor(ReanimateEffect* object);  // ReanimateEffect's destructor

// src: RTTI (slot 0 of ReanimateEffect's vtable, .?AVReanimateEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReanimateEffect* object, unsigned int flags)
{
    CommandEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7b0d0

// @f4 0x140c7b120
// ReanimateEffect::CheckTarget   reanimateeffect.cpp:83
namespace f4m_140c7b130 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char MagicUtilities_CanBeReanimated(unsigned __int64);
unsigned short Actor_GetLevel(unsigned __int64);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, Object*);

unsigned char ReanimateEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	unsigned char r1 = MagicUtilities_CanBeReanimated(r0);
	if ((unsigned char)r1)
	{
	unsigned short r2 = Actor_GetLevel(r0);
	unsigned char r3 = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c7b130

// @f4 0x140c7b180
// ReanimateEffect::Finish   reanimateeffect.cpp:187
namespace f4m_140c7b190 {
// ReanimateEffect::Finish  // src: PC_PDB_2019 0x140c7b190

struct Actor;
struct AIProcess;

// The reference-count base carried by handle objects.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void Destroy() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

// The parts of an actor's vtable used here: the death check sits at +0x600.
struct ActorVtbl
{
    char pad000[0x600];
    bool (*IsDead)(Actor* apActor, bool abKilledByScript);
};

// The actor fields touched by this function.  // src: CommonLibF4
struct Actor
{
    ActorVtbl* vtable;           // +0x000
    char pad008[0x18];           // +0x008
    NiRefObject handleRefObject; // +0x020
    char pad030[0x104];          // +0x030
    unsigned int stateFlags;     // +0x134
    char pad138[0x1C8];          // +0x138
    AIProcess* pCurrentProcess;  // +0x300
    char pad308[0x7C];           // +0x308
    unsigned int hMyKiller;      // +0x384
    char pad388[0xB4];           // +0x388
    unsigned int flags;          // +0x43C
};

// The object pointer a handle resolves to.  // src: PDB 1.10.155
struct NiPointerActor
{
    Actor* m_pObject;
};

// How an actor is laid out for an instant ragdoll.  // src: PDB 1.10.155
struct RagdollInstantData
{
    void* pTarget;                           // +0x0
    bool bChangeMotionOnAttachments;         // +0x8
    bool bSetUnlockedBoneConstraintsEnabled; // +0x9
    bool bWarnOnFailure;                     // +0xA
};

// The active-effect fields used here.  // src: PDB 1.10.155
struct ReanimateEffect
{
    char pad000[0x84];           // +0x000
    unsigned int uiFlags;        // +0x084
    char pad088[0x10];           // +0x088
    unsigned int hCommandedActor; // +0x098
    char pad09C[0x4];            // +0x09C
    bool bGettingUp;             // +0x0A0
    bool bPermanent;             // +0x0A1

    void Finish();
};

// The data handler singleton; only its clearing flag is read.  // src: PDB 1.10.155
struct TESDataHandler
{
    char pad000[0x100D];
    bool bClearingData;
};

extern "C"
{
    extern TESDataHandler* DAT_1458cf080;
    void BSPointerHandleManagerInterface_GetSmartPointer(unsigned int* apHandle, Actor** appObject);
    void CommandEffect_Finish(ReanimateEffect* pEffect);
    void Actor_RagdollInstant(Actor* apActor, RagdollInstantData* apData);
    void Actor_Kill(Actor* apActor, Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    void AIProcess_InvalidateReanimateData(AIProcess* pProcess);
}

void ReanimateEffect::Finish()
{
    if (bPermanent)
        return;
    if (DAT_1458cf080->bClearingData)
        return;

    Actor* pPrevAttacker = nullptr;
    unsigned int commandedHandle = hCommandedActor;
    NiPointerActor commandedActor;
    commandedActor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&commandedHandle, &commandedActor.m_pObject);
    Actor* pObject = commandedActor.m_pObject;

    if (pObject != nullptr)
    {
        bool bForceKill = (uiFlags & 0x80000000u) != 0;
        if (bForceKill || pObject->vtable->IsDead(pObject, false))
        {
            if (bGettingUp)
            {
                if (pObject->pCurrentProcess != nullptr)
                    AIProcess_InvalidateReanimateData(pObject->pCurrentProcess);
                RagdollInstantData data;
                data.pTarget = nullptr;
                data.bSetUnlockedBoneConstraintsEnabled = true;
                data.bWarnOnFailure = true;
                data.bChangeMotionOnAttachments = true;
                Actor_RagdollInstant(pObject, &data);
            }
        }
        else
        {
            bool bHasKiller = (pObject->flags & 0x80000u) != 0;
            if (bHasKiller)
            {
                unsigned int killerHandle = pObject->hMyKiller;
                NiPointerActor prevAttacker;
                prevAttacker.m_pObject = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer(&killerHandle, &prevAttacker.m_pObject);
                pPrevAttacker = prevAttacker.m_pObject;
                if (pPrevAttacker != nullptr)
                {
                    NiRefObject* pRef = &pPrevAttacker->handleRefObject;
                    if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                        pRef->DeleteThis();
                    pObject = commandedActor.m_pObject;
                }
            }
            Actor_Kill(pObject, pPrevAttacker, 0.0f, true, false);
        }
        pObject->stateFlags &= 0xfffffffeu;
    }

    CommandEffect_Finish(this);

    if (pObject != nullptr)
    {
        NiRefObject* pRef = &pObject->handleRefObject;
        if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace f4m_140c7b190

// @f4 0x140c7b300
// ReanimateEffect::Instantiate   reanimateeffect.cpp:97
namespace f4m_140c7b310 {
// src: PC_PDB_2019 0x140c7b310 (ReanimateEffect::Instantiate, Game/Magic/ReanimateEffect.cpp)

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (ActiveEffect, reduced)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory);
};

// src: PC_PDB_2019 (CommandEffect, 160 bytes)
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();

    char unk008[0xa0 - 0x8];
};

// src: PC_PDB_2019 (ReanimateEffect, 168 bytes)
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(false)
    {
    }
    virtual ~ReanimateEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    bool bGettingUp;  // a0
    bool bPermanent;  // a1
};

ActiveEffect* ReanimateEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextScope scope(0x5c);
    return new ReanimateEffect(apCaster, apSpell, apEffect);
}
}   // namespace f4m_140c7b310

// @f4 0x140c7b3d0
// ReanimateEffect::InstantiatePermanent   reanimateeffect.cpp:109
namespace f4m_140c7b3e0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140c7b3e0
{
    explicit ScopedMemoryContext_140c7b3e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140c7b3e0() throw() { etMemContextS = saved; }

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
class CommandEffect : public ActiveEffect
{
public:
    CommandEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    char pad98[0xa0 - 0x98];
};

// src: RTTI.
class ReanimateEffect : public CommandEffect
{
public:
    ReanimateEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw()
        : CommandEffect(apCaster, apSpell, apEffect), bGettingUp(true), bPermanent(true) {}
    static ActiveEffect* InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    bool bGettingUp;        // 0xa0
    bool bPermanent;        // 0xa1
};

// src: PC_PDB_2019 0x140c7b3e0
ActiveEffect* ReanimateEffect::InstantiatePermanent(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140c7b3e0 scope(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa8, 0, false);
    return memory ? new (memory) ReanimateEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140c7b3e0

// @f4 0x140c7b4a0
// ReanimateEffect::LoadGame   reanimateeffect.cpp:127
namespace f4m_140c7b4b0 {
// Loads the effect: reads the byte at +0xA0, then loads as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer)
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);   // reads data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void CommandEffect_LoadGame(BGSLoadFormBuffer* buffer);   // the command effect's own LoadGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void ReanimateEffect_LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

void ReanimateEffect::ReanimateEffect_LoadGame(BGSLoadFormBuffer* buffer)
{
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unknown0A0, 1, 1);
    CommandEffect::CommandEffect_LoadGame(buffer);
}
}   // namespace f4m_140c7b4b0

// @f4 0x140c7b500
// ReanimateEffect::SaveGame   reanimateeffect.cpp:118
namespace f4m_140c7b510 {
// Saves the effect: the byte at +0xA0, then as any command effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
};

// src: RTTI (CommandEffect)
class CommandEffect : public ActiveEffect
{
public:
    void CommandEffect_SaveGame(BGSSaveFormBuffer* buffer);   // the command effect's own SaveGame
};

// src: RTTI (ReanimateEffect); the byte is named by its offset
class ReanimateEffect : public CommandEffect
{
public:
    void ReanimateEffect_SaveGame(BGSSaveFormBuffer* buffer);   // SaveGame

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

void ReanimateEffect::ReanimateEffect_SaveGame(BGSSaveFormBuffer* buffer)
{
    buffer->Write(unknown0A0);
    CommandEffect::CommandEffect_SaveGame(buffer);
}
}   // namespace f4m_140c7b510

// @f4 0x140c7b5a0
// ReanimateEffect::ShouldDispelOnDeath   reanimateeffect.cpp:135
namespace f4m_140c7b5b0 {
// Whether the effect is dispelled when its target dies: not while the byte at +0xA0 is set, otherwise as any active effect.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    bool ActiveEffect_ShouldDispelOnDeath() const;   // the active effect's own test

};

// src: RTTI (ReanimateEffect)
class ReanimateEffect : public ActiveEffect
{
public:
    bool ReanimateEffect_ShouldDispelOnDeath() const;

    unsigned char unknown008[0x98];
    bool unknown0A0;   // 0A0
};

bool ReanimateEffect::ReanimateEffect_ShouldDispelOnDeath() const
{
    return !unknown0A0 && ActiveEffect::ActiveEffect_ShouldDispelOnDeath();
}
}   // namespace f4m_140c7b5b0

// @f4 0x142a97b40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97b50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97b50

// @f4 0x142a97b50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a97b60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a97b60

// @f4 0x142a97b70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a97b80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a97b80

// @f4 0x142a97b90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a97ba0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a97ba0

// @f4 0x142a97bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a97bc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a97bc0

// @f4 0x142a97bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97be0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97be0

// @f4 0x142a97bf0
// `anonymous namespace'::`dynamic initializer for 'permanentReanimateRegistrar''   reanimateeffect.cpp:238
namespace f4m_142a97c00 {
extern unsigned char DAT_145a6ac45[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ReanimateEffect_CheckTarget();
void ReanimateEffect_InstantiatePermanent();

void init_permanentReanimateRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ac45, 47, ReanimateEffect_InstantiatePermanent, 0, ReanimateEffect_CheckTarget);
}
}   // namespace f4m_142a97c00

// @f4 0x142a97c20
// `anonymous namespace'::`dynamic initializer for 'reanimateRegistrar''   reanimateeffect.cpp:237
namespace f4m_142a97c30 {
extern unsigned char DAT_145a6ac44[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ReanimateEffect_CheckTarget();
void ReanimateEffect_Instantiate();

void init_reanimateRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ac44, 22, ReanimateEffect_Instantiate, 0, ReanimateEffect_CheckTarget);
}
}   // namespace f4m_142a97c30

// @f4 0x142a97c50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a97c60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ac64;
extern float DAT_145a6ac68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ac64 = fBS2HkScaleSC_f;
	DAT_145a6ac68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a97c60

// @f4 0x142a97c80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a97c90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ac54;
extern float DAT_145a6ac58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6ac54 = fHk2BSScaleSC;
	DAT_145a6ac58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a97c90

// @f4 0x142bd5c30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5c40 {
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
void DestroyNiPtrArray_142bd5c40() {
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
}   // namespace f4m_142bd5c40
