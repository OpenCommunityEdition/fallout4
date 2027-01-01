#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/itrianglepathsplitter.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstfactory.h"

class BSNavmesh;
class BSNavmeshInfo;
class BSPathing;
class BSPathingAvoidNodeArray;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class BSPathingLocation;
class BSPathingNode;
class BSTArrayHeapAllocator;
class IPathBuilderFactoryBase;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
struct AngleSinCosArc;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeLocation;
struct BSScrapNavmeshInfoPath;
struct BSTObjectArenaScrapAlloc;
struct FindTriangleForLocationFilter;
struct IPathSmootherRayCast;
struct IPathingNodeGenerator;
struct ISmoothingRayValidator;
struct ITrianglePathSplitter;
struct Sphere;
struct TrianglePathSegment;
struct TrianglePathSplitData;
struct TrianglePathWaterAndLedgeSplitter;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSPathfindingTemporary;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// A request or solution on the stack. It counts one reference to itself, so that no smart pointer deletes it.
template <class T>
struct BSPathfindingTemporary : public T {
    BSPathfindingTemporary() { this->IncRef(); }
    template <class U>
    BSPathfindingTemporary(const U &aRhs) : T(aRhs) {
        this->IncRef();
    }
    BSPathfindingTemporary(const BSPathfindingTemporary<T> &);
    virtual ~BSPathfindingTemporary() { this->DecRef(); }
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short, const NiPoint3 &) = 0;
};

struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow) :
        fMaxDistAbove(afMaxDistAbove),
        fMaxDistBelow(afMaxDistBelow) {
    }
    FindTriangleForLocationFilterCheckDeltaZ() : fMaxDistAbove(FLT_MAX), fMaxDistBelow(FLT_MAX) {}
    void Setup(float afMaxDistAbove, float afMaxDistBelow) {
        fMaxDistAbove = afMaxDistAbove;
        fMaxDistBelow = afMaxDistBelow;
    }
    virtual bool IsValidTri(const NiPoint3 & aLocation, const BSNavmesh & arNavMesh, unsigned short aiTri, const NiPoint3 & aPointOnTri);
    float QMaxDistanceAbove() const { return fMaxDistAbove; }
    float QMaxDistanceBelow() const;
    void SetMaxDistanceAbove(const float aMaxDistAbove) { fMaxDistAbove = aMaxDistAbove; }
    void SetMaxDistanceBelow(const float);
private:
    float fMaxDistAbove;  // 0x8
    float fMaxDistBelow;  // 0xc
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(const unsigned char aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    virtual bool IsValidTri(const NiPoint3 & arLocation, const BSNavmesh & arNavMesh, unsigned short aiTri, const NiPoint3 & arPointOnTri);
private:
    unsigned char ucTraversalFlags;  // 0x10
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float afWaterHeight, const unsigned char aucTraversalFlags, float afMaxDistAbove,
                                       float afMaxDistBelow);
    virtual bool IsValidTri(const NiPoint3 & arLocation, const BSNavmesh & arNavMesh, unsigned short aiTri, const NiPoint3 & arPointOnTri);
private:
    float fWaterHeight;  // 0x18
    bool bCanFloat;  // 0x1c
};

class BSPathing : public BSTSingletonExplicit<BSPathing> {
public:
    enum UPDATE_DETAILED_PATH_RESULT {
        FAILED = -1,
        NO_CHANGE,
        CLEARED_DETAILED_PATH,
        CREATED_DETAILED_PATH,
        UPDATED_DETAILED_PATH,
    };
    enum FIND_CLOSEST_EDGES_RESULT {
        FIND_CLOSEST_EDGES_NONE,
        FIND_CLOSEST_EDGES_ONTRI,
        FIND_CLOSEST_EDGES_OK,
    };
    struct CheckLineOfSightFilter {
        virtual ~CheckLineOfSightFilter() {}
        virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) = 0;
    };
    enum TELEPORT_DOOR_PATH_RESTRICTION {
        TELEPORT_DOOR_PATH_NONE,
        TELEPORT_DOOR_PATH_START_SPACE_ONLY,
        TELEPORT_DOOR_PATH_INTERIORS_ONLY,
        TELEPORT_DOOR_PATH_FIND_FIRST_WORLDSPACE,
    };
    enum DOOR_LOCK_DISPOSITION {
        DOOR_LOCK_DISPOSITION_NORMAL,
        DOOR_LOCK_DISPOSITION_IGNORELOCKS,
        DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE,
        DOOR_LOCK_DISPOSITION_RADIO,
    };
    struct EdgeFoundVisitor {
        virtual ~EdgeFoundVisitor();
        virtual BSContainer::ForEachResult operator()(BSNavmesh *, unsigned short, int) = 0;
        EdgeFoundVisitor() {}
    };
    virtual ~BSPathing();
    virtual const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> * GetPotentialNavMeshInfoForLocation(const BSPathingCell &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>,
                                       BSTObjectArenaScrapAlloc, 32> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSScrapArray<const BSNavmeshInfo *> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &) = 0;
    virtual unsigned int GetSelectedDebugRef() const = 0;
    virtual bool GetPathingDoorFromCollision(NiAVObject *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, NiPoint3A &) = 0;
    BSPathing();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest,
                   const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateSolution(const BSTSmartPointer<BSPathingRequest,
                                                BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution,
BSTSmartPointerIntrusiveRefCount> & aspSolution, unsigned int aiCurrentVirtualNodeIndex, const NiPoint3 & aCurrentActorLocation);
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateSolutionMoveToLow(const BSTSmartPointer<BSPathingRequest,
                                                BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution,
BSTSmartPointerIntrusiveRefCount> & aspSolution);
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateSolutionMoveToHigh(const BSTSmartPointer<BSPathingRequest,
                                                BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution,
BSTSmartPointerIntrusiveRefCount> & aspSolution, unsigned int aiCurrentVirtualNodeIndex);
    bool UpdateSolutionNewGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &,
                               const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, unsigned int);
    bool Pathfind(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest,
                  const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    bool FindClosestEdges(BSPathingLocation & aLocation, const unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
                          const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc,
32> & arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    bool FindClosestEdges(BSPathingLocation & aLocation, const unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
                          const BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & arMeshesArray,
float afDistance, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    BSPathing::FIND_CLOSEST_EDGES_RESULT FindClosestEdges(BSPathingLocation & aLocation, const unsigned char aucActorTraversalFlags,
                                                unsigned int aiMaxCount, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    bool FindClosestOpenEdge(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspMesh, const NiPoint3 & arLocation,
                             float afMaxRadius, const unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation & arRetEdge);
    bool FindClosestOpenEdge(BSPathingLocation & arLocation, float afMaxRadius, const unsigned char aucActorTraversalFlags,
                             BSNavmeshEdgeLocation & arRetEdge);
    bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspMesh,
                                   const NiPoint3 & arLocation, float afMaxRadius, float afMaxHeightBelow, float afMaxHeightAbove,
const unsigned char aucActorTraversalFlags, BSScrapArray<BSFastNavmeshEdgeLocation> & arRetEdges);
    float ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation & arStartLoc, BSPathingLocation & arGoalLoc,
                                                const BSScrapNavmeshInfoPath & arInfoPath);
    bool ComputeApproximatePathingDistance(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation,
                                           BSPathingAvoidNodeArray * apAvoidNodeArray, float * apReturnDistance,
BSScrapArray<BSFastNavmeshTriLocation> * apReturnNodes);
    bool CanCreatePath(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, BSPathingAvoidNodeArray * apAvoidNodeArray);
    bool CheckLineOfSight(BSPathingLocation & aStartLocation, const NiPoint3 & aGoalLocation, BSNavmesh * apGoalNavMesh,
                          unsigned short ausGoalTriangle, BSPathingLocation * apReturnIntersectionLocation,
BSPathing::CheckLineOfSightFilter * apFilter);
    bool CheckLineOfSight(BSPathingLocation & aStartLocation, const NiPoint3 & aGoalLocation,
                          BSPathingLocation * apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter * apFilter);
    bool CheckLineOfSight(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation,
                          BSPathingLocation * apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter * apFilter);
    bool CheckLineOfSightRadius(BSPathingLocation & arStartLocation, BSPathingLocation & arGoalLocation, float afRadius,
                                BSPathing::CheckLineOfSightFilter * apCenterFilter, BSPathing::CheckLineOfSightFilter * apSideFilter,
bool abAllowExtraRaycasts);
    bool CheckLineOfSightRadius(BSPathingLocation & arStartLocation, BSPathingLocation & arGoalLocation, float afRadius,
                                BSPathingLocation & arOutLocation, BSPathing::CheckLineOfSightFilter * apCenterFilter,
BSPathing::CheckLineOfSightFilter * apSideFilter, bool abAllowExtraRaycasts);
    bool ComputeLineOfSightMap(BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> & aspGridMap,
                               BSScrapArray<BSPathingLocation> & aLocations, BSScrapArray<float> * apHeadings);
    bool ComputeLineOfSightMapForLocation(BSPathingLocation & aLocation, BSTSmartPointer<BSPathingLOSMap,
                                          BSTSmartPointerIntrusiveRefCount> & aspRetMap, bool abClearUnseen, float afSightRadius,
float afHeading);
    bool GetNavmeshNormalForLocation(BSPathingLocation & aLocation, NiPoint3 & aRetNormal);
    bool DoAABBsOverlap(const NiPoint3 & bound1Min, const NiPoint3 & bound1Max, const NiPoint3 & bound2Min,
                        const NiPoint3 & bound2Max) const;
    bool CheckCastSphere(BSPathingLocation & aSphereCenter, float afRadius, const unsigned char aucActorTraversalFlags,
                         const NiPoint3 & aCastVector);
    bool CheckArc(BSNavmesh * aspMesh, unsigned short ausTriangle, int aiEdgeIndex, Sphere & aSphere, const AngleSinCosArc & aArc,
                  BSFastNavmeshEdgeLocation * apReturnIntersection, BSFastNavmeshTriLocation * apReturnLocation,
BSPathing::CheckLineOfSightFilter * apFilter);
    bool CheckArc(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspMesh, unsigned short ausTriangle,
                  int aiEdgeIndex, Sphere & aSphere, const AngleSinCosArc & aArc, BSFastNavmeshEdgeLocation * apReturnIntersection,
BSFastNavmeshTriLocation * apReturnLocation, BSPathing::CheckLineOfSightFilter * apFilter);
    bool GetNavMeshZForLocation(BSPathingLocation & arLocation, float & arfRetHeight);
    NiPoint3 ComputeInitialTangentForActor(float afHeading, const BSPathingLocation & aLocation, const BSPathingLocation & aNextLocation,
                                           float afRadius);
    NiPoint3 ComputeFinalTangentForActor(float afHeading, const BSPathingLocation & aLocation, float afRadius);
    FindTriangleForLocationFilter & QDefaultTriangleFilter() { return DefaultTriangleFilter; }
    bool CheckSphere(BSPathingLocation & arLocation, float afRadius, const unsigned char aucActorTraversalFlags) const;
    bool CheckSphereNoWater(BSPathingLocation & arLocation, float afRadius, const unsigned char aucActorTraversalFlags) const;
    bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation> & arPoints, BSTSmartPointer<BSPathingSolution,
                                  BSTSmartPointerIntrusiveRefCount> & aspRetPath) const;
    bool MakeSimpleRequestFromPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath,
                                   BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRetRequest) const;
    bool AdjustPathStartTangent(const BSPathingRequest & arRequest, BSPathingSolution & arPath);
    bool AdjustPathEndTangent(const BSPathingRequest & arRequest, BSPathingSolution & arPath);
    void ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspMesh,
                                     const NiPoint3 & arLocation, float afRadius, const unsigned char aucActorTraversalFlags,
BSPathing::EdgeFoundVisitor & arVisitor) const;
    void ForEachOpenEdgeWithinRadius(BSPathingLocation & arLocation, float afRadius, const unsigned char aucActorTraversalFlags,
                                     BSPathing::EdgeFoundVisitor & arVisitor) const;
    bool ComputePathTangents(BSPathingSolution & arPath, const bool abLockStartTangent, const bool abLockGoalTangent) const;
    bool BuildStraightPath(BSPathingLocation & arStart, BSPathingLocation & arGoal, const BSPathingRequest & arRequest,
                           BSPathing::CheckLineOfSightFilter & arFilter, BSPathingSolution * apOutPath) const;
    bool PiecewiseSmoothPath(BSPathingRequest & arRequest, BSPathingSolution & arSolution, IPathSmootherRayCast & arPreferredRayCast,
                             ITrianglePathSplitter & arPathSplitter, const NiPoint3 & arStartLocation, const NiPoint3 & arGoalLocation,
BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, const BSScrapArray<BSFastNavmeshTriLocation> & arNodes,
const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinks) const;
    bool PiecewiseSmoothPath(BSPathingRequest & arRequest, BSPathingSolution & arSolution, IPathSmootherRayCast & arPreferredRayCast,
                             const NiPoint3 & arStartLocation, const NiPoint3 & arGoalLocation,
BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, const BSScrapArray<BSFastNavmeshTriLocation> & arNodes,
const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinks) const;
    bool PiecewiseSmoothPath(BSPathingRequest & arRequest, BSPathingSolution & arSolution, IPathSmootherRayCast & arPreferredRayCast,
                             const NiPoint3 & arStartLocation, const NiPoint3 & arGoalLocation,
const BSScrapArray<BSFastNavmeshTriLocation> & arNodes, const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinks) const;
    bool PiecewiseSmoothPath(BSPathingRequest & arRequest, BSPathingSolution & arSolution, const NiPoint3 & arStartLocation,
                             const NiPoint3 & arGoalLocation, const BSScrapArray<BSFastNavmeshTriLocation> & arNodes,
const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinks) const;
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle & arEdge, float afPreferredEdgeParameter,
                                               float afActorRadius, BSFastNavmeshTriLocation & arOutLocation);
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData * apActorLockData, const NiPoint3 & arStartLocation,
                                                const BSNavmeshInfo * apStartMesh, const NiPoint3 & arGoalLocation,
const BSNavmeshInfo * apGoalMesh, BSScrapNavmeshInfoPath & arOutNavmeshInfoPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
    bool TryLockExpiredNavMeshesForWrite();
    void UnlockExpiredNavMeshesForWrite();
    void LockExpiredNavMeshesForRead();
    void UnlockExpiredNavMeshesForRead();
    void AddExpiredNavmesh(BSNavmesh * apNavmesh);
    FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;  // 0x8
private:
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ExpiredNavmeshArray;  // 0x18
    BSReadWriteLock ExpiredNavmeshLock;  // 0x30
};

class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase() {}
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution,
                           BSTSmartPointerIntrusiveRefCount>) const = 0;
private:
    IPathBuilderFactoryBase(const IPathBuilderFactoryBase &);
protected:
    IPathBuilderFactoryBase() {}
private:
    const IPathBuilderFactoryBase & operator=(const IPathBuilderFactoryBase &);
};

// Makes the builder U known for requests of class T.
template <class T, class U>
class AutoRegisterPathBuilderFactory : public U, public IPathBuilderFactoryBase {
public:
    AutoRegisterPathBuilderFactory(unsigned int aIdentifier) {
        BSTFactoryManager<unsigned int, IPathBuilderFactoryBase, 48>::QInstance().RegisterFactory(aIdentifier, this);
    }

    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest> &aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const {
        bool bRet;
        if (aspRequest && aspRequest->GetType() == T::GetClassType()) {
            BSTSmartPointer<T> spReq(static_cast<T *>(GetPtr(aspRequest)));
            bRet = U::BuildPath(spReq, aspRetSolution);
        } else {
            bRet = false;
            BSWARNING(WARN_PATHFINDING, "Wrong request passed in to path builder");
        }
        return bRet;
    }
};

struct TrianglePathWaterAndLedgeSplitter : public ITrianglePathSplitter {
private:
    TrianglePathWaterAndLedgeSplitter(const TrianglePathWaterAndLedgeSplitter & arRequest);
public:
    TrianglePathWaterAndLedgeSplitter(const BSPathingRequest & arRequest);
    virtual ~TrianglePathWaterAndLedgeSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation & arSourceNode, const BSFastNavmeshEdgeHandle & arLink,
                             const BSFastNavmeshTriLocation & arDestNode, TrianglePathSplitData & arOutSplitData);
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment & arSegment,
                                                BSScrapArray<BSPathingNode> & arOutNodes, ISmoothingRayValidator *& arpOutValidator,
IPathingNodeGenerator *& arpOutGenerator);
private:
    const TrianglePathWaterAndLedgeSplitter & operator=(const TrianglePathWaterAndLedgeSplitter &);
    const BSPathingRequest & rRequest;  // 0x8
    float fActorRadius;  // 0x10
    GenerateNodeForArcParameters ArcParameters;  // 0x14
    BSScrapArray<ISmoothingRayValidator *> ScrapAllocatedValidators;  // 0x28
    BSScrapArray<IPathingNodeGenerator *> ScrapAllocatedGenerators;  // 0x48
};

struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter {
    CheckLineOfSightFilterMisc(bool abIsLargeCreature) : bIsLargeCreature(abIsLargeCreature) {}
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &);
    bool bIsLargeCreature;  // 0x8
};

struct ExpiredNavmeshesAutoReadLock {
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();
};

struct ExpiredNavmeshesReadLock {
    ExpiredNavmeshesReadLock() : bLocked(false) {}
    ~ExpiredNavmeshesReadLock() { Unlock(); }
    void Lock();
    void Unlock();
    bool bLocked;  // 0x0
};
