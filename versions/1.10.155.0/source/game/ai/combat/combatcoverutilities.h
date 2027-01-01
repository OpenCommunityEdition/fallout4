#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#ifdef BETAVERSION
class CombatCoverSearchDebugData;
#endif

class AITimeStamp;
class Actor;
class ActorStance;
class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingLocation;
class BSTArrayHeapAllocator;
class CombatAimController;
class CombatConnectedCoverLocation;
class CombatController;
class CombatCoverData;
class CombatCoverEdge;
class CombatCoverEdgeLocation;
class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSearchData;
class CombatCoverSearchResult;
class CombatCoverSegment;
class CombatDebugText;
class CombatNavmeshCoverEdge;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class CombatPathBuilder;
class CombatPathingDebugData;
class CombatPathingRequest;
class CombatPathingSearchArea;
class CombatPathingTweener;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
struct bhkCollisionQueryResultHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

enum COVER_TYPE {
    COVER_NONE,
    COVER_LEDGE,
    COVER_CROUCH,
    COVER_VERY_LOW,
    COVER_LOW,
    COVER_MID,
    COVER_HIGH,
    COVER_TYPE_COUNT,
    COVER_TYPE_MASK = 0xffffff,
    COVER_PARTIAL = 2,
    COVER_NARROW,
    COVER_FULL,
    COVER_DIRECTION_LEFT = 0x40000000,
    COVER_DIRECTION_RIGHT = -2147483648,
    COVER_DIRECTION_MASK = -1073741824,
};

class CombatCoverData {
public:
    enum FLAGS {
        LEFT_EDGE_OPEN = 1,
        RIGHT_EDGE_OPEN,
        NARROW_COVER = 4,
        EXTEND_EDGE_LEFT = 8,
        EXTEND_EDGE_RIGHT = 16,
    };
    CombatCoverData(const CombatCoverData & arCoverData, CombatFlagsT<short> aFlags);
    CombatCoverData(COVER_TYPE aeCoverType, unsigned char aucMinCoverHeight, unsigned char aucMaxCoverHeight, CombatFlagsT<short> aFlags);
    CombatCoverData() : Flags(0) {}
    bool QFlag(short aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(short aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(short aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    COVER_TYPE QCoverType() const { return eCoverType; }
    unsigned char QMinCoverHeight() const { return ucMinCoverHeight; }
    unsigned char QMaxCoverHeight() const { return ucMaxCoverHeight; }
    bool QLedgeCover() const { return eCoverType == COVER_LEDGE; }
    bool QLeftEdgeOpen() const { return QFlag(LEFT_EDGE_OPEN); }
    bool QRightEdgeOpen() const { return QFlag(RIGHT_EDGE_OPEN); }
    bool QEdgeOpen(unsigned int) const;
    bool QBothEdgesOpen() const { return QFlags(LEFT_EDGE_OPEN | RIGHT_EDGE_OPEN); }
    bool QExtendEdge(unsigned int auiDirection) const { return auiDirection ? QFlag(EXTEND_EDGE_RIGHT) : QFlag(EXTEND_EDGE_LEFT); }

    void SetEdgesOpen(bool abLeftEdgeOpen, bool abRightEdgeOpen) {
        SetFlag(LEFT_EDGE_OPEN, abLeftEdgeOpen);
        SetFlag(RIGHT_EDGE_OPEN, abRightEdgeOpen);
    }

    bool QNarrowCover() const { return QFlag(NARROW_COVER); }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    COVER_TYPE eCoverType;  // 0x0
    unsigned char ucMinCoverHeight;  // 0x4
    unsigned char ucMaxCoverHeight;  // 0x5
    CombatFlagsT<short> Flags;  // 0x6
};

class CombatNavmeshCoverEdge {
public:
    CombatNavmeshCoverEdge(BSNavmesh * apNavmesh, unsigned short ausCoverEdgeIndex, const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex);
    CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle & arEdge);
    CombatNavmeshCoverEdge();
    bool CheckThreatDirection(const NiPoint3 & arThreatLocation) const;
    bool IsDynamic() const;
    const NiPoint3 &QVertex(unsigned int auiIndex) const { return VertexArray[auiIndex]; }
    const BSFastNavmeshEdgeHandle & QEdge() const { return hEdge; }
    const BSNavmesh *QNavmesh() const { return hEdge.pNavMesh; }
    unsigned int QCoverKey() const { return uiCoverKey; }
    unsigned short QCoverEdgeIndex() const { return usCoverEdgeIndex; }
    float GetLength() const { return (VertexArray[0] - VertexArray[1]).Length(); }
protected:
    NiPoint3 VertexArray[2];  // 0x0
    BSFastNavmeshEdgeHandle hEdge;  // 0x18
    unsigned int uiCoverKey;  // 0x30
    unsigned short usCoverEdgeIndex;  // 0x34
};

class CombatCoverEdge {
public:
    CombatCoverEdge(const BSFastNavmeshEdgeHandle & arEdge, unsigned short ausCoverEdgeStartIndex, unsigned short ausCoverEdgeEndIndex, const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex);
    CombatCoverEdge() {}
    bool operator==(const CombatCoverEdge &arCoverEdge) const { return arCoverEdge.uiCoverKey == uiCoverKey; }
    bool operator!=(const CombatCoverEdge &) const;
    const BSNavmeshInfo *QNavmesh() const { return hEdge.pNavMeshInfo; }
    const BSNavmeshEdgeHandle & QEdge() const { return hEdge; }
    unsigned int QCoverKey() const { return uiCoverKey; }
    const NiPoint3 &QVertex(unsigned int auiDirection) const { return VertexArray[auiDirection]; }
    const NiPoint3 & QNormal() const { return Normal; }
    const NiPoint3 & QEdgeVector() const { return EdgeVector; }
    float QLength() const { return fLength; }
    unsigned short QCoverEdgeIndex(unsigned int auiDirection) const { return usCoverEdgeIndexArray[auiDirection]; }
    float GetOffset(const NiPoint3 & arLocation) const;
    float GetOffset(float arLocation) const { return arLocation * fLength; }

    float GetClampedOffset(const NiPoint3 &arLocation) const {
        float foffset = EdgeVector * (arLocation - VertexArray[0]);
        BSClamp(foffset, 0.0f, fLength);
        return foffset;
    }

    NiPoint3 GetLocation(float afOffset) const { return VertexArray[0] + EdgeVector * afOffset; }
    float GetHeading() const { return (-Normal).GetZAngleFromVector(); }
    float GetHeadingDelta(const NiPoint3 & arCoverEdgeLocation, const NiPoint3 & arLocation) const;

    unsigned int GetDirection(float afOffset, const NiPoint3 &arLocation) const {
        return (arLocation - GetLocation(afOffset)).Dot(EdgeVector) > 0.0f;
    }

    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & arspRetNavmesh) const;
    bool IsDynamic() const;
    bool GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char & arucMinCoverHeight, unsigned char & arucMaxCoverHeight) const;
    unsigned char GetCoverHeight(float afOffset) const;
    bool CheckLocationBlocked(const NiPoint3 & arLocation) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSNavmeshEdgeHandle hEdge;  // 0x0
    NiPoint3 VertexArray[2];  // 0x18
    NiPoint3 Normal;  // 0x30
    NiPoint3 EdgeVector;  // 0x3c
    float fLength;  // 0x48
    unsigned int uiCoverKey;  // 0x4c
    unsigned short usCoverEdgeIndexArray[2];  // 0x50
};

class CombatCoverEdgeSegment : public CombatCoverData {
public:
    CombatCoverEdgeSegment(const CombatCoverData & arCoverData, float afLeftOffset, float afRightOffset, float afLeftLOSOffset, float afRightLOSOffset);
    CombatCoverEdgeSegment() {}

    bool operator==(const CombatCoverEdgeSegment &arCoverEdgeSegment) const {
        return arCoverEdgeSegment.eCoverType == eCoverType && arCoverEdgeSegment.fOffsetArray[0] == fOffsetArray[0] &&
               arCoverEdgeSegment.fOffsetArray[1] == fOffsetArray[1];
    }

    bool operator!=(const CombatCoverEdgeSegment &arCoverEdgeSegment) const { return !(*this == arCoverEdgeSegment); }
    float QOffset(unsigned int auiDirection) const { return fOffsetArray[auiDirection]; }
    float QLOSOffset(unsigned int auiDirection) const { return fLOSOffsetArray[auiDirection]; }
    float QCenter() const { return (fOffsetArray[0] + fOffsetArray[1]) * 0.5f; }
    float QLength() const { return fOffsetArray[1] - fOffsetArray[0]; }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fOffsetArray[2];  // 0x8
    float fLOSOffsetArray[2];  // 0x10
};

class CombatCoverEdgeLocation {
public:
    CombatCoverEdgeLocation(unsigned int auiCoverEdgeIndex, unsigned int auiCoverEdgeSegmentIndex, float afCoverOffset);
    unsigned short QCoverEdgeIndex() const { return usCoverEdgeIndex; }
    unsigned short QCoverEdgeSegmentIndex() const { return usCoverEdgeSegmentIndex; }
    float QCoverOffset() const { return fCoverOffset; }
protected:
    unsigned short usCoverEdgeIndex;  // 0x0
    unsigned short usCoverEdgeSegmentIndex;  // 0x2
    float fCoverOffset;  // 0x4
};

class CombatConnectedCoverLocation : public CombatCoverEdgeLocation {
public:
    CombatConnectedCoverLocation(const CombatCoverEdgeLocation & arCoverEdgeLocation, float afDistance, unsigned int auiDirection);
    float QDistance() const { return fDistance; }
    unsigned char QDirection() const { return ucDirection; }
protected:
    float fDistance;  // 0x8
    unsigned char ucDirection;  // 0xc
};

class CombatCoverSearchData {
public:
    enum FLAGS {
        ATTACK = 1,
        HIDE,
        PEEK = 4,
        DISABLE_ENTER_COVER = 256,
        FIND_MULTIPLE_RESVERATIONS = 512,
        STAND = 0x800,
        CAN_ENTER_COVER = 0x10000,
        TARGET_UNKNOWN = 0x20000,
        ALTERNATE_THREAT = 0x40000,
        DEBUG = -2147483648,
    };
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatCoverSearchData(CombatController * apCombatController, CombatFlagsT<int> aFlags, const CombatRange & arOptimalRange, const CombatRange & arMaximumRange);
    CombatCoverSearchData();
    ~CombatCoverSearchData();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }
    float QActorRadius() const { return fActorRadius; }
    float QActorWidth() const { return fActorRadius * 2.0f; }

    float QActorAttackOffset(COVER_TYPE aeCoverType) const {
        return aeCoverType == COVER_HIGH ? fActorHighAttackOffset : fActorLowAttackOffset;
    }

    float QActorSpeed() const { return fActorSpeed; }
    const CombatRange & QOptimalRange() const { return OptimalRange; }
    const CombatRange & QMaximumRange() const { return MaximumRange; }
    const NiPoint3 QActorLocation() const { return ActorLocation; }
    const NiPoint3 & QThreatLocation() const { return ThreatLocation; }
    const NiPoint3 & QThreatAimLocation() const { return ThreatAimLocation; }
    const BSTArray<NiPoint3, BSTArrayHeapAllocator> & QSecondaryThreatArray() const { return SecondaryThreatArray; }
    bool QCanCrouch() const { return ucActorCrouchCoverHeight < ucActorStandCoverHeight; }
    unsigned char QMinCoverHeight() const { return ucActorMinCoverHeight; }
    unsigned char QVeryLowCoverHeight() const { return ucActorVeryLowCoverHeight; }
    unsigned char QLowCoverHeight() const { return ucActorLowCoverHeight; }
    unsigned char QLowNarrowCoverHeight() const { return ucActorLowNarrowCoverHeight; }
    unsigned char QMidCoverHeight() const { return ucActorMidCoverHeight; }
    unsigned char QHighCoverHeight() const { return ucActorHighCoverHeight; }
    unsigned char QCrouchCoverHeight() const { return ucActorCrouchCoverHeight; }
    unsigned char QStandCoverHeight() const;
    unsigned char GetCoverHeight(COVER_TYPE aeCoverType) const;
    const NiPointer<CombatAimController> & QAimController() const;
    COVER_TYPE GetCoverType(unsigned char aucCoverHeight, float afCoverWidth) const;
    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment & arCoverEdgeSegment, float afCoverOffset) const;
    float GetEdgeOffset(const CombatCoverEdgeSegment & arCoverEdgeSegment, unsigned int auiDirection) const;
    static float GetCoverOffset(const CombatCoverEdgeSegment & arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius);
    float GetAttackOffset(const Actor & arActor, ACTOR_STANCE aeStance, const BGSEquipIndex & arEquipIndex) const;
    bool CheckUseEdges(const CombatCoverData & arCoverData) const;
    bool CheckUseEdgeMiddle(const CombatCoverData & arCoverData) const;
    bool CheckUseCoverType(COVER_TYPE aeCoverType) const;
    bool CheckCrouch(const CombatCoverData & arCoverData) const;
    bool CheckRange(const NiPoint3 & arLocation, float afMaxRangeBuffer) const;
    bool CheckSecondaryThreatDistance(const NiPoint3 & arLocation, float afDistance) const;
    bool ShouldCheckAim() const { return spAimController || QFlag(ATTACK); }
    bool CheckAim(const ActorStance & arStance, float afHeading, const NiPoint3 & arAttackLocation) const;
    void ClearAimController();

    void SetThreatLocation(const NiPoint3 &arThreatLocation) {
        ThreatAimLocation += arThreatLocation - ThreatLocation;
        ThreatLocation = arThreatLocation;
        SetFlag(ALTERNATE_THREAT, true);
    }

    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    CombatFlagsT<int> Flags;  // 0x4
    CombatRange OptimalRange;  // 0x8
    CombatRange MaximumRange;  // 0x10
    float fActorRadius;  // 0x18
    float fActorHighAttackOffset;  // 0x1c
    float fActorLowAttackOffset;  // 0x20
    float fActorSpeed;  // 0x24
    unsigned char ucActorMinCoverHeight;  // 0x28
    unsigned char ucActorVeryLowCoverHeight;  // 0x29
    unsigned char ucActorLowCoverHeight;  // 0x2a
    unsigned char ucActorLowNarrowCoverHeight;  // 0x2b
    unsigned char ucActorMidCoverHeight;  // 0x2c
    unsigned char ucActorHighCoverHeight;  // 0x2d
    unsigned char ucActorStandCoverHeight;  // 0x2e
    unsigned char ucActorCrouchCoverHeight;  // 0x2f
    NiPoint3 ActorLocation;  // 0x30
    NiPoint3 ThreatLocation;  // 0x3c
    NiPoint3 ThreatAimLocation;  // 0x48
    BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;  // 0x58
    NiPointer<CombatAimController> spAimController;  // 0x70
};

enum COVER_RESULT {
    COVER_RESULT_NONE,
    COVER_RESULT_OUTSIDE_SEARCH_RADIUS,
    COVER_RESULT_BEHIND_THREAT,
    COVER_RESULT_INVALID_COVER,
    COVER_RESULT_MIDPOINT_OUT_OF_RANGE,
    COVER_RESULT_INVALID_EDGE_DIRECTION,
    COVER_RESULT_OBSTACLE_MOVED,
    COVER_RESULT_CANT_RESERVE,
    COVER_RESULT_OUTSIDE_SEARCH_AREA,
    COVER_RESULT_NO_COVER,
    COVER_RESULT_INVALID_COVER_ANGLE,
    COVER_RESULT_COVER_OUT_OF_RANGE,
    COVER_RESULT_ATTACK_OUT_OF_RANGE,
    COVER_RESULT_THREAT_NEARBY,
    COVER_RESULT_COVER_LOCATION_INVALID,
    COVER_RESULT_ATTACK_LOCATION_INVALID,
    COVER_RESULT_COVER_LOCATION_THREATENED,
    COVER_RESULT_ATTACK_LOCATION_THREATENED,
    COVER_RESULT_THREAT_LOS,
    COVER_RESULT_NO_AIM,
    COVER_RESULT_RESERVATION_FAILED,
    COVER_RESULT_SELECTED,
    COVER_RESULT_COUNT,
};

class CombatCoverSearch : public CombatObject {
public:
    CombatCoverSearch(const CombatCoverSearchData & arSearchData);
    CombatCoverSearch();
    virtual ~CombatCoverSearch();
    const CombatCoverSearchData & QSearchData() const { return SearchData; }
    void StartedSearch();
    void FinishedSearch();
    void FinishedPath();
    void SetCoverLocation(const NiPointer<CombatCoverLocation> & arspCoverLocation);
    void ClearDebugData();
    const CombatCoverEdgeLocation & AddCoverEdgeLocation(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, float afCoverOffset);
    const CombatCoverEdge &QCoverEdge(unsigned int auiIndex) const { return CoverEdgeArray.GetAt(auiIndex); }
    const CombatCoverEdgeSegment &QCoverEdgeSegment(unsigned int auiIndex) const { return CoverEdgeSegmentArray.GetAt(auiIndex); }
    const CombatCoverEdgeLocation &QCoverEdgeLocation(unsigned int auiIndex) const { return CoverEdgeLocationArray.GetAt(auiIndex); }
    unsigned int QCoverEdgeLocationCount() const { return CoverEdgeLocationArray.QSize(); }
#ifdef BETAVERSION
    const NiPointer<CombatCoverSearchDebugData> &QDebugData() const { return spDebugData; }
    void SetDebugData(CombatCoverSearchDebugData *apCoverSearchDebugData) { spDebugData = apCoverSearchDebugData; }
#endif
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation & arCoverEdgeLocation) const;
    bool CheckCoverKey(unsigned int auiCoverKey) const { return CoverKeySet.GetIsElement(auiCoverKey); }
    void AddCoverKey(unsigned int auiCoverKey) { CoverKeySet.AddElement(auiCoverKey); }

    bool CheckCoverLocationKey(unsigned __int64 auiCoverLocationKey) const {
        return CoverLocationKeySet.GetIsElement(auiCoverLocationKey);
    }

    void AddCoverLocationKey(unsigned __int64 auiCoverLocationKey) { CoverLocationKeySet.AddElement(auiCoverLocationKey); }

    void ClearSearchData() {
        CoverEdgeArray.Clear();
        CoverEdgeSegmentArray.Clear();
        CoverEdgeLocationArray.Clear();
        CoverKeySet.Clear();
        CoverLocationKeySet.Clear();
    }

    void SetSearchResult(CombatCoverSearchResult * apResult) { pCoverSearchResult = apResult; }
    void ClearSearchResult();
    BSSpinLock & QResultLock() { return ResultLock; }
    const NiPoint3 & QCoverLocation() const;
    bool GetCoverLocation(NiPoint3 & arCoverLocation) {
        arCoverLocation.x = CoverLocation.x;
        arCoverLocation.y = CoverLocation.y;
        arCoverLocation.z = CoverLocation.z;
        return eResult == COVER_RESULT_SELECTED;
    }
    COVER_RESULT QResult() const;
    void SetResult(COVER_RESULT);
    void SetCurrentLocation(const NiPoint3 & arLocation) {
        CurrentLocation.x = arLocation.x;
        CurrentLocation.y = arLocation.y;
        CurrentLocation.z = arLocation.z;
    }
    const NiPoint3 & QCurrentLocation() const { return CurrentLocation; }
    void SetCurrentDistance(float afCurrentDistance) { fCurrentDistance = afCurrentDistance; }
    float QCurrentDistance() const { return fCurrentDistance; }
    void SetCurrentCoverOffset(float afOffset) { fCurrentCoverOffset = afOffset; }
    const float QCurrentCoverOffset() const { return fCurrentCoverOffset; }
    void SetThreatLocation(const NiPoint3 &arThreatLocation) { SearchData.SetThreatLocation(arThreatLocation); }
    void SetRequest(const CombatPathingRequest * apRequest);
    const CombatPathingRequest * QRequest() const;
    unsigned char QTraversalFlags() const { return pRequest ? pRequest->QTraversalFlags() : 1; }
    void SetSearchArea(CombatPathingSearchArea * apSearchArea);
    const NiPointer<CombatPathingSearchArea> & QSearchArea() const { return spSearchArea; }
    bool CheckSearchArea(const NiPoint3 & arLocation);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoverSearch");
        return uiclassType;
    }
protected:
    CombatCoverSearchData SearchData;  // 0x10
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;  // 0x88
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;  // 0xa0
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;  // 0xb8
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> CoverKeySet;  // 0xd0
    BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy> CoverLocationKeySet;  // 0x100
    CombatCoverSearchResult * pCoverSearchResult;  // 0x130
    const CombatPathingRequest * pRequest;  // 0x138
    NiPointer<CombatPathingSearchArea> spSearchArea;  // 0x140
    COVER_RESULT eResult;  // 0x148
    NiPoint3 CoverLocation;  // 0x14c
    NiPoint3 CurrentLocation;  // 0x158
    float fCurrentDistance;  // 0x164
    float fCurrentCoverOffset;  // 0x168
    BSSpinLock ResultLock;  // 0x16c
#ifdef BETAVERSION
    NiPointer<CombatCoverSearchDebugData> spDebugData;  // 0x188
#endif
};

class CombatCoverSearchResult : public CombatObject {
public:
    CombatCoverSearchResult(CombatCoverSearch * apSearch);
    CombatCoverSearchResult() {}
    virtual ~CombatCoverSearchResult();
    bool GetResult(NiPointer<CombatCoverLocation> & arspCoverLocation);
    void SetResult(const NiPointer<CombatCoverLocation> &arspCoverLocation) { spCoverLocation = arspCoverLocation; }
    void ClearResult() { spCoverLocation = 0; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoverSearchResult");
        return uiclassType;
    }
protected:
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x18
};

class CombatCoverLocation : public CombatObject {
public:
    enum FLAGS {
        CROUCH = 1,
        LEDGE,
        COVER_DIRECTION = 8,
        ON_EDGE = 16,
        VERY_LOW_COVER = 32,
        LOW_COVER = 64,
        HIGH_COVER = 128,
        CAN_CHANGE_STANCE = 256,
        DYNAMIC = 512,
        PARTIAL_COVER = 0x400,
        CAN_ATTACK = 0x800,
        RESERVED = 0x1000,
        ACTIVE = 0x2000,
        ALTERNATE_THREAT = 0x4000,
        INVALID = 0x8000,
    };
    CombatCoverLocation(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearchData & arSearchData, float afCoverOffset);
    CombatCoverLocation() : Flags(0) {}
    virtual ~CombatCoverLocation();
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    const CombatCoverEdge & QCoverEdge() const { return CoverEdge; }
    const CombatCoverEdgeSegment & QCoverEdgeSegment() const { return CoverEdgeSegment; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }
    const NiPoint3 & QCoverLocation() const { return CoverLocation; }
    const NiPoint3 & QAttackLocation() const { return AttackLocation; }

    const NiPoint3 &QCurrentCoverLocation() const {
        return HasCoverStance() ? AttackLocation : CoverLocation;
    }

    const NiPoint3 & QThreatLocation() const { return ThreatLocation; }
    NiPoint3 GetCoverEdgeLocation(float afOffset) const { return CoverLocation + CoverEdge.QEdgeVector() * (afOffset - fCoverOffset); }
    float GetCoverEdgeOffset(const NiPoint3 & arLocation) const { return CoverEdge.GetOffset(arLocation); }
    unsigned int QCoverKey() const { return CoverEdge.QCoverKey(); }
    float QCoverOffset() const { return fCoverOffset; }
    float QAttackOffset() const { return fAttackOffset; }
    ACTOR_STANCE QActorStance() const { return eActorStance; }
    bool QActive() const { return QFlag(ACTIVE); }
    bool HasCoverStance() const { return IsCoverStance(eActorStance); }
    bool QHasAttackLocation() const { return CoverLocation != AttackLocation; }
    bool QNarrowCover() const { return CoverEdgeSegment.QNarrowCover(); }
    bool QPartialCover() const { return QFlag(PARTIAL_COVER); }
    bool QPartialNarrowCover() const { return QFlag(PARTIAL_COVER) && QNarrowCover(); }
    bool QPartialExposedCover() const { return QFlag(PARTIAL_COVER) && !QNarrowCover(); }

    COVER_TYPE QCoverType() const {
        if (QFlag(LEDGE))
            return COVER_LEDGE;
        if (QPartialNarrowCover())
            return COVER_VERY_LOW;
        return QPartialExposedCover() ? COVER_CROUCH : COVER_LOW;
    }

    unsigned char QMinHeight() const;
    unsigned char QMaxHeight() const;
    unsigned char GetCoverHeight() const { return CoverEdge.GetCoverHeight(fCoverOffset); }
    float GetCoverWorldHeight() const { return GetCoverEdgeLocation(fCoverOffset).z + CoverEdge.GetCoverHeight(fCoverOffset); }
    float GetHeadingDelta(const NiPoint3 &arLocation) const { return CoverEdge.GetHeadingDelta(QCurrentCoverLocation(), arLocation); }
    void Initialize(const CombatCoverSearchData & arSearchData, const NiPoint3 & arCoverLocation, const NiPoint3 & arAttackLocation, float afAttackOffset, ACTOR_STANCE aeActorStance);
    void SetCoverLocation(const NiPoint3 & arCoverLocation, float afCoverOffset) {
        CoverLocation.x = arCoverLocation.x;
        CoverLocation.y = arCoverLocation.y;
        CoverLocation.z = arCoverLocation.z;
        fCoverOffset = afCoverOffset;
    }
    void SetAttackLocation(const NiPoint3 & arAttackLocation, float afAttackOffset) {
        AttackLocation.x = arAttackLocation.x;
        AttackLocation.y = arAttackLocation.y;
        AttackLocation.z = arAttackLocation.z;
        fAttackOffset = afAttackOffset;
    }
    void SetCoverEdge(const CombatCoverEdge &arCoverEdge) { CoverEdge = arCoverEdge; }
    bool CheckValid() const;
    bool ReserveCoverLocation();
    void UnreserveCoverLocation();
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoverLocation");
        return uiclassType;
    }
protected:
    CombatCoverEdge CoverEdge;  // 0x10
    CombatCoverEdgeSegment CoverEdgeSegment;  // 0x68
    NiPoint3 CoverLocation;  // 0x80
    NiPoint3 AttackLocation;  // 0x8c
    NiPoint3 ThreatLocation;  // 0x98
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0xa4
    ACTOR_STANCE eActorStance;  // 0xa8
    CombatFlagsT<int> Flags;  // 0xac
    float fCoverOffset;  // 0xb0
    float fAttackOffset;  // 0xb4
    unsigned char ucMinHeight;  // 0xb8
    unsigned char ucMaxHeight;  // 0xb9
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const NiPoint3 & arCoverLocation, unsigned int auiDirection, const NiPoint3 & arThreatLocation);
    static bool CheckCover(const CombatNavmeshSearchNode & arNode, CombatCoverSearch * apCoverSearch);
    static bool CheckCoverEdges(const CombatNavmeshSearchNode & arNode, CombatCoverSearch * apCoverSearch);
protected:
    static bool CheckCoverLocation(const CombatCoverEdge &, const BSTSmallArray<CombatCoverEdgeSegment, 16> &, CombatCoverSearch *);
public:
    static CombatCoverLocation * CheckCoverLocation(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, float afCoverOffset, CombatCoverSearch * apCoverSearch);
    static bool CheckCoverLocation(const CombatNavmeshSearchNode & arNode, CombatCoverSearch * apCoverSearch);
    static bool CheckCoverAngle(const CombatCoverEdge & arCoverEdge, const NiPoint3 & arAttackLocation, const NiPoint3 & arThreatLocation, bool abUseEdge, unsigned int auiDirection, float afAngleOffset);
protected:
    static bool CheckCoverEdge(const CombatNavmeshCoverEdge & arNavmeshEdge, CombatCoverSearch * apCoverSearch);
public:
    static bool CheckCoverEdge(const CombatCoverEdge & arCoverEdge);
    static bool FixCoverEdge(CombatCoverEdge & arCoverEdge);
protected:
    static unsigned int FindConnectedCoverLocations(const CombatNavmeshCoverEdge & arNavmeshEdge, CombatCoverSearch * apCoverSearch, unsigned short ausCoverIndexStart, unsigned short ausCoverIndexEnd, unsigned char aucMinHeight, BSTSmallArray<CombatConnectedCoverLocation, 16> & arConnectedCoverLocationArray);
public:
    static bool FindConnectedCoverLocations(const CombatCoverLocation * apCoverLocation, CombatCoverSearch * apCoverSearch, float afMaxDistance, BSTSmallArray<CombatConnectedCoverLocation, 16> & arConnectedCoverLocationArray);
    static float CalculateReservationWidth(float afActorWidth);
    static float CalculateCoverAttackOffset(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const NiPoint3 & arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3 & arTargetLocation);
    static unsigned short GetCoverIndex(const CombatCoverEdge & arCoverEdge, float afOffset);
    static void GetCoverHeight(const CombatCoverEdge & arCoverEdge, float afStartOffset, float afEndOffset, unsigned char & arucMinHeight, unsigned char & arucMaxHeight);
    static unsigned char GetCoverHeight(const CombatCoverEdge & arCoverEdge, float afOffset);
    static void GetConnectedCoverHeight(const CombatCoverEdge & arStartCoverEdge, float afStartOffset, const CombatCoverEdge & arEndCoverEdge, float afEndOffset, unsigned int auiDirection, unsigned char & arucMinHeight, unsigned char & arucMaxHeight);
    static void SetCoverOffsetData(float & arfCoverOffset, unsigned int auiDirection, bool abEdge);
    static unsigned int GetCoverOffsetDirection(float afCoverOffset);
    static bool GetCoverOffsetEdge(float afCoverOffset);
    static bool CheckLedgeCover(const CombatCoverEdge & arCoverEdge, const NiPoint3 & arCoverLocation, const NiPoint3 & arThreatLocation, float afHeight);
    static float CalculateLedgeCoverDistance(const CombatCoverEdge & arCoverEdge, float afCoverOffset, const NiPoint3 & arThreatLocation, float afHeight);
    static void UpdateCoverLocation(Actor & arActor, CombatCoverLocation & arCoverLocation);
protected:
    static float CalculateCoverLocations(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearchData & arSearchData, float afCoverOffset, NiPoint3 & arCoverLocation, NiPoint3 & arAttackLocation);
public:
    static void CalculateCoverLocations(Actor & arActor, const CombatCoverLocation & arCombatCoverLocation, const ActorStance & arStance, const NiPoint3 & arThreatLocation, float & arfCoverOffset, float & arfAttackOffset, NiPoint3 & arCoverLocation, NiPoint3 & arAttackLocation);
    static unsigned int CalculateCoverKey(unsigned int aiNavmeshID, unsigned short ausCoverIndex);
    static unsigned __int64 CalculateCoverLocationKey(unsigned int auiCoverKey, float afCoverOffset, COVER_TYPE aeCoverType);
protected:
    static bool CheckCoverEdgeSegment(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, CombatCoverSearch * apCoverSearch);
    static void ClipCoverSegment(const CombatCoverEdge & arCoverEdge, float afOffset, unsigned char aucMinHeight, CombatCoverSegment & arSegment);
    static bool FindCoverEdgeSegments(const CombatCoverSearchData & arSearchData, const CombatNavmeshCoverEdge & arNavmeshEdge, CombatCoverEdge & arCoverEdge, BSTSmallArray<CombatCoverEdgeSegment, 16> & arCoverEdgeSegmentArray);
    static void AdjustCoverLocations(const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearchData & arSearchData, NiPoint3 & arCoverLocation, NiPoint3 & arAttackLocation);
    static bool CheckThreatLOS(BSPathingLocation & arCoverLocation, const BSTArray<NiPoint3, BSTArrayHeapAllocator> & arThreatLocation);
    static bool CheckThreatLOS(BSPathingLocation & arCoverLocation, const NiPoint3 & arThreatLocation);
    static AITimeStamp GetDynamicCoverUpdateTimeStamp(const BSNavmesh * apNavmesh, unsigned short ausTriangle);
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    enum GOAL_INDEX {
        CHECK_COVER,
        CHECK_EDGE,
        CHECK_LOCATION,
    };
    CombatPathingGoalPolicyFindCover(CombatCoverSearch * apCoverSearch) : spCoverSearch(apCoverSearch) {}
    CombatPathingGoalPolicyFindCover() {}
    void SetCoverSearch(CombatCoverSearch *apCoverSearch) { spCoverSearch = apCoverSearch; }

    void Setup(CombatNavmeshSearch *apSearch) {
        pSearch = apSearch;
        spCoverSearch->SetRequest(apSearch->QRequest().GetPtr());
    }

    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode & arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode & arNode) const;
    bool GetGoalLocation(NiPoint3 &arGoalLocation) const { return spCoverSearch->GetCoverLocation(arGoalLocation); }
    void StartSearch(CombatNavmeshSearch *) { spCoverSearch->StartedSearch(); }
#ifdef BETAVERSION
    void FinishSearch(CombatNavmeshSearch *) { spCoverSearch->FinishedSearch(); }
#else
    void FinishSearch(CombatNavmeshSearch *) {}
#endif
    void FinishPath(CombatPathBuilder *) { spCoverSearch->FinishedPath(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindCover");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x8
};

class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation * apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
    CombatEnterCoverPathController();
    virtual void Start(CombatPath * apPath);
    virtual void Update(CombatPath * apPath);
    virtual void Finish(CombatPath * apPath);
    virtual void Fail(CombatPath * apPath);
    void SetDisableAimController(CombatAimController * apDisableAimController);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatEnterCoverPathController");
        return uiclassType;
    }
protected:
    bool EnterCoverLocation(Actor * apActor, CombatPath * apPath);
    bool HasEnteredCover() const { return fEnterCoverDistance < 0.0f; }
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x18
    NiPointer<CombatAimController> spDisableAimController;  // 0x20
    NiPointer<CombatPathingTweener> spTweener;  // 0x28
    float fEnterCoverDistance;  // 0x30
    float fEnterCoverTweenTime;  // 0x34
    float fCoverSprintDistanceMin;  // 0x38
    float fCoverSprintDistanceMax;  // 0x3c
};

class CombatMantlePathController : public CombatPathController {
public:
    CombatMantlePathController(CombatCoverLocation *apCoverLocation = nullptr);
    virtual ~CombatMantlePathController();
    virtual void Start(CombatPath * apPath);
    virtual void Update(CombatPath * apPath);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMantlePathController");
        return uiclassType;
    }
protected:
    BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> CollisionQueryArray;  // 0x18
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x30
};

class CombatCoverSearchDebugData : public CombatObject {
public:
    struct EdgeData {
        EdgeData(const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex, float afHeight, unsigned int auiCoverType, COVER_RESULT aeResult);
        EdgeData() {}
        NiPoint3 VertexArray[2];  // 0x0
        float fHeight;  // 0x18
        unsigned int uiCoverType;  // 0x1c
        COVER_RESULT eResult;  // 0x20
    };
#ifdef BETAVERSION
    CombatCoverSearchDebugData();
    virtual ~CombatCoverSearchDebugData();
#endif
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoverSearchDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void AddResult(const CombatNavmeshCoverEdge &arNavmeshEdge, COVER_RESULT aeResult);
    void AddResult(const CombatCoverEdge &arCoverEdge, const CombatCoverEdgeSegment &arCoverEdgeSegment, COVER_RESULT aeResult);
    void AddResult(const CombatCoverEdge &arCoverEdge, const CombatCoverEdgeSegment &arCoverEdgeSegment, float afCoverOffset,
                   float afCoverOffsetSize, COVER_RESULT aeResult);

    unsigned int QEdgeCount() const { return ResultArray.QSize(); }
    const CombatCoverSearchDebugData::EdgeData &QEdgeData(unsigned int auiIndex) const { return ResultArray.GetAt(auiIndex); }
    CombatCoverSearchDebugData::EdgeData &QEdgeData(unsigned int auiIndex) { return ResultArray[auiIndex]; }
    void RemoveEdgeData(unsigned int auiIndex) { ResultArray.Remove(auiIndex); }

    const NiPointer<CombatCoverSearch> &QCoverSearch() const { return spCoverSearch; }
    const NiPointer<CombatPathingDebugData> &QPathingDebugData() const { return spPathingDebugData; }
    void SetPathingDebugData(CombatPathingDebugData *apPathingDebugData);
    const BSFixedString &QName() const;

    // True if no edge was selected.
    bool GetFailed() const {
        return !IsInArray(ResultArray, COVER_RESULT_SELECTED,
                          [](const CombatCoverSearchDebugData::EdgeData &arEdgeData, COVER_RESULT aeResult) { return arEdgeData.eResult == aeResult; });
    }
#endif

protected:
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x10
    NiPointer<CombatPathingDebugData> spPathingDebugData;  // 0x18
    NiPointer<CombatPathingSearchArea> spSearchArea;  // 0x20
    BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator> ResultArray;  // 0x28
    NiPoint3 ThreatLocation;  // 0x40
    NiPoint3 ThreatAimLocation;  // 0x4c
#ifdef BETAVERSION
public:
    void SetCoverSearch(CombatCoverSearch *apCoverSearch);
    void SetSearchArea(CombatPathingSearchArea *apSearchArea);
    const NiPointer<CombatPathingSearchArea> &QSearchArea() const;
    const NiPoint3 &QThreatLocation() const;
    const NiPoint3 &QThreatAimLocation() const;
#endif
};
