#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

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
template <class T, class U> class BSTSet;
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    LoadedAreaBound();
    virtual ~LoadedAreaBound();
    void Update(TESObjectCELL * apCell, GridCellArray * apCellGrid);
    void Clear();
    static void InitSDM();
    static void KillSDM();
    static const NiPoint3 & QMaxExtent();
    static const NiPoint3 & QMinExtent();
    void RecomputeBounds();
protected:
    void Create(TESObjectCELL & arCell, const hkAabb & arboundAABB);
    void CheckForDynamicBodiesOutsideBound();
    void WarpBodiesNotOverlappingBound(const hkAabb & boundAABB);
    bool WarpPhysicsBody(const hknpBSWorld & arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId> & arWarpedBodiesA);
    void WarpBody(hknpBodyId & arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator> & arWarpedBodyIds);
    void WarpActor(Actor * apActor, const hkAabb & arBodyAabb);
    void FindWarpLocation(TESObjectREFR * apRef, const NiPoint3 & arCurLoc, NiPoint3 & arWarpLoc, const hkAabb & arBodyAabb);
    bool GetBoundFromCell(TESObjectCELL * apCell, GridCellArray * apCellGrid, hkAabb & arBound);
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput & arInput, const hknpEvent & arEvent);
    static void BroadphaseExit(const hknpEventHandlerInput &, const hknpEvent &);
    hkVector4f ComputeSpeedReflector(const hknpBodyId & arBoundId) const;
    static bhkNPCollisionObject * pBoundCollisionsAS[6];
    static BSTArray<BSTTuple<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator> HitListS;
    static BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> BroadphaseExitSet;
    static NiPoint3 MaxExtent;
    static NiPoint3 MinExtent;
    hkAabb LoadedBounds;  // 0x10
    TESObjectCELL * pCurrentCell;  // 0x30
    hknpBSWorld * pWorld;  // 0x38
    bool bRecomputeBounds;  // 0x40
};
