#pragma once
#include "bshavok/bhkallocator.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

class Actor;
class BSTArrayHeapAllocator;
class GridCellArray;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class bhkNPCollisionObject;
class hkVector4f;
class hknpBSWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T, class U> class BSTArray;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> class hkArray;
template <class T, class U> struct BSTTuple;
template <class T> class hkLocalArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class LoadedAreaBound : public NiRefObject {
public:
    enum BoundSides {
        BOTTOM,
        TOP,
        SIDE1,
        SIDE2,
        SIDE3,
        SIDE4,
        NUM_BOUNDS,
    };
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    LoadedAreaBound();
    virtual ~LoadedAreaBound();
    void Update(TESObjectCELL *apCell, GridCellArray *apCellGrid);
    void Clear();
    static void InitSDM();
    static void KillSDM();
    static const NiPoint3 &QMaxExtent() { return MaxExtent; }
    static const NiPoint3 &QMinExtent() { return MinExtent; }
    void RecomputeBounds() { bRecomputeBounds = true; }
protected:
    void Create(TESObjectCELL &arCell, const hkAabb &arboundAABB);
    void CheckForDynamicBodiesOutsideBound();
    void WarpBodiesNotOverlappingBound(const hkAabb &boundAABB);
    bool WarpPhysicsBody(const hknpBSWorld &arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId> &arWarpedBodiesA);
    void WarpBody(hknpBodyId &arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator> &arWarpedBodyIds);
    void WarpActor(Actor *apActor, const hkAabb &arBodyAabb);
    void FindWarpLocation(TESObjectREFR *apRef, const NiPoint3 &arCurLoc, NiPoint3 &arWarpLoc, const hkAabb &arBodyAabb);
    bool GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound);
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput &arInput, const hknpEvent &arEvent);
    static void BroadphaseExit(const hknpEventHandlerInput &, const hknpEvent &);
    hkVector4f ComputeSpeedReflector(const hknpBodyId &arBoundId) const;
    static bhkNPCollisionObject *pBoundCollisionsAS[6];
    static BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator> HitListS;
    static BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> BroadphaseExitSet;
    static NiPoint3 MaxExtent;
    static NiPoint3 MinExtent;
    hkAabb LoadedBounds;
    TESObjectCELL *pCurrentCell;
    hknpBSWorld *pWorld;
    bool bRecomputeBounds;
};
