#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/events/bgsstoryeventmember.h"
#include "shared/sharedenums.h"

class BGSKeyword;
class BGSLocation;
class TESForm;
class TESObjectREFR;
class TESObjectWEAP;
template <int T, int U> class BSUntypedPointerHandle;

class BGSChangeLocationEvent {
public:
    BGSChangeLocationEvent(TESObjectREFR * apActor, BGSLocation * apOldLocation, BGSLocation * apNewLocation);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Old Location", "L1");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "New Location", "L2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    BGSLocation * pOldLocation;  // 0x8
    BGSLocation * pNewLocation;  // 0x10
};

class BGSClearLocationEvent {
public:
    BGSClearLocationEvent(BGSLocation * apLocation);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
};

class BGSScriptEvent {
public:
    BGSScriptEvent(BGSKeyword * apKeyword, BGSLocation * apLocation, TESObjectREFR * apRef1, TESObjectREFR * apRef2, unsigned int auiValue1, unsigned int auiValue2);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::KEYWORD, "Keyword", "K1");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::REF, "Ref 1", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Ref 2", "R2");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Value 1", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Value 2", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSKeyword * pKeyword;  // 0x0
    BGSLocation * pLocation;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef1;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef2;  // 0x14
    unsigned int uiValue1;  // 0x18
    unsigned int uiValue2;  // 0x1c
};

class BGSDialogueEvent {
public:
    BGSDialogueEvent(BGSLocation * apLocation, TESObjectREFR * apRef1, TESObjectREFR * apRef2);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor 1", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor 2", "R2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2;  // 0xc
};

class BGSHelloEvent {
public:
    BGSHelloEvent(BGSLocation * apLocation, TESObjectREFR * apRef1, TESObjectREFR * apRef2);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor 1", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor 2", "R2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2;  // 0xc
};

class BGSFavorEvent {
public:
    BGSFavorEvent(BGSLocation * apLocation, TESObjectREFR * apRef1);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor ", "R1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRequestingFavor;  // 0x8
};

class BGSAddToPlayerInventoryEvent {
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR * apOwner, BGSLocation * apLocation, TESObjectREFR * apContainer, TESForm * apBaseObject, AQUIRE_TYPE aeAquireType, unsigned int auiVal);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "OwnerRef", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "OriginalContainer", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "ObjectForm", "F1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "AquireType", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "ItemValue", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;  // 0x4
    BGSLocation * pLocation;  // 0x8
    TESForm * pItemBase;  // 0x10
    AQUIRE_TYPE eAquiretype;  // 0x18
    unsigned int uiItemValue;  // 0x1c
};

class BGSRemoveFromPlayerEvent {
public:
    BGSRemoveFromPlayerEvent(TESObjectREFR * apOwner, TESObjectREFR * apItemRef, BGSLocation * apLocation, TESForm * apBaseObject, REMOVE_TYPE aeRemoveType, unsigned int auiVal);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "OwnerRef", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "ItemRef", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "ObjectForm", "F1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "RemoveType", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "ItemValue", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hItemRef;  // 0x4
    BGSLocation * pLocation;  // 0x8
    TESForm * pItemBase;  // 0x10
    REMOVE_TYPE eRemovetype;  // 0x18
    unsigned int uiItemValue;  // 0x1c
};

class BGSCraftItemEvent {
public:
    BGSCraftItemEvent(TESObjectREFR * apBench, BGSLocation * apLocation, TESForm * apBaseObject);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Workbench", "R1");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "BenchLocation", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "CreatedObject", "O1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hBench;  // 0x0
    BGSLocation * pLocation;  // 0x8
    TESForm * pCreatedItemBase;  // 0x10
};

class BGSPickLockEvent {
public:
    BGSPickLockEvent(TESObjectREFR * apActor, TESObjectREFR * apLockRef, bool abIsCrime);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Lock Object", "R2");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Is Crime", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLockObject;  // 0x4
    unsigned int IsCrime;  // 0x8
};

class BGSInfectionEvent {
public:
    BGSInfectionEvent(TESObjectREFR * apActor, TESForm * apInfection);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Transmitting Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::FORM, "Infection", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTransmittingActor;  // 0x0
    TESForm * pInfection;  // 0x8
};

class BGSCureEvent {
public:
    BGSCureEvent(TESForm * apInfection);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::FORM, "Infection", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    TESForm * pInfection;  // 0x0
};

class BGSNewVoicePowerEvent {
public:
    BGSNewVoicePowerEvent(TESObjectREFR * apActor, TESForm * apVoicePower);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::FORM, "Voice Power", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    TESForm * pVoicePower;  // 0x8
};

class BGSDiscoverDeadBodyEvent {
public:
    BGSDiscoverDeadBodyEvent(TESObjectREFR * apActor, TESObjectREFR * apDeadActor, BGSLocation * apLocation);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Dead Actor", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDeadActor;  // 0x4
    BGSLocation * pLocation;  // 0x8
};

class BGSIncreaseLevelEvent {
public:
    BGSIncreaseLevelEvent(unsigned int aiLevel);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::VALUE, "New Level", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    unsigned int iLevel;  // 0x0
};

class BGSRelationshipChangeRankEvent {
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR * apActor1, TESObjectREFR * apActor2, unsigned int aiOld, unsigned int aiNew);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "NPC 1", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "NPC 2", "R2");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Old Relationship", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "New Relationship", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2;  // 0x4
    unsigned int iOld;  // 0x8
    unsigned int iNew;  // 0xc
};

class BGSIntimidateNPCEvent {
public:
    BGSIntimidateNPCEvent(TESObjectREFR * apActor);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
};

class BGSBribeNPCEvent {
public:
    BGSBribeNPCEvent(TESObjectREFR * apActor, unsigned int aiGoldAmount);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Gold Value", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    unsigned int iGoldAmount;  // 0x4
};

class BGSFlatterNPCEvent {
public:
    BGSFlatterNPCEvent(TESObjectREFR * apActor);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
};

class BGSPlayerGetsFavorEvent {
public:
    BGSPlayerGetsFavorEvent(TESObjectREFR * apActor);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor", "R1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
};

class BGSPayFine {
public:
    BGSPayFine(TESObjectREFR * apCriminal, TESObjectREFR * apGuard, TESForm * apCrimeGroup, unsigned int aiCrimegold);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "hCriminal", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "hGuard", "R2");
        MemberArray.Add(BGSStoryEventMember::FORM, "pCrimeGroup", "F1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime Gold", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCriminal;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGuard;  // 0x4
    TESForm * pCrimeGroup;  // 0x8
    unsigned int iCrimeGoldPaid;  // 0x10
};

class BGSJailEvent {
public:
    BGSJailEvent(TESObjectREFR * apGuard, unsigned int aiCrimegold, TESForm * apCrimeGroup, BGSLocation * apLocation);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "hGuard", "R1");
        MemberArray.Add(BGSStoryEventMember::FORM, "pCrimeGroup", "F1");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime Gold", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGuard;  // 0x0
    TESForm * pCrimeGroup;  // 0x8
    BGSLocation * pLocation;  // 0x10
    unsigned int iCrimeGold;  // 0x18
};

class BGSServedTime {
public:
    BGSServedTime(unsigned int aiCrimegold, TESForm * apCrimeGroup, BGSLocation * apLocation, unsigned int aiDaysinJail);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "pCrimeGroup", "F1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime Gold", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Days Jail", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    TESForm * pCrimeGroup;  // 0x8
    unsigned int iCrimeGold;  // 0x10
    unsigned int iDaysInJail;  // 0x14
};

class BGSEscapeJailEvent {
public:
    BGSEscapeJailEvent(BGSLocation * apLocation, TESForm * apCrimeGroup);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "pCrimeGroup", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    TESForm * pCrimeGroup;  // 0x8
};

class BGSTrespassEvent {
public:
    BGSTrespassEvent(TESObjectREFR * apVictim, TESObjectREFR * apTrespasser, BGSLocation * apLocation, bool abCrime);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Victim", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Trespasser", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrespasser;  // 0x4
    BGSLocation * pLocation;  // 0x8
    bool bCrime;  // 0x10
};

class BGSCrimeGoldEvent {
public:
    BGSCrimeGoldEvent(TESObjectREFR * apVictim, TESObjectREFR * apCriminal, TESForm * apFaction, unsigned int aiValue, unsigned int aiCrimeType);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Victim", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Criminal", "R2");
        MemberArray.Add(BGSStoryEventMember::FORM, "CrimeFaction", "F1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "GoldValue", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "iCrimeType", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCriminal;  // 0x4
    TESForm * pFaction;  // 0x8
    unsigned int iGoldAmount;  // 0x10
    unsigned int iCrimeType;  // 0x14
};

class BGSArrestEvent {
public:
    BGSArrestEvent(TESObjectREFR * apArrestingGuard, TESObjectREFR * apCriminal, BGSLocation * apLocation, unsigned int aiCrimeType);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "ArestingGuard", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Criminal", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "iCrimeType", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArrestingGuard;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCriminal;  // 0x4
    BGSLocation * pLocation;  // 0x8
    unsigned int iCrimeType;  // 0x10
};

class BGSCastMagicEvent {
public:
    BGSCastMagicEvent(TESObjectREFR * apCastingActor, TESObjectREFR * apTarget, BGSLocation * apLocation, TESForm * apSpell);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "CastingActor", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "SpellTarget", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::FORM, "SpellForm", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCastingActor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpellTarget;  // 0x4
    BGSLocation * pLocation;  // 0x8
    TESForm * pSpell;  // 0x10
};

class BGSStartQuestEvent {
public:
    BGSStartQuestEvent(TESForm * apQuest);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::FORM, "Quest", "Q1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    TESForm * pQuest;  // 0x0
};

class BGSLocationLoadedStoryEvent {
public:
    BGSLocationLoadedStoryEvent(BGSLocation * apLocation);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
};

class BGSOnActorAttachEvent {
public:
    BGSOnActorAttachEvent(BGSLocation * apLocation, TESObjectREFR * apRef);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::REF, "Actor ", "R1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BGSLocation * pLocation;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x8
};

class BGSAttractionObject {
public:
    BGSAttractionObject(TESObjectREFR * apActor, TESObjectREFR * apObject, BGSLocation * apLocation, unsigned int aiCommanded);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "ActorSeesObject", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Object", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "iCommanded", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObject;  // 0x4
    BGSLocation * pLocation;  // 0x8
    unsigned int iCommanded;  // 0x10
};

class BGSIronSights {
public:
    BGSIronSights(TESObjectREFR * apActor, TESObjectWEAP * apWeapon);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Actor in IronSights", "R1");
        MemberArray.Add(BGSStoryEventMember::FORM, "Weapon Aimed", "F1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    TESObjectWEAP * pWeapon;  // 0x8
};

class BGSHackTerminal {
public:
    BGSHackTerminal(TESObjectREFR * apComputer, unsigned int aiSuccess);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Computer", "R1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Success", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hComputer;  // 0x0
    unsigned int iSuccess;  // 0x4
};

class BGSPickPocket {
public:
    BGSPickPocket(TESObjectREFR * apTarget, unsigned int aiSuccess);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Target", "R1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Success", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x0
    unsigned int iSuccess;  // 0x4
};
