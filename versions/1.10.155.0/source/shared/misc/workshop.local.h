#pragma once
#include <functional>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bshavok/hknpuniquebodyidhitcollector.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpanyhitcollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/misc/workshop.h"
#ifdef BETAVERSION
class IDebugText;
#endif

class BGSConstructibleObject;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class HandleManager;
class NiPoint3;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBSWorld;
class hknpShape;
struct BSTObjectArenaScrapAlloc;
struct TESDestructionStageChangedEvent;
struct TESOpenCloseEvent;
struct hknpBodyId;
struct hknpCollisionResult;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> class BSTArray;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class BSTScrapSet;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSConnectPoint { class Parent; }
namespace Bleedout { struct Event; }
namespace LocationLinked { struct Event; }
namespace MainStatus { struct StageEvent; }
namespace PowerUtils { class PowerGrid; struct GridAdjacencyMapNode; struct GridConnection; struct GridSaveLoadData; }
namespace SplineUtils { struct GatherAllConnectedFunc; struct GatherDirectlyConnectedSplines; }
namespace TESHarvestEvent { struct ItemHarvested; }
namespace Workshop { class RecalculateResourcesLinkedRefChildVisitor; class RequestScrapCallback; class RequestStoreCallback; class RunBedChecksLinkedRefChildVisitor; class WorkshopReferenceEventSink; class hknpCheckShelterHitsCollector; class hknpClosestConnectPointCollector; struct ContextData; struct GroundInfo; struct IsLocationValidPrimitiveVisitor; struct MatchingConnectPoint; struct MovingStackedItem; struct PlacementItemData; struct UpdateAllSplinesFunc; }

namespace Workshop {

struct Item {
    Item(BGSConstructibleObject *);
    Item();
    BGSConstructibleObject * pRecipe;  // 0x0
};

}  // namespace Workshop

namespace {

struct HasLinkedChildRefr {
    HasLinkedChildRefr(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    bool bFound;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFind;  // 0x4
};

enum SnappedReferencePointStatusEnum {
    SRPS_NO_REFERENCE,
    SRPS_NO_SNAP_POINT,
    SRPS_SNAP_POINT_FOUND,
    SRPS_NON_REFERENCE_HIT,
    SRPS_COUNT,
};

struct SnappedReferencePointStatus {
    SnappedReferencePointStatus();
    bool operator==(const SnappedReferencePointStatusEnum &) const;
    bool operator!=(const SnappedReferencePointStatusEnum &) const;
    SnappedReferencePointStatusEnum Status;  // 0x0
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spFoundSnapPoint;  // 0x8
};

}  // namespace

namespace SplineUtils {

struct FindOtherEndpointFunc {
    FindOtherEndpointFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, unsigned int aLinkType);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFoundRef;  // 0x4
    unsigned int FoundLinkType;  // 0x8
};

struct GatherAllConnectedFunc {
private:
    GatherAllConnectedFunc(const SplineUtils::GatherAllConnectedFunc &);
public:
    GatherAllConnectedFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int);
private:
    SplineUtils::GatherAllConnectedFunc & operator=(const SplineUtils::GatherAllConnectedFunc &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hEndPointA;  // 0x0
    BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & rConnectedSet;  // 0x8
};

struct GatherDirectlyConnectedSplines {
private:
    GatherDirectlyConnectedSplines(const SplineUtils::GatherDirectlyConnectedSplines &);
public:
    GatherDirectlyConnectedSplines();
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int);
private:
    SplineUtils::GatherDirectlyConnectedSplines & operator=(const SplineUtils::GatherDirectlyConnectedSplines &);
public:
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > SplineA;  // 0x0
};

}  // namespace SplineUtils

namespace PowerUtils {

struct GridConnection {
    GridConnection(unsigned int auiConnection, unsigned int auiConnector);
    GridConnection();
    TESObjectREFR * GetConnection() const;
    TESObjectREFR * GetConnector() const;
    bool operator==(const PowerUtils::GridConnection & arCompare) const;
    unsigned int uiConnection;  // 0x0
    unsigned int uiConnector;  // 0x4
};

struct GridAdjacencyMapNode {
private:
    GridAdjacencyMapNode(const PowerUtils::GridAdjacencyMapNode &);
public:
    GridAdjacencyMapNode(unsigned int auiFormID, BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy> * apConnectionSet);
    unsigned int QFormID() const;
    TESObjectREFR * GetObjectReference() const;
    BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy> * QGridConnectionSet() const;
    void ForEachGridConnection(const std::function<BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)> & arVisitor) const;
private:
    PowerUtils::GridAdjacencyMapNode & operator=(const PowerUtils::GridAdjacencyMapNode &);
    unsigned int uiFormID;  // 0x0
    BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy> * pConnectionSet;  // 0x8
};

struct GridSaveLoadData {
    GridSaveLoadData();
    void Endian();
    unsigned int uiNode;  // 0x0
    PowerUtils::GridConnection kConnection;  // 0x4
};

struct TraverseConnectionsOptions {
    TraverseConnectionsOptions();
    bool CheckConnection(const unsigned int aRoot, const PowerUtils::GridConnection & arConnection) const;
    unsigned int IgnoreNode;  // 0x0
    bool WiredOnly;  // 0x4
    bool InputsOnly;  // 0x5
};

class PowerGrid {
public:
    PowerGrid(const PowerUtils::PowerGrid &);
    PowerGrid();
    ~PowerGrid();
    float QCapacity() const;
    float QLoad() const;
    void RemoveEdge(TESObjectREFR * apNode0, TESObjectREFR * apNode1, TESObjectREFR * apConnection);
    void AddEdge(unsigned int aNode0, unsigned int aNode1, unsigned int aConnection);
    void AddEdge(TESObjectREFR * aNode0, TESObjectREFR * aNode1, TESObjectREFR * aConnection);
    void Merge(PowerUtils::PowerGrid & arGrid);
    bool NeedsSplitOnRemoval(TESObjectREFR * apNode, TESObjectREFR * apNode1, BSScrapArray<TESObjectREFR *> * apNodesAdjToAPostSplit) const;
    PowerUtils::PowerGrid * Split(TESObjectREFR * apNode0, TESObjectREFR * apNode1, BSScrapArray<TESObjectREFR *> * apNodesAdjToAPostSplit);
    bool QEmpty() const;
    bool IsPowered(TESObjectREFR & arRef);
    bool IsPowered(unsigned int arRef);
    void CachePoweredItems(const BSTScrapSet<TESObjectREFR *> & arPoweredSet);
    bool ContainsNode(TESObjectREFR * apNode);
    bool AreDirectlyConnected(const TESObjectREFR & arRefr0, const TESObjectREFR & arRefr1);
    bool GatherDirectlyConnected(unsigned int aNode, BSScrapArray<PowerUtils::GridConnection> & arAdjacentAndConnectionA) const;
    void GatherAndCachePowered(BSTScrapSet<TESObjectREFR *> & arPoweredItemSet);
    void GatherCurrentlyPowered(BSTScrapSet<TESObjectREFR *> & arPoweredItemSet);
    bool GatherPowered(BSTScrapSet<TESObjectREFR *> & arPoweredItemSet, const TESObjectREFR * apOverrideRef, bool aOverrideState);
    TESObjectREFR * FindRadiatorToPowerItem(TESObjectREFR & arRefr);
    bool UpdateDetectionForWirelessPower(TESObjectREFR & arRefr, TESObjectREFR ** apPowerRadiator);
    float GetConditionalCapacity(const TESObjectREFR & arGenerator);
    void ClearLogicGateOuput();
    void CalculateCapacityAndLoad();
    void ForEachNode(const std::function<BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)> & arVisitor) const;
    void CollectGridSaveArray(BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32> & arOutArray);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitItem(TESForm * apOwner);
    void InitLoadGameData();
    void LoadGrid(TESFile * apFile);
    void LoadNode(TESFile * apFile);
private:
    void AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection);
    void RemoveEdgeFromNode(TESObjectREFR * apFromNode, TESObjectREFR * apToNode, TESObjectREFR * apConnection);
    bool CollectNodesExcludingEdge(TESObjectREFR * apNode, BSScrapArray<TESObjectREFR *> & arCollectedNodeA, TESObjectREFR * apEdgeNode0, TESObjectREFR * apEdgeNode1, bool abStopOnNode1Add) const;
    bool CheckConsistency() const;
    BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy> *, BSTDefaultScatterTable> AdjacencyMap;  // 0x0
    BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;  // 0x30
    unsigned int LoadElement;  // 0x48
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;  // 0x50
    float fCapacity;  // 0x68
    float fLoad;  // 0x6c
#ifdef BETAVERSION
public:
    void PrintDebugText();
    void RenderDebugText(IDebugText *apDebugText, int aiSubPage, TESObjectREFR *apReference);
#endif
};

}  // namespace PowerUtils

namespace Workshop {

struct PlacementItemData {
    PlacementItemData(TESObjectREFR & arPlacementItem);
    PlacementItemData();
    ~PlacementItemData();
    void Clear();
    void Set(TESObjectREFR & arPlacementItem);
    bool GetRotationCenter(NiPoint3 &);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlacementItem;  // 0x0
    BSTArray<hknpShape *, BSTArrayHeapAllocator> DropProxyA;  // 0x8
    BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator> BodyA;  // 0x20
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> SnapPointsA;  // 0x38
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spRecenterPoint;  // 0x50
    hkAabb DropProxyExtents;  // 0x60
    float SinkDepth;  // 0x80
    float ZOffset;  // 0x84
    float IntersectTolerance;  // 0x88
    float SnapPointQueryRadius;  // 0x8c
    float ForwardCastZRot;  // 0x90
    float XYBoundOverride;  // 0x94
    float XBoundMinOverride;  // 0x98
    float XBoundMaxOverride;  // 0x9c
    float YBoundMinOverride;  // 0xa0
    float YBoundMaxOverride;  // 0xa4
    float ZBoundMinOverride;  // 0xa8
    float ZBoundMaxOverride;  // 0xac
    unsigned int DropProxyIndex;  // 0xb0
    bool AnythingIsGround;  // 0xb4
    bool ClampUp;  // 0xb5
    bool ForwardCast;  // 0xb6
    bool Recenter;  // 0xb7
    bool IgnoreSimpleIntersection;  // 0xb8
    bool AllowUnsupportedStacking;  // 0xb9
    bool IsSet;  // 0xba
    bool MustSnap;  // 0xbb
    bool StacksWhenSnapped;  // 0xbc
};

class CheckBuildRadiusCollector : public hknpAnyHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CheckBuildRadiusCollector(const hknpBSWorld & arWorld, const TESObjectREFR * apIgnoreRef);
    virtual void addHit(const hknpCollisionResult & arHit);
private:
    const TESObjectREFR * pIgnoreRef;  // 0x90
    const hknpBSWorld * pPhysicsWorld;  // 0x98
};

struct GroundInfo {
    GroundInfo();
    void Initialize();
    void CorrectZLocation(const Workshop::PlacementItemData & arItemData, float & arfZLocation);
    bool ClampToGround(const Workshop::PlacementItemData & arItemData, NiPoint3 & arLocation, bool aAlwaysDrop);
    bool AtGroundHeight(const Workshop::PlacementItemData & arItemData, const NiPoint3 & arLocation);
    bool QUnsupported() const;
    bool QIntersects() const;
    bool QValidSink(const Workshop::PlacementItemData & arItemData) const;
    Workshop::GroundInfo & operator=(const Workshop::GroundInfo & arSource);
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> SupportingRefsA;  // 0x0
    NiPoint3 ForwardClampPosWS;  // 0x18
    TESObjectREFR * pSettledRef;  // 0x28
    TESObjectREFR * pCeilingRef;  // 0x30
    float GroundHeight;  // 0x38
    float GroundHeightAtCenter;  // 0x3c
    float CeilingHeight;  // 0x40
    float DepthSunk;  // 0x44
    float BoundHeight;  // 0x48
    float BoundMaxZ;  // 0x4c
    hknpBodyId SettledBody;  // 0x50
    hknpBodyId CeilingBody;  // 0x54
    bool SinkValid;  // 0x58
    bool IsGround;  // 0x59
    bool Unsupported;  // 0x5a
    bool Intersects;  // 0x5b
};

struct MovingStackedItem {
    MovingStackedItem(const NiPoint3 & arEditItemLoc, const NiPoint3 & arEditItemRot, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    MovingStackedItem();
    NiPoint3 EditItemLoc;  // 0x0
    NiPoint3 EditItemRot;  // 0xc
    NiTransform ParentOffset;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x60
};

struct IsMovingStackedItemVisitor {
    bool operator()(const Workshop::MovingStackedItem & arEditItem, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

class RecalculateResourcesLinkedRefChildVisitor {
    RecalculateResourcesLinkedRefChildVisitor(const Workshop::RecalculateResourcesLinkedRefChildVisitor & arWorkshop);
public:
    RecalculateResourcesLinkedRefChildVisitor(TESObjectREFR & arWorkshop);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arhItem);
private:
    Workshop::RecalculateResourcesLinkedRefChildVisitor & operator=(const Workshop::RecalculateResourcesLinkedRefChildVisitor &);
    TESObjectREFR & rWorkshop;  // 0x0
};

class hknpCheckShelterHitsCollector : public hknpAllHitsCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpCheckShelterHitsCollector(const Workshop::hknpCheckShelterHitsCollector &);
public:
    hknpCheckShelterHitsCollector();
    virtual void addHit(const hknpCollisionResult & arHit);
    virtual void reset();
private:
    Workshop::hknpCheckShelterHitsCollector & operator=(const Workshop::hknpCheckShelterHitsCollector &);
    BSTScrapSet<unsigned int> VisitedKeys;  // 0x3f0
};

class RunBedChecksLinkedRefChildVisitor {
    RunBedChecksLinkedRefChildVisitor(const Workshop::RunBedChecksLinkedRefChildVisitor &);
public:
    RunBedChecksLinkedRefChildVisitor();
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arhItem);
private:
    Workshop::RunBedChecksLinkedRefChildVisitor & operator=(const Workshop::RunBedChecksLinkedRefChildVisitor &);
};

class RequestScrapCallback : public ExamineConfirmMenu::ICallback {
    RequestScrapCallback(const Workshop::RequestScrapCallback &);
public:
    RequestScrapCallback(TESObjectREFR & arScrapRef, const Workshop::ContextData & arContext, BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> * apRewardsA);
    virtual void OnAccept();
private:
    Workshop::RequestScrapCallback & operator=(const Workshop::RequestScrapCallback &);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hScrapRef;  // 0x10
    BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> * pRewardsA;  // 0x18
    const Workshop::ContextData Context;  // 0x20
};

class RequestStoreCallback : public IMessageBoxCallback {
    RequestStoreCallback(const Workshop::RequestStoreCallback &);
public:
    RequestStoreCallback(TESObjectREFR & arRef, const Workshop::ContextData & arContext);
    virtual void operator()(char acButtonPressed);
private:
    Workshop::RequestStoreCallback & operator=(const Workshop::RequestStoreCallback &);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > hStoreRef;  // 0x10
    const Workshop::ContextData Context;  // 0x18
};

class RequestRepairCallback : public IMessageBoxCallback {
public:
    RequestRepairCallback(TESObjectREFR & arRepairRef, BGSConstructibleObject * apRecipe);
    virtual void operator()(char acButtonPressed);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepairRef;  // 0x10
    const BGSConstructibleObject * pRecipe;  // 0x18
};

struct FindWorkshopEditItem {
    bool IsValid(TESObjectREFR & arRefr) const;
    float QCastDistance() const;
    void operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const NiPoint3 & arContactPoint);
};

struct FindCurrentPowerGenerator {
    bool IsValid(TESObjectREFR & arRefr) const;
    void operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const NiPoint3 & arContactPoint);
    float QCastDistance() const;
};

struct FindMagnetismRefrenceAlongLook {
    FindMagnetismRefrenceAlongLook();
    bool IsValid(TESObjectREFR & arRefr) const;
    void operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const NiPoint3 &);
    float QCastDistance() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMagRefr;  // 0x0
};

struct UpdateAllSplinesFunc {
private:
    UpdateAllSplinesFunc(const Workshop::UpdateAllSplinesFunc &);
public:
    UpdateAllSplinesFunc(const Workshop::ContextData & arContext, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahSplineRef, unsigned int aLinkType);
    bool QAllSplinesValid() const;
private:
    Workshop::UpdateAllSplinesFunc & operator=(const Workshop::UpdateAllSplinesFunc &);
    const Workshop::ContextData & rContext;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x8
    bool bAllSplinesValid;  // 0xc
};

class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpWorkshopIntersectCollector(const hknpBSWorld & arWorld, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & arSkipRefsA, bool aSinkable, BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> * apIgnoreBodiesA);
    virtual void addHit(const hknpCollisionResult & hit);
private:
    BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;  // 0x90
    const hknpBSWorld * pPhysicsWorld;  // 0xd0
    bool bSinkable;  // 0xd8
    bool IgnoreSplineIntersections;  // 0xd9
};

class hknpWorkshopCastCollector : public hknpClosestHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpWorkshopCastCollector(const hknpBSWorld & arWorld, bool abCheckHitReference, const TESObjectREFR * apIgnoreRef, bool aAllStaticsStackable, bool aIgnoreFrustumCheck);
    virtual ~hknpWorkshopCastCollector();
    TESObjectREFR * QSettledRef() const;
    const hknpBodyId QSettledCombinedObjectBody() const;
    virtual void reset();
    virtual void addHit(const hknpCollisionResult & hit);
private:
    const hknpBSWorld * pPhysicsWorld;  // 0x90
    const TESObjectREFR * pIgnoreRef;  // 0x98
    TESObjectREFR * pSettledRef;  // 0xa0
    hknpBodyId SettledCombinedObjectBody;  // 0xa8
    bool bCheckHitReference;  // 0xac
    bool AllStaticsStackable;  // 0xad
    bool IgnoreFrustumCheck;  // 0xae
};

struct MatchingConnectPoint {
    MatchingConnectPoint();
    void Reset();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;  // 0x0
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spConnectPoint;  // 0x8
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spSnappedToPoint;  // 0x10
    NiTransform ConnectPointTransf;  // 0x20
    float fDistance;  // 0x60
    float fZRotationDelta;  // 0x64
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
protected:
    hknpClosestConnectPointCollector(const Workshop::hknpClosestConnectPointCollector &);
public:
    hknpClosestConnectPointCollector(const TESObjectREFR * apWorkshopItem, float afRadius, const NiTransform & arDetectTransfWS, const bhkWorld & arWorld);
    virtual ~hknpClosestConnectPointCollector();
    unsigned int GetCandidateCount() const;
    void SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> & arspParentConnectPoint);
    virtual void addHit(const hknpCollisionResult & arHit);
    bool QFoundOnlyUnavailableSnapReferences() const;
    bool getClosestSnapPointTransf(NiTransform & arTransfOut, BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> & arClosestItemPoint, unsigned int aCandidateIndex) const;
    bool getSnappedToPoint(BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> & arSnappedToPoint, unsigned int aCandidateIndex) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QClosestMatchingReference(unsigned int aCandidateIndex) const;
protected:
    Workshop::hknpClosestConnectPointCollector & operator=(const Workshop::hknpClosestConnectPointCollector &);
    const Workshop::MatchingConnectPoint * GetBestMatchingConnectPoint(unsigned int aCandidateIndex) const;
    const NiTransform & DetectTransfWS;  // 0x400
    NiPoint3 kParentConnectPointLocation;  // 0x408
    const bhkWorld & rWorld;  // 0x418
    BSTArray<Workshop::MatchingConnectPoint *, BSTArrayHeapAllocator> CandidatesA;  // 0x420
    Workshop::MatchingConnectPoint ClosestConnectPoint;  // 0x440
    Workshop::MatchingConnectPoint SmallestZRotationConnectPoint;  // 0x4b0
    NiTransform ClosestSnapPointTransf;  // 0x520
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParentConnectPoint;  // 0x560
    const TESObjectREFR * pWorkshopItem;  // 0x568
    unsigned int uiRejectedReferences;  // 0x570
    unsigned int uiMatchingReferences;  // 0x574
    float fRadiusSquared;  // 0x578
    float fWorkshopItemZRotate;  // 0x57c
};

class hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector {
public:
    hknpCountIntersectingRefsCollector(const TESObjectREFR * apWorkshopItem, const TESObjectREFR * apExcludedReference, const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> & arspSnappedToPoint, const bhkWorld & arWorld, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & arSkippedRefsA);
    virtual void addHit(const hknpCollisionResult & arHit);
    unsigned int QCount() const;
    hknpBodyId IgnoreBody;  // 0x400
private:
    BSTScrapSet<TESObjectREFR *> InspectedRefrSet;  // 0x408
    BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> * pSkippedRefsA;  // 0x428
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spSnappedToPoint;  // 0x430
    const TESObjectREFR * pWorkshopItem;  // 0x438
    const TESObjectREFR * pExcludedReference;  // 0x440
    const bhkWorld & rWorld;  // 0x448
    unsigned int uiCount;  // 0x450
};

class ForwardCastCollector : public hknpClosestHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ForwardCastCollector(const hknpBSWorld & arWorld);
    virtual void addHit(const hknpCollisionResult & arHit);
private:
    const hknpBSWorld * pPhysicsWorld;  // 0x90
};

struct IsLocationValidPrimitiveVisitor {
private:
    IsLocationValidPrimitiveVisitor(const Workshop::IsLocationValidPrimitiveVisitor & arLocation);
public:
    IsLocationValidPrimitiveVisitor(const NiPoint3 & arLocation);
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPrimitiveRef);
    bool QValid() const;
    unsigned int QPrimitiveCount() const;
private:
    Workshop::IsLocationValidPrimitiveVisitor & operator=(const Workshop::IsLocationValidPrimitiveVisitor &);
    NiPoint3 kLocation;  // 0x0
    unsigned int uiPrimitiveCount;  // 0xc
    bool bValid;  // 0x10
};

class GroundIntersectCollector : public hknpAnyHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    GroundIntersectCollector(const hknpBSWorld & arWorld, const TESObjectREFR * apIgnore);
    virtual void addHit(const hknpCollisionResult & arHit);
private:
    const hknpBSWorld * pPhysicsWorld;  // 0x90
    const TESObjectREFR * pIgnore;  // 0x98
};

class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    MainStatusHandler();
    virtual ~MainStatusHandler();
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent & arEvt, BSTEventSource<MainStatus::StageEvent> * apSrc);
};

class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>, public BSTEventSink<TESDestructionStageChangedEvent>, public BSTEventSink<TESHarvestEvent::ItemHarvested>, public BSTEventSink<LocationLinked::Event>, public BSTEventSink<Bleedout::Event> {
    WorkshopReferenceEventSink(const Workshop::WorkshopReferenceEventSink &);
public:
    WorkshopReferenceEventSink();
    virtual ~WorkshopReferenceEventSink();
    virtual BSEventNotifyControl ProcessEvent(const LocationLinked::Event &, BSTEventSource<LocationLinked::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent &, BSTEventSource<TESDestructionStageChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Bleedout::Event &, BSTEventSource<Bleedout::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent &, BSTEventSource<TESOpenCloseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESHarvestEvent::ItemHarvested &, BSTEventSource<TESHarvestEvent::ItemHarvested> *);
private:
    Workshop::WorkshopReferenceEventSink & operator=(const Workshop::WorkshopReferenceEventSink &);
};

}  // namespace Workshop
