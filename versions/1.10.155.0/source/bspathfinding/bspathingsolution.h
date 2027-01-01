#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshsearchdata.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingSpline;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class NiPoint3;
class NiPoint3A;
struct DistanceFromPointToPathInfo;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct DistanceFromPointToPathInfo {
    DistanceFromPointToPathInfo() :
        PointOnPath(NiPoint3::INFINITY_POINT3),
        fDistanceToPath(FLT_MAX),
        fDistanceToPathXY(FLT_MAX),
        fDistanceToStart(FLT_MAX),
        fDistanceToGoal(FLT_MAX) {
    }
    NiPoint3 PointOnPath;  // 0x0
    float fDistanceToPath;  // 0xc
    float fDistanceToPathXY;  // 0x10
    float fDistanceToStart;  // 0x14
    float fDistanceToGoal;  // 0x18
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    typedef BSTArrayHeapAllocator AllocType;
    BSPathingSolution(const BSPathingSolution & arPath);
    BSPathingSolution();
    ~BSPathingSolution();
    void Read(BSPathingStreamRead & arStream);
    void Write(BSPathingStreamWrite & arStream) const;
    unsigned int GetType() const;
    static unsigned int GetClassType();
    void Clear();
    bool IsValid() const;
    bool IsIncomplete() const { return bIncompletePath; }
    unsigned int GetVirtualNodeCount() const { return VirtualPathingNodes.QSize(); }
    const BSVirtualPathingNode * GetVirtualNode(unsigned int aiIndex) const { return &VirtualPathingNodes[aiIndex]; }
    BSVirtualPathingNode * GetVirtualNode(unsigned int aiIndex) { return &VirtualPathingNodes[aiIndex]; }
    const BSVirtualPathingNode * GetFirstVirtualNode() const;
    BSVirtualPathingNode * GetFirstVirtualNode() { return &VirtualPathingNodes[0]; }
    const BSVirtualPathingNode * GetLastVirtualNode() const;
    BSVirtualPathingNode * GetLastVirtualNode() { return &VirtualPathingNodes[VirtualPathingNodes.QSize() - 1]; }
    const BSVirtualPathingNode * GetFirstLoadedVirtualNode() const;
    const BSVirtualPathingNode * GetLastLoadedVirtualNode() const;
    bool QFirstVirtualNodeLoaded() const { return iFirstLoadedVirtualNodeIndex == 0; }
    bool QLastVirtualNodeLoaded() const { return iLastLoadedVirtualNodeIndex == VirtualPathingNodes.QSize() - 1; }
    unsigned int GetNodeCount() const { return CurrentPathingNodes.QSize(); }
    const BSPathingNode * GetNode(unsigned int aiIndex) const { return &CurrentPathingNodes[aiIndex]; }
    BSPathingNode * GetNode(unsigned int aiIndex) { return &CurrentPathingNodes[aiIndex]; }
    const BSPathingNode * GetFirstNode() const {
        if (CurrentPathingNodes.QSize() == 0)
            return nullptr;
        else
            return &CurrentPathingNodes[0];
    }
    BSPathingNode * GetFirstNode() {
        if (CurrentPathingNodes.QSize() == 0)
            return nullptr;
        else
            return &CurrentPathingNodes[0];
    }
    const BSPathingNode * GetLastNode() const {
        if (CurrentPathingNodes.QEmpty())
            return nullptr;
        else
            return &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1];
    }
    BSPathingNode * GetLastNode() {
        if (CurrentPathingNodes.QSize() == 0)
            return nullptr;
        else
            return &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1];
    }
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);
    int GetFirstLoadedVirtualNodeIndex() const { return iFirstLoadedVirtualNodeIndex; }
    int GetLastLoadedVirtualNodeIndex() const { return iLastLoadedVirtualNodeIndex; }
    void ClearCurrentDetailedPath();
    float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
    float ComputeVirtualPathLength() const;
    float ComputeVirtualDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
    float ComputeDetailedPathLength() const;
    float ComputeTotalPathLength() const;
    float ComputeSplineLength(int aiNodeIndex) const;
    float ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
    float ComputeDistanceToNode(unsigned int aiNode) const;
    float ComputeDistanceBetweenNodes(unsigned int auiNode1, unsigned int auiNode2) const;
    float ComputeDistanceToParameter(float afParameter) const;
    bool ComputeLocationFromParameter(float afCurrentSplineParameter, NiPoint3A & arOutLoc) const;
    bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward, float & arfNewSplineT, NiPoint3A & arNewPoint, float afTolerance) const;
    bool FindPointOnPathOnCylinder(const NiPoint3 & arCylinderCenter, float afCylinderRadius, float afCylinderHalfHeight, float afCurrentParameter, bool abForward, float & arfNewSplineT, NiPoint3 & arNewPoint, float afTolerance);
    bool FindTangentOnPath(float afCurrentParameter, NiPoint3 & arReturnTangent) const;
    bool FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A & arReturnTangent, NiPoint3A & arReturnAcceleration) const;
    void FindClosestPointOnPath(const NiPoint3 & arPoint, float afMinParameter, float & arfReturnParameter, NiPoint3 & arReturnPoint);
    void FindClosestPointOnPath(const NiPoint3 &, NiPoint3 &);
    void FindClosestPointOnPathXY(const NiPoint3 & arPoint, float afMinParameter, float & arfReturnParameter, NiPoint3 & arReturnPoint);
    bool FindClosestPointOnVirtualPath(BSPathingLocation & arLocation, BSPathingLocation & arRetClosestPoint, float & arfRetParameter);
    float GetSplineParametersFromPercentage(float afPathPercent, float afPathLength, unsigned int & ariOutNodeIndex) const;
    void GetPrevAndNextNodeIndex(float afParameter, int & airRetPrevIndex, int & airRetNextIndex) const;
    void ComputeApproxLocationForDistance(float afDistanceTraveled, NiPoint3 & arRetPoint) const {
        float fParameter;
        ComputeApproxLocationForDistance(0.0f, afDistanceTraveled, fParameter, arRetPoint);
    }
    void ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float & arfNewParameter, NiPoint3 & arRetPoint) const;
    bool ComputeApproxLocationForParameter(float afParameter, BSPathingLocation & arRetLocation) const;
    bool FindPointOnVirtualPath(float afCurrentParameter, float afDist, bool abForward, float & arfOutNewParameter, BSPathingLocation & arOutLocation) const;
    void CopyTo(BSPathingSolution * apDest) const;
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation & arLocation, DistanceFromPointToPathInfo & arRetInfo);
    float FindMaximumSpeedAtParameter(const float aCurrentYawAngleC, const float aParameterC, const float aParameterDistanceC, const float aCurrentRotSpeedC, const float aRotationAccelerationC, const float aMaxRotationSpeedC);
    float FindMaximumSpeedAtDistanceAheadOfParameter(const float aParameterC, const float aParameterDistanceC, const float aCurrentRotSpeedC, const float aRotationAccelerationC, const float aMaxRotationSpeedC);
    float FindMinimumTurnRadius(float afParameter, float afMaxLookAheadDistance);
    void PrintDebugText(IDebugText * apDebugText);
    void PresizeVirtualPathingNodes(unsigned int auiSize);
    unsigned int AddVirtualPathingNode(const BSPathingLocation & arLocation, unsigned char aucFlags) {
        return VirtualPathingNodes.Add(arLocation, aucFlags);
    }
    unsigned int AddVirtualPathingNode(const BSPathingLocation & arLocation, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aucFlags);
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo * apNavMeshInfo, const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    unsigned int AddVirtualPathingNode(const NiPoint3 & arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & aucFlags);
    unsigned int AddVirtualPathingNode(const NiPoint3 & arLocation, const BSNavmeshInfo * aucFlags);
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo * apNavMeshInfo) { return VirtualPathingNodes.Add(apNavMeshInfo); }
    unsigned int AddVirtualPathingNode(const BSPathingLocation & apNavMeshInfo) { return VirtualPathingNodes.Add(apNavMeshInfo); }
    void PresizePathingNodes(unsigned int auiSize);
    unsigned int AddPathingNode(const BSPathingNode & arNode) { return CurrentPathingNodes.Add(arNode); }
    unsigned int AddPathingNode(const BSPathingLocation &, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &);
    unsigned int AddPathingNode(const BSPathingLocation & arLocation, const NiPoint3 & arTangent);
    unsigned int InsertPathingNode(const unsigned int auiIndex, const BSPathingNode & arNode);
    void RemoveNode(unsigned int aiIndex) { CurrentPathingNodes.Remove(aiIndex, 1); }
    void RemoveLastNode() { CurrentPathingNodes.Remove(CurrentPathingNodes.QSize() - 1, 1); }
    void ClearCurrentPathingNodes();
    unsigned int GetPreviousNodeCount() const;
    const BSPathingNode * GetPreviousNode(unsigned int aiIndex) const;
    BSPathingNode * GetPreviousNode(unsigned int aiIndex);
    unsigned int AddPreviousPathingNode(const BSPathingLocation & arLocation, const NiPoint3 & arTangent);
    void ClearPreviousPathingNodes() {}
    void SetIncomplete(bool abIncomplete) { bIncompletePath = abIncomplete; }
    void SetRequestGoalUnused(bool abValue) { bRequestGoalUnused = abValue; }
    bool QRequestGoalUnused() const { return bRequestGoalUnused; }
    void SetGoalRadius(float afValue) { fGoalRadius = afValue; }
    float QGoalRadius() const { return fGoalRadius; }
    void MakeSplineForNodes(unsigned int auiFirstNodeIndex, BSPathingSpline & arOutSpline) const;
    void SmoothHeights(const BSPathingRequest * apRequest);
    void SpliceStart(const float afSplicePoint, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPreviousSolution, const bool aLockGoalTangent);
    void TrimPath(float arLocation);
    void TrimPath(const NiPoint3 & arLocation);
private:
    unsigned int GetVirtualPathingNodeIndex(const BSVirtualPathingNode * apVirtualNode) const;
    unsigned int GetPathingNodeIndex(const BSPathingNode *) const;
#ifdef BETAVERSION
public:
    BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator> DebugSearchData;
    BSPathSmootherPOVDebugData SmoothingDebugData;
private:
#endif
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;  // 0x8
    int iFirstLoadedVirtualNodeIndex;  // 0x88
    int iLastLoadedVirtualNodeIndex;  // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;  // 0x90
#ifdef BETAVERSION
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PreviousPathingNodes;
#endif
    float fGoalRadius;  // 0xa8
    bool bIncompletePath;  // 0xac
    bool bRequestGoalUnused;  // 0xad
};
