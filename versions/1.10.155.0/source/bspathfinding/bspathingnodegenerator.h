#pragma once
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingNode;
class BSPathingRequest;
class NiPoint3;
class PathSmootherAddNodeForLargeZDeltaFunctor;
class PathSmootherAddNodeForWaterPath;
struct AngleSinCosArc;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;
struct GenerateNodeForArcParameters;
struct IPathingNodeGenerator;
struct ISmoothingRayValidator;
template <class T> class BSScrapArray;

struct ISmoothingRayValidator {
    virtual ~ISmoothingRayValidator();
    virtual bool ValidateZDelta(const BSPathSmootherPOV &, const BSPathSmootherPOV &) = 0;
    virtual bool ValidateCastResult(const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &) = 0;
private:
    ISmoothingRayValidator(const ISmoothingRayValidator &);
public:
    ISmoothingRayValidator() {}
private:
    const ISmoothingRayValidator & operator=(const ISmoothingRayValidator &);
};

struct GroundPathRayValidator : public ISmoothingRayValidator {
    GroundPathRayValidator(const BSPathingRequest & arRequest);
    virtual bool ValidateZDelta(const BSPathSmootherPOV & arParentPOV, const BSPathSmootherPOV & arThisPOV);
    virtual bool ValidateCastResult(const BSPathSmootherPOV & arDestinationPOV, const BSFastNavmeshEdgeLocation & arCastEndLocation);
private:
    float fGoalZDelta;  // 0x8
};

struct WaterPathRayValidator : public ISmoothingRayValidator {
    WaterPathRayValidator();
    virtual bool ValidateZDelta(const BSPathSmootherPOV &, const BSPathSmootherPOV &);
    virtual bool ValidateCastResult(const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &);
};

class PathSmootherAddNodeForLargeZDeltaFunctor {
    PathSmootherAddNodeForLargeZDeltaFunctor(const PathSmootherAddNodeForLargeZDeltaFunctor &);
public:
    PathSmootherAddNodeForLargeZDeltaFunctor(BSScrapArray<BSPathingNode> & arOutNodes, const BSFastNavmeshEdgeLocation & arStart, const BSFastNavmeshEdgeLocation & arEnd, const NiPoint3 & arUnitDelta, float afActorRadius, float afActorHeight, bool abCanFloat);
    bool operator()(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE);
    bool GenerateLocationsAndTangents();
private:
    const PathSmootherAddNodeForLargeZDeltaFunctor & operator=(const PathSmootherAddNodeForLargeZDeltaFunctor &);
    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x0
    const BSFastNavmeshEdgeLocation & rStart;  // 0x20
    const BSFastNavmeshEdgeLocation & rEnd;  // 0x28
    const NiPoint3 & rUnitDelta;  // 0x30
    float fActorRadius;  // 0x38
    bool bCanFloat;  // 0x3c
    float fMaxDistanceFromNavmesh;  // 0x40
    BSScrapArray<BSPathingNode> & rOutNodes;  // 0x48
};

class PathSmootherAddNodeForWaterPath {
    PathSmootherAddNodeForWaterPath(const PathSmootherAddNodeForWaterPath &);
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3 & arPointOnPlane, const NiPoint3 & arPlaneNormal, BSScrapArray<BSPathingNode> & arOutNodes, const BSFastNavmeshEdgeLocation & arStart, const BSFastNavmeshEdgeLocation & arEnd, const NiPoint3 & arUnitDelta, float afActorRadius, float afActorHeight);
    bool operator()(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE);
    bool GenerateLocationsAndTangents();
private:
    const PathSmootherAddNodeForWaterPath & operator=(const PathSmootherAddNodeForWaterPath &);
    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x0
    const BSFastNavmeshEdgeLocation & rStart;  // 0x20
    const BSFastNavmeshEdgeLocation & rEnd;  // 0x28
    const NiPoint3 & rUnitDelta;  // 0x30
    float fActorRadius;  // 0x38
    float fMaxDistanceFromNavmesh;  // 0x3c
    const NiPoint3 & rPointOnPlane;  // 0x40
    const NiPoint3 & rPlaneNormal;  // 0x48
    BSScrapArray<BSPathingNode> & rOutNodes;  // 0x50
};

struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation & arLocation, const NiPoint3 & arTangent);
    virtual bool GenerateNodesForArc(const AngleSinCosArc &, const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &) = 0;
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &) = 0;
private:
    IPathingNodeGenerator(const IPathingNodeGenerator & arOutNodes);
protected:
    IPathingNodeGenerator(BSScrapArray<BSPathingNode> & arOutNodes);
private:
    const IPathingNodeGenerator & operator=(const IPathingNodeGenerator &);
protected:
    BSScrapArray<BSPathingNode> & rOutNodes;  // 0x8
};

struct GenerateNodeForArcParameters {
    GenerateNodeForArcParameters();
    float fMinThresholdAngle;  // 0x0
    float fMinThresholdRadius;  // 0x4
    float fMaxThresholdAngle;  // 0x8
    float fStepAngle;  // 0xc
};

struct GroundPathPathingNodeGenerator : public IPathingNodeGenerator {
    GroundPathPathingNodeGenerator(const BSPathingRequest & arRequest, const GenerateNodeForArcParameters & arArcParameters, BSScrapArray<BSPathingNode> & arOutNodes);
    virtual bool GenerateNodesForArc(const AngleSinCosArc & arArc, const BSPathSmootherPOV & arPOV, const BSFastNavmeshEdgeLocation & arEntryLocation, const BSFastNavmeshEdgeLocation & arExitLocation);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation & arExitLocation, const BSFastNavmeshEdgeLocation & arEntryLocation);
private:
    const GenerateNodeForArcParameters & rArcParameters;  // 0x10
    float fActorRadius;  // 0x18
    float fActorHeight;  // 0x1c
    bool bCanFloat;  // 0x20
};

struct WaterPathPathingNodeGenerator : public IPathingNodeGenerator {
    WaterPathPathingNodeGenerator(const BSPathingRequest & arRequest, const GenerateNodeForArcParameters & arArcParameters, const NiPoint3 & arPlaneOrigin, const NiPoint3 & arPlaneNormal, BSScrapArray<BSPathingNode> & arOutNodes);
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation & arLocation, const NiPoint3 & arTangent);
    virtual bool GenerateNodesForArc(const AngleSinCosArc & arArc, const BSPathSmootherPOV & arPOV, const BSFastNavmeshEdgeLocation & arEntryLocation, const BSFastNavmeshEdgeLocation & arExitLocation);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation & arExitLocation, const BSFastNavmeshEdgeLocation & arEntryLocation);
private:
    const GenerateNodeForArcParameters & rArcParameters;  // 0x10
    float fActorRadius;  // 0x18
    float fActorHeight;  // 0x1c
    NiPoint3 PlaneOrigin;  // 0x20
    NiPoint3 PlaneNormal;  // 0x2c
};
