#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x142a69710
// `dynamic initializer for 'RegisterBGSAssualtActorEvent''   bgscombatevents.cpp:38
namespace f4m_142a69720 {
extern const char DAT_142d03064[];  // "ASSU"
extern const char DAT_142d03070[];  // "Assualt Actor Event"
extern unsigned int BGSAssualtActorEvent_uiIndex;
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern "C" __declspec(thread) int etMemContextS;

void BGSAssualtActorEvent_CreateMembers(); // BGSAssualtActorEvent::CreateMembers  // src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance(); // BSTSingletonImplicit<BGSStoryEventManager>::QInstance  // src: PDB 1.10.155
unsigned int BGSStoryEventManager_RegisterEvent(void* manager, const char* eventName, const char* eventCode, void* memberArray, bool flag); // BGSStoryEventManager::RegisterEvent  // src: PDB 1.10.155

// dynamic initializer for 'RegisterBGSAssualtActorEvent'  // src: PDB 1.10.155
unsigned int init_RegisterBGSAssualtActorEvent()
{
    int savedGuard = etMemContextS;
    etMemContextS = 108;

    BGSAssualtActorEvent_CreateMembers();
    void* manager = BSTSingletonImplicit_QInstance();
    unsigned int result = BGSStoryEventManager_RegisterEvent(manager, DAT_142d03070, DAT_142d03064, BGSAssualtActorEvent_MemberArray, false);

    etMemContextS = savedGuard;
    BGSAssualtActorEvent_uiIndex = result;
    return result;
}
}   // namespace f4m_142a69720

// @f4 0x142a69780
// `dynamic initializer for 'RegisterBGSKillActorEvent''   bgscombatevents.cpp:17
namespace f4m_142a69790 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSKillActorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSKillActorEvent_uiIndex;

void BGSKillActorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Kill Actor Event", id "KILL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterKillActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Kill Actor Event", "KILL", BGSKillActorEvent_MemberArray, false);
}
}   // namespace f4m_142a69790

// @f4 0x142a697f0
// `dynamic initializer for 'RegisterBGSTriggerMineExplosionEvent''   bgscombatevents.cpp:55
namespace f4m_142a69800 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTriggerMineExplosionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

void BGSTriggerMineExplosionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trigger Mine Explosion Event", id "TMEE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTriggerMineExplosionEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Trigger Mine Explosion Event", "TMEE", BGSTriggerMineExplosionEvent_MemberArray, false);
}
}   // namespace f4m_142a69800
