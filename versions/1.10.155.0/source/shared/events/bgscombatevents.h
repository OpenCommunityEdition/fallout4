#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/events/bgsstoryeventmember.h"

class BGSLocation;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class BGSKillActorEvent {
public:
    BGSKillActorEvent(TESObjectREFR * apVictim, TESObjectREFR * apKiller, BGSLocation * apLocation, unsigned int aiCrimeStatus, int aiRelationshipRank);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Victim", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Killer", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime Status", "V1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Relationship Rank to Killer Before Death", "V2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hKiller;  // 0x4
    BGSLocation * pLocation;  // 0x8
    unsigned int iCrimeStatus;  // 0x10
    int iRelationshipRanktoKillerBeforeDeath;  // 0x14
};

class BGSAssualtActorEvent {
public:
    BGSAssualtActorEvent(TESObjectREFR * apVictim, TESObjectREFR * apAttacker, BGSLocation * apLocation, bool abCrime);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Victim", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Attacker", "R2");
        MemberArray.Add(BGSStoryEventMember::LOCATION, "Location", "L1");
        MemberArray.Add(BGSStoryEventMember::VALUE, "Crime", "V1");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttacker;  // 0x4
    BGSLocation * pLocation;  // 0x8
    bool bCrime;  // 0x10
};

class BGSTriggerMineExplosionEvent {
public:
    BGSTriggerMineExplosionEvent(TESObjectREFR * apActor, TESObjectREFR * apMine);
    static unsigned int QIndex() { return uiIndex; }
protected:
    template <class T> friend class BGSStoryEventAutoRegister;

    static void CreateMembers() {
        MemberArray.Add(BGSStoryEventMember::REF, "Victim", "R1");
        MemberArray.Add(BGSStoryEventMember::REF, "Mine", "R2");
    }

    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMine;  // 0x4
};
