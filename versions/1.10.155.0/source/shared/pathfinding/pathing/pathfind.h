#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcellmanager.h"
#include "bspathfinding/movementmanager.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BGSWorldLocation;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLocation;
class BSPathingLockData;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3A;
class Pathing;
class PathingCell;
class PathingCoverLocation;
class PathingDoor;
class PathingRequestClosePoint;
class PathingRequestCover;
class PathingRequestSafeStraightLine;
class PathingSpace;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
struct BSTObjectArenaScrapAlloc;
struct CellAttachDetachEvent;
struct FindTriangleForLocationFilter;
struct PathingCellInfo;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>, public BSPathing, public BSPathingCellManager, public MovementManager, public BSTEventSink<CellAttachDetachEvent> {
public:
    struct AddAvoidNodesForActorFunctor {
    private:
        AddAvoidNodesForActorFunctor(const Pathing::AddAvoidNodesForActorFunctor &);
    public:
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray & arOutArray, const Actor & arThisActor, float afMaxDistance);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    private:
        const Pathing::AddAvoidNodesForActorFunctor & operator=(const Pathing::AddAvoidNodesForActorFunctor &);
        NiPoint3 ThisActorLocation;  // 0x0
        BSPathingAvoidNodeArray & rOutArray;  // 0x10
        const Actor & rThisActor;  // 0x18
        float fThisActorRadius;  // 0x20
        float fMaxDistance;  // 0x24
    };
    virtual void FindPotentialNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & arRetNavMeshes) const;
    Pathing();
    virtual ~Pathing();
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & arRetNavMeshes);
    virtual bool GetAllLoadedNavmeshes(BSScrapArray<const BSNavmeshInfo *> & arRetNavMeshes);
    virtual bool GetAllLoadedNavmeshes(BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> & arRetNavMeshes);
    virtual bool GetAllLoadedNavmeshes(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arRetNavMeshes);
    virtual bool GetAllLoadedNavmeshes(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arRetNavMeshes);
    virtual unsigned int GetSelectedDebugRef() const;
    BSPathingLocation MakePathingLocation(const BGSWorldLocation & apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3 & arLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace);
    BSPathingLocation MakePathingLocation(const NiPoint3 & arLocation, TESWorldSpace * apCell);
    BSPathingLocation MakePathingLocation(const NiPoint3 & arLocation, TESObjectREFR * apCell);
    BSPathingLocation MakePathingLocation(const NiPoint3 & arLocation, TESObjectCELL * apCell);
    BSPathingLocation MakePathingLocation(const TESObjectREFR * apActor);
    BSPathingLocation MakePathingLocation(const Actor * apActor);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForLocation(TESWorldSpace * apWorldSpace, const NiPoint3 & aiCellKey);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForLocation(TESWorldSpace * apWorldSpace, int aiCellKey);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForLocation(TESObjectCELL * aCell);
    virtual const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForLocation(const BSPathingCell & aCell);
    const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForActorLocation(TESObjectREFR * pActor);
    bool FindClosestPointOnNavmesh(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell, const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter, NiPoint3 & arRetPt);
    bool FindClosestPointOnNavmesh(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell, const NiPoint3 & arLocation, NiPoint3 & arRetPt);
    bool FindPointOnNavMesh(TESWorldSpace * apWorldSpace, TESObjectCELL * apCell, const NiPoint3 & aLocation, float aRadius, NiPoint3 * apRetPt);
    void FindClosePoint(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> & aspRequest, NiPoint3 * apRetPt);
    bool FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> & aspRequest, NiPoint3 * apRetPt);
    bool FindSafeStraightLinePathPoint(TESObjectREFR * apStart, TESObjectREFR * apTarget, float afDistance, NiPoint3 & apRetPt);
    bool FindSafeStraightLinePathPoint(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> & aspRequest, NiPoint3 * apRetPt, BSTArray<NiPoint3, BSTArrayHeapAllocator> * pDebugPointsArray);
    BSPathingLocation FindClosestReachableLocation(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, float afMaxPathingDistance);
    unsigned int GetCoverPoints(const BSTSmartPointer<PathingRequestCover, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSScrapArray<PathingCoverLocation> & arReturnArray);
    bool BuildTeleportDoorPath(const BSPathingLocation & aOrigin, const BSPathingLocation & aDestination, TeleportPath * apRetPath, BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist, BSPathingLockData * apActorLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp);
    float ComputeTeleportDoorPathLength(const BSPathingLocation & aOrigin, const BSPathingLocation & aDestination, float aMaxDist, BSPathingLockData * apActorLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp);
    bool BuildLowStraightLinePath(BSPathingLocation & aOrigin, BSPathingLocation & aDestination, TeleportPath * apRetPath);
    bool BuildLowPath(BSPathingLocation & aOrigin, BSPathingLocation & aDestination, TeleportPath * apRetPath, BSPathingLockData * apActorLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath);
    bool FindFirstDoorToGoal(BSPathingLocation & arStartLoc, BSPathingLocation & arGoalLoc, BSPathingLockData & arLockData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arRetDoor, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp, float * apfApproxDistOut);
    unsigned int FindTeleportDoorsForLocation(TESForm * apSpace, const NiPoint3 & arLocation, float afRadius, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & arRetDoors);
    bool ComputeLowPathDistance(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, float * apReturnDistance);
    bool GetNavMeshZForLocation(const NiPoint3 & aLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float & aRetHeight);
    float ProfilePathing(TESObjectCELL *, const NiPoint3 &, unsigned int, unsigned int);
    virtual bool IsCloseTo(const NiPoint3 & arLoc1, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell1, const NiPoint3 & arLoc2, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell2, float afTolerance);
    virtual void FindPotentialNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arRetNavMeshes) const;
    virtual void FindPotentialNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arRetNavMeshes) const;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSScrapArray<const BSNavmeshInfo *> & arRetNavMeshes) const;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> & arRetNavMeshes) const;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arRetNavMeshes) const;
    virtual void FindConnectedNavmeshesForLocation(BSPathingLocation & aLocation, float afRadius, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arRetNavMeshes) const;
    virtual float GetWaterHeight(const BSPathingLocation & arLocation) const;
    void FindConnectedNavmeshes(const BSNavmeshInfo * apNavmesh, BSScrapArray<const BSNavmeshInfo *> & arRetNavMeshes) const;
    void FindConnectedNavmeshes(const BSNavmeshInfo * apNavmesh, BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> & arRetNavMeshes) const;
    void FindConnectedNavmeshes(const BSNavmeshInfo * apNavmesh, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arRetNavMeshes) const;
    void FindConnectedNavmeshes(const BSNavmeshInfo * apNavmesh, BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & arRetNavMeshes) const;
    void FindConnectedNavmeshes(const BSNavmeshInfo * apNavmesh, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arRetNavMeshes) const;
    bool CheckLocationsConnected(BSPathingLocation & arLocation1, BSPathingLocation & arLocation2) const;
    bool CheckNavmeshesConnected(const BSNavmeshInfo * apNavmesh1, const BSNavmeshInfo * apNavmesh2) const;
    virtual float GetExteriorCellWidth() const;
    bool GetPathingCell(const PathingCellInfo & apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    bool GetPathingCell(const BGSWorldLocation & apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    bool GetPathingCell(const NiPoint3 & arLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    bool GetPathingCell(const NiPoint3 & aLocation, TESWorldSpace * aspHintCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    bool GetPathingCell(TESObjectCELL * apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    bool GetPathingCell(const TESObjectREFR * apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    virtual bool GetPathingCell(const NiPoint3 & aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspHintCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspRetCell);
    void MakePathingSpace(unsigned int aiSpaceID, BSTSmartPointer<PathingSpace, BSTSmartPointerIntrusiveRefCount> & aspRetSpace);
    TESObjectCELL * GetCell(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell) const;
    TESWorldSpace * GetWorldSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aspCell) const;
    PathingDoor * MakePathingDoor(unsigned int apDoor);
    PathingDoor * MakePathingDoor(TESObjectREFR * apDoor);
    TESForm * GetFormByNumericID(unsigned int aiFormID) const;
    virtual bool GetPathingDoorFromCollision(NiAVObject * apAvObj, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & arRetDoor);
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, NiPoint3A & aAngle);
    bool FindClosestLocationForSphere(BSPathingLocation & arSearchStart, float afSearchRadius, float afSphereRadius, BSPathingLocation & arOutLocation, BSPathingAvoidNodeArray * apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles) const;
private:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent &, BSTEventSource<CellAttachDetachEvent> *);
public:
    static const float fFlightPathDefaultTurnSpeed;
    static const float fFlightPathLandingTaxiDistanceS;
    static const float fFlightPathHoverTaxiDistanceS;
private:
    BSSpinLock CellCacheLock;  // 0x88
    BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> LoadedCells;  // 0x90
    BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >, BSTArrayHeapAllocator> RecentCells;  // 0xc0
};
