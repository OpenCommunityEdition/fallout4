#pragma once
#include "bsmain/bspointerhandle.h"

class BGSLocation;
class BGSStoryEventMember;
class BSTArrayHeapAllocator;
class TESObjectREFR;
template <class T, class U> class BSTArray;
template <int T, int U> class BSUntypedPointerHandle;

class BGSKillActorEvent {
public:
    BGSKillActorEvent(TESObjectREFR * apVictim, TESObjectREFR * apKiller, BGSLocation * apLocation, unsigned int aiCrimeStatus, int aiRelationshipRank);
    static unsigned int QIndex();
protected:
    static void CreateMembers();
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
    static unsigned int QIndex();
protected:
    static void CreateMembers();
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
    static unsigned int QIndex();
protected:
    static void CreateMembers();
    static unsigned int uiIndex;
    static BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> MemberArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMine;  // 0x4
};
