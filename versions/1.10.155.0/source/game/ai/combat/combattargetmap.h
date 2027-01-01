#pragma once
#include <math.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class BSTArrayHeapAllocator;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatTargetArc;
class CombatTargetLocation;
class CombatTargetLocationAngle;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;
class CombatTargetMap;
class CombatTargetReservation;
class NiPoint3;
struct BSFastNavmeshTriLocation;
struct CombatTargetLocationData;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class CombatTargetLocationAngle {
public:
    CombatTargetLocationAngle(float afAngle, float afWidth);
    CombatTargetLocationAngle() {}
    float QAngle() const { return fAngle; }
    float QWidth() const { return fWidth; }
    float QStart() const { return fStart; }
    float QEnd() const { return fEnd; }

    bool CheckAngle(float afAngle, float afAngleMult) const {
        return fabsf(GetAngleDelta(fAngle, afAngle)) < fWidth * afAngleMult * 0.5f;
    }

    bool CheckAngle(float arAngle) const { return fabsf(GetAngleDelta(fAngle, arAngle)) < fWidth * 0.5f; }

    bool CheckAngle(const CombatTargetLocationAngle &arAngle) const {
        return fWidth - fabsf(GetAngleDelta(fAngle, arAngle.fAngle)) * 2.0f > arAngle.fWidth;
    }

    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fAngle;  // 0x0
    float fWidth;  // 0x4
    float fStart;  // 0x8
    float fEnd;  // 0xc
};

class CombatTargetLocation : public CombatObject {
public:
    CombatTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOwner, const CombatTargetLocationAngle & arAngle, const NiPoint3 & arLocationOffset) :
        hOwner(ahOwner),
        uiTargetID(auiTargetID),
        Angle(arAngle),
        LocationOffset(arLocationOffset) {
    }
    CombatTargetLocation() {}
    virtual ~CombatTargetLocation();
    unsigned int QTargetID() const { return uiTargetID; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QOwner() const { return hOwner; }
    const NiPoint3 & QLocationOffset() const { return LocationOffset; }
    const CombatTargetLocationAngle & QAngle() const { return Angle; }
    bool CheckPoint(const NiPoint3 & arTargetLocation, const NiPoint3 & arPoint, float afAngleMult) const;
    bool CheckAngle(const NiPoint3 & arTargetLocation, const NiPoint3 & arPoint, float afAngleMult) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetLocation");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x10
    unsigned int uiTargetID;  // 0x14
    CombatTargetLocationAngle Angle;  // 0x18
    NiPoint3 LocationOffset;  // 0x28
};

struct CombatTargetLocationData {
    CombatTargetLocationData(unsigned int auiTriangleKey, float afAngle, float afWidth, const NiPoint3 & arLocation) :
        uiTriangleKey(auiTriangleKey),
        Angle(afAngle, afWidth),
        Location(arLocation) {
    }
    CombatTargetLocationData() {}
    unsigned int uiTriangleKey;  // 0x0
    CombatTargetLocationAngle Angle;  // 0x4
    NiPoint3 Location;  // 0x14
};

class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE {
        NONE,
        FAILED,
        FULL,
        SUCCESS,
    };
    CombatTargetLocationSearch(Actor * apAttacker, Actor * apTarget, float afDistance);
    CombatTargetLocationSearch() {}
    void Clear();
    bool FindGoal(const BSFastNavmeshTriLocation & arTriangleLocation, const CombatNavmeshSearch * apSearch);
    bool CalculateGoalLocations(const CombatNavmeshSearch * apSearch);
    void GetGoalLocation(NiPoint3 & arLocation) const;
    unsigned int QGoalLocationCount() const { return GoalLocationArray.QSize(); }
    const NiPoint3 &QGoalLocation(unsigned int auiIndex) const { return GoalLocationArray[auiIndex].Location; }
    const CombatTargetLocationAngle &QGoalAngle(unsigned int auiIndex) const { return GoalLocationArray[auiIndex].Angle; }
    CombatTargetLocationSearch::STATE QState() const { return eState; }
    float QDistance() const { return fDistance; }
    const NiPoint3 & QCenter() const { return TargetLocation; }
    unsigned int QTargetID() const { return uiTargetID; }
    bool ReserveGoalLocation(unsigned int auiIndex);
    void SetSearchResult(CombatTargetLocationSearchResult * apResult) { pTargetLocationSearchResult = apResult; }
    void ClearSearchResult();
    BSSpinLock & QResultLock() { return ResultLock; }
    static float CalculateActorSize(Actor * apActor);
    static float CalculateActorWidth(Actor * afActorSize, float afDistance);
    static float CalculateActorWidth(float afActorSize, float afDistance);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetLocationSearch");
        return uiclassType;
    }
protected:
    CombatTargetLocationSearchResult * pTargetLocationSearchResult;  // 0x10
    BSTArray<unsigned int, BSTArrayHeapAllocator> GoalTriangleKeyArray;  // 0x18
    BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;  // 0x30
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x48
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x4c
    unsigned int uiTargetID;  // 0x50
    NiPoint3 TargetLocation;  // 0x54
    float fDistance;  // 0x60
    float fActorSize;  // 0x64
    CombatTargetLocationSearch::STATE eState;  // 0x68
    unsigned int uiGoalLocationIndex;  // 0x6c
    BSSpinLock ResultLock;  // 0x70
};

class CombatTargetLocationSearchResult : public CombatObject {
public:
    CombatTargetLocationSearchResult(CombatTargetLocationSearch * apSearch);
    CombatTargetLocationSearchResult() {}
    virtual ~CombatTargetLocationSearchResult();
    bool GetResult(NiPointer<CombatTargetLocation> & arspTargetLocation);
    void SetResult(const NiPointer<CombatTargetLocation> &arspTargetLocation) { spTargetLocation = arspTargetLocation; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetLocationSearchResult");
        return uiclassType;
    }
protected:
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x10
    NiPointer<CombatTargetLocation> spTargetLocation;  // 0x18
};

class CombatTargetArc : public CombatTargetLocationAngle {
public:
    CombatTargetArc(CombatTargetLocation *afAngle, const CombatTargetLocationAngle &afWidth)
        : CombatTargetLocationAngle(afWidth), pTargetLocation(afAngle) {}
    CombatTargetArc(float afAngle, float afWidth) : CombatTargetLocationAngle(afAngle, afWidth), pTargetLocation(0) {}
    CombatTargetArc() {}
    CombatTargetLocation * QTargetLocation() const { return pTargetLocation; }
    bool QFree() const { return pTargetLocation == 0; }
protected:
    CombatTargetLocation * pTargetLocation;  // 0x10
};

class CombatTargetReservation {
public:
    CombatTargetReservation(unsigned int auiTargetID);
    bool FindTargetReservations(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle> & arAngleArray) const;
    bool CanReserveTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatTargetLocationAngle & arAngle) const;
    bool ReserveTarget(CombatTargetLocation * apTargetLocation);
    CombatTargetLocation * ReserveTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatTargetLocationAngle & arAngle, const NiPoint3 & arLocationOffset);
    bool UnreserveTarget(CombatTargetLocation * apTargetLocation);
    bool GetReservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle & arAngle) const;
    bool GetUnreservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afAngle, CombatTargetLocationAngle & arAngle) const;
    CombatTargetLocation * GetReservedTargetLocation(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
    template <class Functor> void ForEachArc(Functor &arFunctor) const { ArcArray.ForEach(arFunctor); }
protected:
    void ReserveArc(CombatTargetLocation * apTargetLocation, unsigned int auiArc);
    void ClearReservation(BSScrapArray<CombatTargetArc> & arArray, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    unsigned int uiTargetID;  // 0x0
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;  // 0x8
};

class CombatTargetMap : public BSTSingletonSDM<CombatTargetMap, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatTargetMap();
    ~CombatTargetMap();
    bool FindTargetReservations(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle> & arAngleArray) const;
    bool CanReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatTargetLocationAngle & arAngle) const;
    bool ReserveTarget(CombatTargetLocation * apTargetLocation);
    CombatTargetLocation * ReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatTargetLocationAngle & arAngle, const NiPoint3 & arLocationOffset);
    void UnreserveTarget(CombatTargetLocation * apTargetLocation);
    bool GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle & arAngle) const;
    bool GetUnreservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afAngle, CombatTargetLocationAngle & arAngle) const;
    CombatTargetLocation * GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
protected:
    BSTHashMap<unsigned int, CombatTargetReservation *, BSTDefaultScatterTable> ReservationMap;  // 0x8
    BSReadWriteLock Lock;  // 0x38
};

class CombatTargetMapUtilities {
public:
    static bool ReserveCurrentLocation(Actor * apActor, Actor * apTarget, NiPointer<CombatTargetLocation> & arspTargetLocation);
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    typedef CombatPathingGoalPolicyFindTargetLocation RepathPolicy;
    CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch * apTargetLocationSearch) :
        spTargetLocationSearch(apTargetLocationSearch) {
    }
    CombatPathingGoalPolicyFindTargetLocation() {}
    void Setup(CombatNavmeshSearch * apSearch);
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arGoalLocation);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindTargetLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x28
};
