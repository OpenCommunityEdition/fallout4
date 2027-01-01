#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSChangeLocationEvent::BGSChangeLocationEvent(TESObjectREFR *apActor, BGSLocation *apOldLocation, BGSLocation *apNewLocation) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    pOldLocation = apOldLocation;
    pNewLocation = apNewLocation;
}

BGSClearLocationEvent::BGSClearLocationEvent(BGSLocation *apLocation) : pLocation(apLocation) {}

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

BGSCraftItemEvent::BGSCraftItemEvent(TESObjectREFR *apBench, BGSLocation *apLocation, TESForm *apBaseObject) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apBench);
    hBench = hRef;
    pLocation = apLocation;
    pCreatedItemBase = apBaseObject;
}

BGSInfectionEvent::BGSInfectionEvent(TESObjectREFR *apActor, TESForm *apInfection) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hTransmittingActor = hRef;
    pInfection = apInfection;
}

BGSCureEvent::BGSCureEvent(TESForm *apInfection) : pInfection(apInfection) {}

BGSNewVoicePowerEvent::BGSNewVoicePowerEvent(TESObjectREFR *apActor, TESForm *apVoicePower) {
    hActor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    pVoicePower = apVoicePower;
}

BGSDiscoverDeadBodyEvent::BGSDiscoverDeadBodyEvent(TESObjectREFR *apActor, TESObjectREFR *apDeadActor, BGSLocation *apLocation) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    BSPointerHandle<TESObjectREFR> hOtherRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apDeadActor);
    hDeadActor = hOtherRef;
    pLocation = apLocation;
}

BGSIncreaseLevelEvent::BGSIncreaseLevelEvent(unsigned int aiLevel) : iLevel(aiLevel) {}

BGSIntimidateNPCEvent::BGSIntimidateNPCEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BGSBribeNPCEvent::BGSBribeNPCEvent(TESObjectREFR *apActor, unsigned int aiGoldAmount) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> handle = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
        hActor = handle;
    }
    iGoldAmount = aiGoldAmount;
}

BGSFlatterNPCEvent::BGSFlatterNPCEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BGSPlayerGetsFavorEvent::BGSPlayerGetsFavorEvent(TESObjectREFR *apActor) {
    if (apActor && !apActor->QRefCount()) {
        hActor = BSUntypedPointerHandle<>::hNull;
        return;
    }
    BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apActor);
    hActor = out;
}

BGSJailEvent::BGSJailEvent(TESObjectREFR *apGuard, unsigned int aiCrimegold, TESForm *apCrimeGroup, BGSLocation *apLocation) {
    hGuard = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apGuard);
    iCrimeGold = aiCrimegold;
    pLocation = apLocation;
    pCrimeGroup = apCrimeGroup;
}

BGSServedTime::BGSServedTime(unsigned int aiCrimegold, TESForm *apCrimeGroup, BGSLocation *apLocation, unsigned int aiDaysinJail) {
    iCrimeGold = aiCrimegold;
    pCrimeGroup = apCrimeGroup;
    iDaysInJail = aiDaysinJail;
    pLocation = apLocation;
}

BGSEscapeJailEvent::BGSEscapeJailEvent(BGSLocation *apLocation, TESForm *apCrimeGroup) : pLocation(apLocation), pCrimeGroup(apCrimeGroup) {}

BGSTrespassEvent::BGSTrespassEvent(TESObjectREFR *apVictim, TESObjectREFR *apTrespasser, BGSLocation *apLocation, bool abCrime) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hVictim = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTrespasser);
    hTrespasser = hRef;
    pLocation = apLocation;
    bCrime = abCrime;
}

BGSCrimeGoldEvent::BGSCrimeGoldEvent(TESObjectREFR *apVictim, TESObjectREFR *apCriminal, TESForm *apFaction, unsigned int aiValue,
    unsigned int aiCrimeType) {
    hVictim = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apVictim);
    hCriminal = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCriminal);
    pFaction = apFaction;
    iGoldAmount = aiValue;
    iCrimeType = aiCrimeType;
}

BGSArrestEvent::BGSArrestEvent(TESObjectREFR *apArrestingGuard, TESObjectREFR *apCriminal, BGSLocation *apLocation,
    unsigned int aiCrimeType) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apArrestingGuard);
    hArrestingGuard = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCriminal);
    hCriminal = hRef;
    pLocation = apLocation;
    iCrimeType = aiCrimeType;
}

BGSCastMagicEvent::BGSCastMagicEvent(TESObjectREFR *apCastingActor, TESObjectREFR *apTarget, BGSLocation *apLocation, TESForm *apSpell) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apCastingActor);
    hCastingActor = hRef;
    hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTarget);
    hSpellTarget = hRef;
    pLocation = apLocation;
    pSpell = apSpell;
}

BGSOnActorAttachEvent::BGSOnActorAttachEvent(BGSLocation *apLocation, TESObjectREFR *apRef) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
    hActor = hRef;
    pLocation = apLocation;
}

BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent(BGSLocation *apLocation) : pLocation(apLocation) {}

BGSStartQuestEvent::BGSStartQuestEvent(TESForm *apQuest) : pQuest(apQuest) {}

BGSAttractionObject::BGSAttractionObject(TESObjectREFR *apActor, TESObjectREFR *apObject, BGSLocation *apLocation,
    unsigned int aiCommanded) {
    hActor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hObject = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apObject);
    pLocation = apLocation;
    iCommanded = aiCommanded;
}

BGSIronSights::BGSIronSights(TESObjectREFR *apActor, TESObjectWEAP *apWeapon) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor);
    hActor = hRef;
    pWeapon = apWeapon;
}
