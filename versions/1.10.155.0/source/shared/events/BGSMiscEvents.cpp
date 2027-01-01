#include "bscore/bstarray.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSChangeLocationEvent::MemberArray;

BGSChangeLocationEvent::BGSChangeLocationEvent(TESObjectREFR *apActor, BGSLocation *apOldLocation, BGSLocation *apNewLocation) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    pOldLocation = apOldLocation;
    pNewLocation = apNewLocation;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSClearLocationEvent::MemberArray;

BGSClearLocationEvent::BGSClearLocationEvent(BGSLocation *apLocation) : pLocation(apLocation) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSScriptEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSDialogueEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSHelloEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSFavorEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSAddToPlayerInventoryEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSRemoveFromPlayerEvent::MemberArray;

BGSRemoveFromPlayerEvent::BGSRemoveFromPlayerEvent(TESObjectREFR *apOwner, TESObjectREFR *apItemRef, BGSLocation *apLocation,
    TESForm *apBaseObject, REMOVE_TYPE aeRemoveType, unsigned int auiVal) {
    pLocation = apLocation;
    unsigned int handle;
    if (apOwner && !apOwner->QRefCount()) {
        handle = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> resolved = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apOwner);
        handle = resolved;
    }
    hOwnerRef = handle;
    if (apItemRef && !apItemRef->QRefCount()) {
        handle = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apItemRef);
        handle = hRef;
    }
    hItemRef = handle;
    pItemBase = apBaseObject;
    eRemovetype = aeRemoveType;
    uiItemValue = auiVal;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSCraftItemEvent::MemberArray;

BGSCraftItemEvent::BGSCraftItemEvent(TESObjectREFR *apBench, BGSLocation *apLocation, TESForm *apBaseObject) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apBench);
    hBench = hRef;
    pLocation = apLocation;
    pCreatedItemBase = apBaseObject;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSPickLockEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSInfectionEvent::MemberArray;

BGSInfectionEvent::BGSInfectionEvent(TESObjectREFR *apActor, TESForm *apInfection) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hTransmittingActor = hRef;
    pInfection = apInfection;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSCureEvent::MemberArray;

BGSCureEvent::BGSCureEvent(TESForm *apInfection) : pInfection(apInfection) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSNewVoicePowerEvent::MemberArray;

BGSNewVoicePowerEvent::BGSNewVoicePowerEvent(TESObjectREFR *apActor, TESForm *apVoicePower) {
    hActor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    pVoicePower = apVoicePower;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSDiscoverDeadBodyEvent::MemberArray;

BGSDiscoverDeadBodyEvent::BGSDiscoverDeadBodyEvent(TESObjectREFR *apActor, TESObjectREFR *apDeadActor, BGSLocation *apLocation) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    BSPointerHandle<TESObjectREFR> hOtherRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apDeadActor);
    hDeadActor = hOtherRef;
    pLocation = apLocation;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSIncreaseLevelEvent::MemberArray;

BGSIncreaseLevelEvent::BGSIncreaseLevelEvent(unsigned int aiLevel) : iLevel(aiLevel) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSRelationshipChangeRankEvent::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSIntimidateNPCEvent::MemberArray;

BGSIntimidateNPCEvent::BGSIntimidateNPCEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSBribeNPCEvent::MemberArray;

BGSBribeNPCEvent::BGSBribeNPCEvent(TESObjectREFR *apActor, unsigned int aiGoldAmount) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> handle = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
        hActor = handle;
    }
    iGoldAmount = aiGoldAmount;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSFlatterNPCEvent::MemberArray;

BGSFlatterNPCEvent::BGSFlatterNPCEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSPlayerGetsFavorEvent::MemberArray;

BGSPlayerGetsFavorEvent::BGSPlayerGetsFavorEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSPayFine::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSJailEvent::MemberArray;

BGSJailEvent::BGSJailEvent(TESObjectREFR *apGuard, unsigned int aiCrimegold, TESForm *apCrimeGroup, BGSLocation *apLocation) {
    hGuard = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apGuard);
    iCrimeGold = aiCrimegold;
    pLocation = apLocation;
    pCrimeGroup = apCrimeGroup;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSServedTime::MemberArray;

BGSServedTime::BGSServedTime(unsigned int aiCrimegold, TESForm *apCrimeGroup, BGSLocation *apLocation, unsigned int aiDaysinJail) {
    iCrimeGold = aiCrimegold;
    pCrimeGroup = apCrimeGroup;
    iDaysInJail = aiDaysinJail;
    pLocation = apLocation;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSEscapeJailEvent::MemberArray;

BGSEscapeJailEvent::BGSEscapeJailEvent(BGSLocation *apLocation, TESForm *apCrimeGroup) : pLocation(apLocation), pCrimeGroup(apCrimeGroup) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSTrespassEvent::MemberArray;

BGSTrespassEvent::BGSTrespassEvent(TESObjectREFR *apVictim, TESObjectREFR *apTrespasser, BGSLocation *apLocation, bool abCrime) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hVictim = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTrespasser);
    hTrespasser = hRef;
    pLocation = apLocation;
    bCrime = abCrime;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSCrimeGoldEvent::MemberArray;

BGSCrimeGoldEvent::BGSCrimeGoldEvent(TESObjectREFR *apVictim, TESObjectREFR *apCriminal, TESForm *apFaction, unsigned int aiValue,
    unsigned int aiCrimeType) {
    hVictim = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hCriminal = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCriminal);
    pFaction = apFaction;
    iGoldAmount = aiValue;
    iCrimeType = aiCrimeType;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSArrestEvent::MemberArray;

BGSArrestEvent::BGSArrestEvent(TESObjectREFR *apArrestingGuard, TESObjectREFR *apCriminal, BGSLocation *apLocation,
    unsigned int aiCrimeType) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apArrestingGuard);
    hArrestingGuard = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCriminal);
    hCriminal = hRef;
    pLocation = apLocation;
    iCrimeType = aiCrimeType;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSCastMagicEvent::MemberArray;

BGSCastMagicEvent::BGSCastMagicEvent(TESObjectREFR *apCastingActor, TESObjectREFR *apTarget, BGSLocation *apLocation, TESForm *apSpell) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCastingActor);
    hCastingActor = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTarget);
    hSpellTarget = hRef;
    pLocation = apLocation;
    pSpell = apSpell;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSOnActorAttachEvent::MemberArray;

BGSOnActorAttachEvent::BGSOnActorAttachEvent(BGSLocation *apLocation, TESObjectREFR *apRef) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
    hActor = hRef;
    pLocation = apLocation;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSLocationLoadedStoryEvent::MemberArray;

BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent(BGSLocation *apLocation) : pLocation(apLocation) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSStartQuestEvent::MemberArray;

BGSStartQuestEvent::BGSStartQuestEvent(TESForm *apQuest) : pQuest(apQuest) {}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSAttractionObject::MemberArray;

BGSAttractionObject::BGSAttractionObject(TESObjectREFR *apActor, TESObjectREFR *apObject, BGSLocation *apLocation,
    unsigned int aiCommanded) {
    hActor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hObject = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apObject);
    pLocation = apLocation;
    iCommanded = aiCommanded;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSIronSights::MemberArray;

BGSIronSights::BGSIronSights(TESObjectREFR *apActor, TESObjectWEAP *apWeapon) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    pWeapon = apWeapon;
}

BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSHackTerminal::MemberArray;
BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> BGSPickPocket::MemberArray;
