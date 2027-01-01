#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometryConstructor;
class BSPathingDebugManager;
class BSPathingLocation;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingDebugManager : public BSTSingletonSDM<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct GoalDebugGeometryInfo {
        GoalDebugGeometryInfo(const NiPoint3A & arLocation, const NiColorA & arGoalColor, const NiColorA & arGoalAngleColor, const float aRadius, const float aGoalAngle, const float aGoalAngleTolerance, const bool aSoftGoal, const bool aFaceTargetAtGoal);
        GoalDebugGeometryInfo();
        NiPoint3A Location;  // 0x0
        NiColorA GoalColor;  // 0x10
        NiColorA GoalAngleColor;  // 0x20
        float fRadius;  // 0x30
        float fGoalAngle;  // 0x34
        float fGoalAngleTolerance;  // 0x38
        bool bSoftGoal;  // 0x3c
        bool bFaceTargetAtGoal;  // 0x3d
    };
    struct PathDebugGeometryInfo {
        PathDebugGeometryInfo(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath, const NiColorA & arColor, const float aActorRadius);
        PathDebugGeometryInfo();
        BSScrapArray<BSPathingLocation> NodeLocations;  // 0x0
        BSScrapArray<NiPoint3> NodeTangents;  // 0x20
        NiColorA Color;  // 0x40
        float fActorRadius;  // 0x50
    };
    BSPathingDebugManager();
    ~BSPathingDebugManager();
    void Update();
    void SetDebugRendering(bool abOnOff);
    bool QDebugRendering() const;
    NiPointer<NiNode> & QRootDrawNode();
    const NiPointer<NiNode> & QRootDrawNode() const;
    NiPointer<NiNode> & QZBiasedRootDrawNode();
    const NiPointer<NiNode> & QZBiasedRootDrawNode() const;
    float QZBias() const;
    void AddGeometry(const NiPointer<NiNode> & aspNode, bool abZBiased);
    void AddLODGeometry(const NiPointer<NiNode> & aspNode);
    void RemoveGeometry(const NiPointer<NiNode> & aspNode);
    bool QShouldDrawDebugGeometry(unsigned int aNumericID);
    void RemoveAllGeometry();
    void CreateGoal(const BSPathingDebugManager::GoalDebugGeometryInfo & arGoalInfo, BSGeometryConstructor & arConstructor) const;
    void CreatePath(const BSPathingDebugManager::PathDebugGeometryInfo & arPathInfo, BSGeometryConstructor & arConstructor) const;
    void AddAlphaAndShaderProperty(NiPointer<NiNode> & aspNode);
    void AddNoLightingPropertyRecurse(NiPointer<NiAVObject> & aspObject);
private:
    void CreateRootNodes();
    void DestroyRootNodes();
    void UpdateCurrentRenderingActor();
    NiPointer<NiNode> spRootDrawNode;  // 0x8
    NiPointer<NiNode> spZBiasedRootDrawNode;  // 0x10
    float fZBias;  // 0x18
    unsigned int CurrentlyRenderingActor;  // 0x1c
    bool bRenderingDebugGeometry;  // 0x20
    BSSpinLock AttachDetachSpinLock;  // 0x24
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> spNodesToAttachA;  // 0x30
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> spZBiasedNodesToAttachA;  // 0x48
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> spLODNodesToAttachA;  // 0x60
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> spNodesToDetachA;  // 0x78
};
