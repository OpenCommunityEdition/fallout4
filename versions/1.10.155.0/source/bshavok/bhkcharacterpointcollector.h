#pragma once
#include "bshavok/bhknpcollisionobject.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class BSTArrayHeapAllocator;
class bhkCharacterPointCollector;
class bhkNPCollisionObject;
class bhkWorld;

class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    enum ContactFeatureType {
        CONTACTFEATURE_INVALID,
        CONTACTFEATURE_FACE,
        CONTACTFEATURE_NONFACE,
        CONTACTFEATURE_MAX_ID,
    };
    enum bhkCollisionObjectState {
        COLLISION_OBJECT_NEW,
        COLLISION_OBJECT_REMOVED,
        COLLISION_OBJECT_UNTOUCHED,
    };
    struct CollisionData {
        CollisionData() : eColState(COLLISION_OBJECT_NEW) {}
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiPointer<bhkNPCollisionObject> spColObj;
    };
    struct CollisionHandlerFunc {
        BSContainer::ForEachResult operator()(CollisionData &arData);
    };
    struct FindBodyIdCollisionFunc {
        bool operator()(const CollisionData &arData, const hknpBodyId &arBodyId) const;
    };
    bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld *apWorld, bhkCharacterPointCollector *apStartCollector);
    virtual ~bhkCharacterPointCollector();
    void addHit(const hknpCollisionResult &arEvent, bool abFilterEdgeHitsOnAdd);
    virtual void addHit(const hknpCollisionResult &arEvent);
    virtual void reset();
    void setCharBody(hknpBodyId aCharBodyId);
    void handleCollisions();
    void setWorld(bhkWorld *apWorld) { pWorld = apWorld; }
    void GatherCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> &arColObjA) const;
    void ClearCollisionData();
    void filterOutEdgeHits();
private:
    static bool causesRejection(const hknpCollisionResult &arPointA, const hknpCollisionResult &arPointB);
    hknpBodyId CharBodyId;
    const bhkCharacterPointCollector *pStartCollector;
    const bhkWorld *pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
};
