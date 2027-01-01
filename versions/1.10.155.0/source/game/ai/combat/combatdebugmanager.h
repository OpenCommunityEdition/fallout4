#pragma once
#include "bscore/bstsingleton.h"
#ifdef BETAVERSION
#include <limits.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handletypes.h"

class Actor;
class BSGeometryConstructor;
struct BSNavmeshEdgeHandle;
struct BSNavmeshTriHandle;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatAcquireSearchDebugData;
class CombatCoverSearchDebugData;
class CombatCoveredPathDebugData;
class CombatGroup;
class CombatMeleeAttackEvent;
class CombatMeleeDebugData;
class CombatPathingDebugData;
class CombatPathingSearchArea;
class CombatProjectileDebugData;
class CombatProjectileFiredEvent;
struct CombatToggleDebugCommand;
class NiAVObject;
class NiColorA;
class Projectile;
#endif
#ifdef BETAVERSION
#include "game/ai/combat/combatdefs.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatDebugManager.h"
#endif

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatDebugManager;
class TESObjectREFR;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

#ifdef BETAVERSION
template <class T>
class CombatDebugDataMap {
public:
    typedef NiPointer<T> DebugDataPtr;
    typedef BSTTuple<AITimeStamp, NiPointer<T> > DebugDataItem;
    typedef BSTArray<BSTTuple<AITimeStamp, NiPointer<T> >, BSTArrayHeapAllocator> DebugDataArray;
    typedef BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArray<BSTTuple<AITimeStamp, NiPointer<T> >, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> DebugDataMap;
    CombatDebugDataMap(unsigned int auiMaxCount, float afMaxTime)
        : uiActiveIndex(UINT_MAX), uiActiveSecondaryIndex(UINT_MAX), uiActiveTertiaryIndex(UINT_MAX), uiMaxCount(auiMaxCount), fMaxTime(afMaxTime) {}
    ~CombatDebugDataMap() { BSContainer::ClearHashMap(Map, false); }
    void AddDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPointer<T> &arspDebugData);
    void RemoveDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void UpdateDebugData() const;
    BSTArray<BSTTuple<AITimeStamp, NiPointer<T> >, BSTArrayHeapAllocator> *GetDebugDataArray(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    T *GetLastDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    unsigned int GetLastDebugDataIndex(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    T *GetActiveDebugData() const;

    // What is shown: the data of one actor, and of those one item, or the last when none is chosen.
    void SetActiveActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
        hActiveActor = ahActor;
        uiActiveIndex = UINT_MAX;
        uiActiveSecondaryIndex = UINT_MAX;
        uiActiveTertiaryIndex = UINT_MAX;
    }

    void SetActiveIndex(unsigned int auiIndex) {
        uiActiveIndex = auiIndex;
        uiActiveSecondaryIndex = UINT_MAX;
        uiActiveTertiaryIndex = UINT_MAX;
    }

    void SetActiveSecondaryIndex(unsigned int auiIndex) {
        uiActiveIndex = uiActiveIndex == UINT_MAX ? GetLastDebugDataIndex(hActiveActor) : uiActiveIndex;
        uiActiveSecondaryIndex = auiIndex;
        uiActiveTertiaryIndex = UINT_MAX;
    }

    void SetActiveTertiaryIndex(unsigned int auiIndex) {
        uiActiveIndex = uiActiveIndex == UINT_MAX ? GetLastDebugDataIndex(hActiveActor) : uiActiveIndex;
        uiActiveTertiaryIndex = auiIndex;
    }

    unsigned int QActiveIndex() const { return uiActiveIndex; }
    unsigned int QActiveSecondaryIndex() const { return uiActiveSecondaryIndex; }
    unsigned int QActiveTertiaryIndex() const { return uiActiveTertiaryIndex; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActiveActor() const { return hActiveActor; }
    BSReadWriteLock &QLock() const { return Lock; }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArray<BSTTuple<AITimeStamp, NiPointer<T> >, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> Map;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActiveActor;
    unsigned int uiActiveIndex;
    unsigned int uiActiveSecondaryIndex;
    unsigned int uiActiveTertiaryIndex;
    unsigned int uiMaxCount;
    float fMaxTime;
    mutable BSReadWriteLock Lock;
};

class CombatDebugTask : public CombatObject {
public:
    virtual bool Update(TESObjectREFR &) = 0;
    virtual ~CombatDebugTask() {}
};

class CombatDebugTaskArray : public BSTArray<NiPointer<CombatDebugTask>, BSTArrayHeapAllocator>, public NiRefObject {
};

class CombatDebugManager : public BSTSingletonSDM<CombatDebugManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct AnticipatedLocationSample {
        AnticipatedLocationSample() : AnticipatedLocation(NiPoint3::ZERO), ActualLocation(NiPoint3::ZERO), fTimeStamp(0.0f) {}
        NiPoint3 AnticipatedLocation;
        NiPoint3 ActualLocation;
        AITimeStamp fTimeStamp;
    };
    CombatDebugManager();
    ~CombatDebugManager();
    void Update();
    void Debug(const char *apInput, TESObjectREFR *apRef);
    void ToggleDebug(const char *apInput, TESObjectREFR *apRef);
    void SetToggleCommandValue(const CombatToggleDebugCommand &arCommand, bool abValue);
    CombatDebugDataMap<CombatPathingDebugData> *QPathingDebugMap() { return &PathingDebugMap; }
    CombatDebugDataMap<CombatCoverSearchDebugData> *QCoverSearchDebugMap() { return &CoverSearchDebugMap; }
    CombatDebugDataMap<CombatCoveredPathDebugData> *QCoveredPathDebugMap() { return &CoveredPathDebugMap; }
    CombatDebugDataMap<CombatMeleeDebugData> *QMeleeDebugMap() { return &MeleeDebugMap; }
    CombatDebugDataMap<CombatProjectileDebugData> *QProjectileDebugMap() { return &ProjectileDebugMap; }
    CombatDebugDataMap<CombatAcquireSearchDebugData> *QAcquireSearchDebugMap() { return &AcquireSearchDebugMap; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDebugReference() const { return hDebugReference; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QDebugActor() const { return hDebugActor; }
    const NiPointer<NiNode> &QDebugGeometry() const { return spDebugGeometry; }
    void AddActor(Actor *apActor);
    void RemoveActor(Actor *apActor);
    void ProcessEvent(const CombatProjectileFiredEvent &arEvent);
    void ProcessEvent(const CombatMeleeAttackEvent &arEvent);
    static void EnableActorDebugGeometry();
    static void DisableActorDebugGeometry();
    static void AttachDebugGeometry(NiAVObject *apObject, float afTime);
    static const NiPoint3 &GetCurrentLocation();
    void CreateTestPathData(const CombatPathingDebugData *apPathingDebugData, unsigned int auiPathDataIndex) const;
    bool DebugCombatArea(char *apInput, TESObjectREFR *apRef);
    bool DebugCombatThreat(char *apInput, TESObjectREFR *apRef);
    bool DebugCombatState(char *apInput, TESObjectREFR *apRef);
    bool DebugPath(char *apInput, TESObjectREFR *apRef);
    bool DebugAudio(char *, TESObjectREFR *);
    bool DebugLocation(char *, TESObjectREFR *);
    bool ClearDebugGeometry(char *, TESObjectREFR *);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    void CreateDetectionDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateDetectionEventDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateDetectionRangeDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateVisualDetectionRangeDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateSoundDetectionRangeDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateVisualDetectionRange3DDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateSoundDetectionRange3DDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateAnticipatedLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateHeadingDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateDirectAtDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateStanceDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateAttackLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateFireLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateStanceFireLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateActorLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateIgnoreCombatDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateHitConeDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateAimConeDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateBoundingBoxDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateVelocityDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateLookAtTargetDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateHeadtrackTargetDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateCoverLocationDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor, bool abShowAll, bool abValidOnly) const;
    void CreateAggroRadiusDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreatePathDebugGeometry(BSGeometryConstructor &arConstructor, const BSPathingSolution &arPath, float afActorRadius, const NiColorA &arColor, const NiColorA &arVirtualColor) const;
    void CreatePathDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateRangeDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateSuppressiveFireDebugGeometry(BSGeometryConstructor &arConstructor, Actor *apActor) const;
    void CreateCombatStyleDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateAnimationDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateTrajectoryDebugGeometry(BSGeometryConstructor &arConstructor, Projectile &arProjectile) const;
    void CreateHoldPositionDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateAlternateTargetDebugGeometry(BSGeometryConstructor &arConstructor, Actor &arActor) const;
    void CreateBoundsDebugGeometry(BSGeometryConstructor &arConstructor, TESObjectREFR &arRef) const;
    void CreateClusterDebugGeometry(BSGeometryConstructor &arConstructor, CombatGroup &arCombatGroup) const;
    void CreateObjectVisibilityDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateAnticipatedLocationTrackingDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void UpdateAnticipatedLocationTrackingData();
    void ClearAnticipatedLocationTrackingData();
    void CreatePathBuildingDebugGeometry(BSGeometryConstructor &arConstructor, const CombatPathingDebugData *apPathingDebugData, unsigned int auiPathDataIndex) const;
    void CreatePathSearchAreaDebugGeometry(BSGeometryConstructor &arConstructor, const CombatPathingSearchArea *apPathingSearchArea) const;
    void CreateCoverSearchDebugGeometry(BSGeometryConstructor &arConstructor, const CombatCoverSearchDebugData *apSearchDebugData, unsigned int auiSelectedIndex) const;
    void CreateCoveredPathDebugGeometry(BSGeometryConstructor &arConstructor, const CombatCoveredPathDebugData *apCoveredPathDebugData) const;
    void CreateMeleeDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateProjectileDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateAcquireSearchDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void CreateNavmeshTriangleDebugGeometry(BSGeometryConstructor &arConstructor, const BSNavmeshTriHandle &arTriangle, const NiColorA &arColor, const NiColorA &arBorderColor) const;
    void CreateNavmeshEdgeDebugGeometry(BSGeometryConstructor &arConstructor, const BSNavmeshEdgeHandle &arEdge, const NiColorA &arColor) const;
    void AddDebugTask(unsigned int aiFormID, CombatDebugTask *apTask);
    void RemoveDebugTask(unsigned int aiFormID, unsigned int auiTaskType);
    static void SetupDebugGeometry(NiAVObject &arObject);
    NiPointer<NiNode> spDebugGeometry;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDebugReference;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDebugActor;
    BSTArray<AnticipatedLocationSample, BSTArrayHeapAllocator> AnticipatedLocationArray;
    AnticipatedLocationSample LastAnticipatedLocation;
    CombatDebugDataMap<CombatPathingDebugData> PathingDebugMap;
    CombatDebugDataMap<CombatCoverSearchDebugData> CoverSearchDebugMap;
    CombatDebugDataMap<CombatCoveredPathDebugData> CoveredPathDebugMap;
    CombatDebugDataMap<CombatMeleeDebugData> MeleeDebugMap;
    CombatDebugDataMap<CombatProjectileDebugData> ProjectileDebugMap;
    CombatDebugDataMap<CombatAcquireSearchDebugData> AcquireSearchDebugMap;
    BSTHashMap<unsigned int, NiPointer<CombatDebugTaskArray>, BSTDefaultScatterTable> DebugTaskMap;
};

template <class T>
void CombatDebugDataMap<T>::AddDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPointer<T> &arspDebugData) {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 281);
    BSScrapArray<NiPointer<T> > removedItemArray;
    if (arspDebugData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoWriteLock(Lock);
        DebugDataArray *parray;
        if (!Map.GetAt(ahActor, parray)) {
            parray = new DebugDataArray;
            Map.SetAt(ahActor, parray);
        } else {
            // What is too much or too old goes, but not before the lock is given back.
            unsigned int uiremoveCount = parray->QSize() > uiMaxCount ? parray->QSize() - uiMaxCount : 0;
            for (unsigned int i = uiremoveCount; i < parray->QSize(); i++) {
                if (parray->GetAt(i).First.ElapsedTime() > fMaxTime)
                    uiremoveCount = i + 1;
                else
                    break;
            }

            if (uiremoveCount > 0) {
                for (unsigned int i = 0; i < uiremoveCount; i++)
                    removedItemArray.Add(parray->GetAt(i).Second);
                parray->Remove(0, uiremoveCount);
                if (ahActor == hActiveActor && uiActiveIndex != UINT_MAX)
                    uiActiveIndex = uiActiveIndex >= uiremoveCount ? uiActiveIndex - uiremoveCount : UINT_MAX;
            }
        }

        parray->Add(AITimer::QTimer(), arspDebugData);
    }
}

template <class T>
void CombatDebugDataMap<T>::RemoveDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 332);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoWriteLock(Lock);
    DebugDataArray *parray = nullptr;
    if (Map.RemoveAt(ahActor, parray))
        delete parray;
}

template <class T>
void CombatDebugDataMap<T>::UpdateDebugData() const {
    Map.ForEach([](const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, DebugDataArray *apArray) -> BSContainer::ForEachResult {
        apArray->ForEach([](DebugDataItem &arItem) -> BSContainer::ForEachResult {
            arItem.Second->Update();
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    });
}

template <class T>
typename CombatDebugDataMap<T>::DebugDataArray *CombatDebugDataMap<T>::GetDebugDataArray(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoReadLock(Lock);
    DebugDataArray *pdebugDataArray = nullptr;
    Map.GetAt(ahActor, pdebugDataArray);
    return pdebugDataArray;
}

template <class T>
T *CombatDebugDataMap<T>::GetLastDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoReadLock(Lock);
    DebugDataArray *pdebugDataArray;
    return Map.GetAt(ahActor, pdebugDataArray) && pdebugDataArray && !pdebugDataArray->QEmpty() ? pdebugDataArray->GetLast().Second : NiPointer<T>();
}

template <class T>
unsigned int CombatDebugDataMap<T>::GetLastDebugDataIndex(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoReadLock(Lock);
    DebugDataArray *pdebugDataArray;
    return Map.GetAt(ahActor, pdebugDataArray) && pdebugDataArray ? pdebugDataArray->QSize() - 1 : UINT_MAX;
}

template <class T>
T *CombatDebugDataMap<T>::GetActiveDebugData() const {
    T *pdebugData = nullptr;
    if (hActiveActor) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoReadLock(Lock);
        DebugDataArray *pdebugDataArray;
        if (Map.GetAt(hActiveActor, pdebugDataArray)) {
            unsigned int uiindex = BSMIN(uiActiveIndex, pdebugDataArray->QSize() - 1);
            pdebugData = pdebugDataArray->GetAt(uiindex).Second;
        }
    }
    return pdebugData;
}

#else
class CombatDebugManager : public BSTSingletonSDM<CombatDebugManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update() {}
    void Debug(const char * apInput, TESObjectREFR * apRef) {}
    void ToggleDebug(const char * apInput, TESObjectREFR * apRef) {}
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const {}
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer) {}
};
#endif

#ifdef BETAVERSION
class CombatPath;

class CombatDebugTaskPath : public CombatDebugTask {
public:
    enum FLAGS {
        REPEAT = 1,
        AIM,
    };
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatDebugTaskPath(Actor &arActor, const NiPoint3 arLocation, unsigned int auiSpeed, const CombatFlagsT<int> &arFlags);
    CombatDebugTaskPath();
    virtual bool Update(TESObjectREFR &arRef);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatDebugTaskPath");
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    NiPointer<CombatPath> spPath;
    NiPoint3 PreviousLocation;
    CombatFlagsT<int> Flags;
};
#endif
