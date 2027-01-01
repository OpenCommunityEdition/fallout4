#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "shared/ai/packagedefs.h"

class Actor;
class ActorPackageLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class NiPoint3;
class TESObjectREFR;
class TESPackage;
template <int T, int U> class BSUntypedPointerHandle;

class PatrolActorPackageData : public ActorPackageData {
public:
    enum PATROL_STATE {
        PATROL_STATE_INIT,
        PATROL_STATE_ATTACH_TO_PATH,
        PATROL_STATE_TRAVELING_TO_NEXT_REF,
        PATROL_STATE_AT_REF,
        PATROL_STATE_DEBUG_ACTOR_DELETED,
        PATROL_STATE_DEBUG_DESTRUCTED,
        NUM_PATROL_STATES,
    };
    PatrolActorPackageData();
    virtual ~PatrolActorPackageData();
    bool Init(Actor * apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInitialRef, bool abRepeatable, bool abStartAtNearestPoint, bool abWaitForOccupiedPoints);
    bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
    bool QHasPatrolPoints() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(const unsigned int auiNumberToLookAheadC, const bool abAllowLoopC);
    virtual PTYPE GetPackageType() { return PTYPE_PATROL; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer * apActorPackageLoadGameBuffer);
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetInitialReferenceForSetup(Actor * apActor, TESPackage * apPack);
protected:
    bool BuildReferenceArray(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCurrentReference, bool abRepeatable);
    void ClearReservedPatrolRef();
    bool SetCurrentReference(unsigned int aiRefIndex, bool abWaitForOccupiedPoints);
    void StartAtNearestPoint(const NiPoint3 & aActorPos, bool abRepeatable, bool abWaitForOccupiedPoints);
    PatrolActorPackageData::PATROL_STATE eState;  // 0x8
    float fCurrentTimeAtReference;  // 0xc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> References;  // 0x18
    unsigned int iLoopAroundIndex;  // 0x30
    bool bCircularArray;  // 0x34
    bool bPatrolDirection;  // 0x35
    unsigned int iCurrentReference;  // 0x38
};
