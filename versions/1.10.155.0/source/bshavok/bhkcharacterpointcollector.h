#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
        CollisionData();
        bhkCharacterPointCollector::bhkCollisionObjectState eColState;  // 0x0
        hknpCollisionResult Point;  // 0x10
        NiPointer<bhkNPCollisionObject> spColObj;  // 0x70
    };
    struct CollisionHandlerFunc {
        BSContainer::ForEachResult operator()(bhkCharacterPointCollector::CollisionData & arData);
    };
    struct FindBodyIdCollisionFunc {
        bool operator()(const bhkCharacterPointCollector::CollisionData & arData, const hknpBodyId & arBodyId) const;
    };
    bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld * apWorld, bhkCharacterPointCollector * apStartCollector);
    virtual ~bhkCharacterPointCollector();
    void addHit(const hknpCollisionResult & arEvent, bool abFilterEdgeHitsOnAdd);
    virtual void addHit(const hknpCollisionResult & arEvent);
    virtual void reset();
    void setCharBody(hknpBodyId aCharBodyId);
    void handleCollisions();
    void setWorld(bhkWorld * apWorld);
    void GatherCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> & arColObjA) const;
    void ClearCollisionData();
    void filterOutEdgeHits();
private:
    static bool causesRejection(const hknpCollisionResult & arPointA, const hknpCollisionResult & arPointB);
    hknpBodyId CharBodyId;  // 0x3f0
    const bhkCharacterPointCollector * pStartCollector;  // 0x3f8
    const bhkWorld * pWorld;  // 0x400
    BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;  // 0x408
};
