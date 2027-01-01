#include "bscore/bstarray.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSKillActorEvent::MemberArray;

BGSKillActorEvent::BGSKillActorEvent(TESObjectREFR *apVictim, TESObjectREFR *apKiller, BGSLocation *apLocation,
    unsigned int aiCrimeStatus, int aiRelationshipRank) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hVictim = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apKiller);
    hKiller = hRef;
    pLocation = apLocation;
    iCrimeStatus = aiCrimeStatus;
    iRelationshipRanktoKillerBeforeDeath = aiRelationshipRank;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSAssualtActorEvent::MemberArray;

BGSAssualtActorEvent::BGSAssualtActorEvent(TESObjectREFR *apVictim, TESObjectREFR *apAttacker, BGSLocation *apLocation, bool abCrime) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hVictim = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apAttacker);
    hAttacker = hRef;
    pLocation = apLocation;
    bCrime = abCrime;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSTriggerMineExplosionEvent::MemberArray;

BGSTriggerMineExplosionEvent::BGSTriggerMineExplosionEvent(TESObjectREFR *apActor, TESObjectREFR *apMine) {
    unsigned int handle;
    if (apActor && !apActor->QRefCount()) {
        handle = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> resolved = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
        handle = resolved;
    }
    hVictim = handle;
    if (apMine && !apMine->QRefCount()) {
        hMine = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apMine);
        hMine = hRef;
    }
}
