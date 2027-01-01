#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "havok_base.h"

// @f4 0x141756dd0
// hknpDeactivationManager::addInactiveBody   hknpdeactivationmanager.cpp:940
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141756de0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE,
    ACTIVATE_ON_CONTACT = 16
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testLowFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (selected & static_cast<hkUint8>(selected)) != 0;
  }
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};
class hknpBodyManager {
public:
  class hknpWorld *m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant>
      m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;

  hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  void setFromBody(const hknpBody &body) {
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
  }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  virtual void filterBodyPairs();
  virtual void filterBodyPair();
  virtual bool isCollisionEnabled(int, const hknpQueryFilterData &, const hknpBody &) const;
  virtual bool isCollisionEnabled(int, unsigned char) const;
};
class hknpModifierManager {
public:
  char m_modifiersAndDetectors[0x5e8];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
namespace hknpBSBroadPhaseConfigUtil {
unsigned char getBroadphaseLayer(const hknpBody &);
unsigned char getBroadphaseLayerAsActive(const hknpBody &);
bool isCollisionEnabled(int, int);
} // namespace hknpBSBroadPhaseConfigUtil
class hknpWorld;
class hknpSimulationContext;
class hknpSimulationThreadContext;
struct hknpBodyIdPair;
struct hkTaskGraph {
  struct TaskIdDiscriminant;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class hknpBroadPhase {
public:
  struct AabbQuery {
    union {
      hkAabb16 m_aabb16;
      hkIntVector m_packed;
    };
    const hknpCollisionFilter *m_collisionFilter;
    hknpQueryFilterData m_filterData;
    const hknpBody *m_bodies;
    explicit AabbQuery(const hkAabb16 &bounds)
        : m_packed(*reinterpret_cast<const hkIntVector *>(&bounds)), m_bodies(0) {
      m_collisionFilter = 0;
    }
  };
  enum UpdateMode {};
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
  virtual void update(hknpBody *, UpdateMode);
  virtual void optimize(hknpBody *);
  virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
  buildTaskGraph(hknpWorld *, hknpSimulationContext *, hkBlockStream<hknpBodyIdPair> *,
                 hkTaskGraph *);
  virtual void getExtents(hkAabb16 &) const;
  virtual void findAllPairs(const hknpSimulationThreadContext &,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *, const hkAabb16 *,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void queryAabb(const AabbQuery &query, hkArray<hknpBodyId> &hits) const;
};
class hknpMotionManager {
public:
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  char allocationAndGrid[48];
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char simulationState[336 - 288];
  hknpModifierManager *m_modifierManager;
  char spatialManagers[0x20];
  hknpBroadPhase *m_broadPhase;
  char otherManagers[1680 - 384];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[id.value()];
    return body;
  }
  // The write guard is acquired before reading the caller's body ID.
  hknpBody &accessBody(const hknpBodyId &id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpBody *bodies = m_bodyManager.m_bodies.begin();
    return bodies[int(id.value())];
  }
  const hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter.val();
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.m_motions[id.value()];
    return motion;
  }
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
class hknpCollisionCacheRange {
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant> IslandId;
class hknpActivationListener;
class hknpDeactivatedIsland {
public:
  struct ActivationInfo {
    hknpActivationListener *m_activationListener;
    void *m_userData;
  };
  hknpCollisionCacheRange m_inactiveCaches, m_inactiveChildCaches;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<ActivationInfo> m_activationListeners;
  hkArray<hknpBodyIdPair> m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
  unsigned short m_garbageIndex;
  hkBool m_useExclusiveCacheRanges, m_isMarkedForActivation;
  hknpDeactivatedIsland();
  static void *operator new(size_t size) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
  }
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
  }
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;
  hkPointerMap<hkUlong, int> m_bodyLinks;
  hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;
  hkArray<IslandId> m_islandsMarkedForActivation;
  hkArray<hknpDeactivatedIsland *> m_newlyDeactivatedIslands;
  hkArray<IslandId> m_inactiveIslands;
  int m_totalGarbage, m_garbageIterator, m_garbageIteratorEnd, m_largeIslandSize;

  hknpDeactivatedIsland *getIsland(IslandId id) const { return m_deactivatedIslands[id.value()]; }

public:
  enum AddInactiveBodyResult { ACTIVATE, ADDED, ALREADY_ADDED };
  AddInactiveBodyResult addInactiveBody(hknpBodyId bodyId);
};

static_assert(sizeof(hknpDeactivatedIsland) == 0x60, "island size");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(sizeof(hknpMotion) == 0x80, "motion stride");

// src: PC_PDB_2019 0x141756de0
hknpDeactivationManager::AddInactiveBodyResult
hknpDeactivationManager::addInactiveBody(hknpBodyId bodyId) {
  hknpBody &body = m_world->accessBody(bodyId);
  if (body.m_indexIntoActiveListOrDeactivatedIslandId != 0x7fffffff)
    return ALREADY_ADDED;

  hkInplaceArray<hknpBodyId, 32> hits;
  bool activate = false;
  IslandId islandId = IslandId::invalid();
  IslandId tailId = IslandId::invalid();
  hknpBodyId first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  hknpBodyId current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    hknpBroadPhase::AabbQuery aabbQuery(attached.m_aabb);
    aabbQuery.m_bodies = m_world->m_bodyManager.m_bodies.begin();
    m_world->m_broadPhase->queryAabb(aabbQuery, hits);

    hknpQueryFilterData queryFilterData;
    queryFilterData.setFromBody(attached);
    bool activateOnContact = attached.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT) != 0;
    for (int i = 0; i < hits.getSize(); ++i) {
      const hknpBody &other = m_world->getBody(hits[i]);
      bool needsActivation =
          activateOnContact || other.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT);
      bool enabled = hknpBSBroadPhaseConfigUtil::isCollisionEnabled(
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(attached),
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(other));
      if (enabled && m_world->getCollisionFilter())
        enabled = m_world->getCollisionFilter()->isCollisionEnabled(5, queryFilterData, other);
      if (needsActivation && enabled) {
        activate = true;
      } else if (!other.m_flags.anyIsSet(hknpBody::STATIC)) {
        if (!other.testLowFlags(hknpBody::ACTIVE_OR_STATIC)) {
          IslandId hitId(other.m_indexIntoActiveListOrDeactivatedIslandId);
          IslandId headId = getIsland(hitId)->m_headConnectedIslandId;
          hknpDeactivatedIsland *head = getIsland(headId);
          if (head->m_isMarkedForActivation)
            activate = true;
          if (!islandId.isValid()) {
            islandId = head->m_headConnectedIslandId;
          } else if (headId != islandId) {
            // Find the tail only when a second chain has to be joined.
            if (!tailId.isValid()) {
              tailId = islandId;
              IslandId next = getIsland(tailId)->m_nextConnectedIslandId;
              while (next.isValid()) {
                tailId = next;
                next = getIsland(next)->m_nextConnectedIslandId;
              }
            }
            // All islands in the appended chain now share the first head.
            IslandId last = head->m_headConnectedIslandId;
            hknpDeactivatedIsland *linked = getIsland(last);
            getIsland(tailId)->m_nextConnectedIslandId = last;
            linked->m_headConnectedIslandId = islandId;
            while (linked->m_nextConnectedIslandId.isValid()) {
              last = linked->m_nextConnectedIslandId;
              linked = getIsland(last);
              linked->m_headConnectedIslandId = islandId;
            }
            tailId = last;
          }
        } else if (enabled) {
          activate = true;
        }
      }
    }
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  hknpDeactivatedIsland *island;
  if (islandId.isValid()) {
    island = getIsland(islandId);
  } else {
    if (activate)
      return ACTIVATE;
    island = new hknpDeactivatedIsland();
    if (m_freeIslandIds.getSize()) {
      islandId = m_freeIslandIds.back();
      m_freeIslandIds.popBack();
      m_deactivatedIslands[islandId.value()] = island;
    } else {
      islandId = IslandId(m_deactivatedIslands.getSize());
      m_deactivatedIslands.pushBack(island);
    }
    island->m_islandId = islandId;
    island->m_headConnectedIslandId = islandId;
    island->m_garbageIndex = hkUint16(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
    m_inactiveIslands.pushBack(islandId);
  }

  first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    attached.m_indexIntoActiveListOrDeactivatedIslandId = islandId.value();
    island->m_bodyIds.pushBack(current);
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  if (activate) {
    IslandId id = getIsland(islandId)->m_headConnectedIslandId;
    do {
      hknpDeactivatedIsland *linked = getIsland(id);
      if (!linked->m_isMarkedForActivation) {
        linked->m_isMarkedForActivation = true;
        m_islandsMarkedForActivation.pushBack(id);
      }
      id = linked->m_nextConnectedIslandId;
    } while (id.isValid());
  }
  return ADDED;
}
}   // namespace f4m_141756de0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141758010
// hknpDeactivationStepInfo::createDeactivatedIslands   hknpdeactivationmanager.cpp:1773
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141758020 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpWorld;

struct CompareIslands {};
extern "C" void hkAlgorithm_quickSortRecursive(hknpDeactivatedIsland** pArr, int lo, int hi, CompareIslands cmp);
__forceinline void quickSortIslands(hknpDeactivatedIsland** pArr, int size, CompareIslands cmp) {
    if (size > 1) {
        hkAlgorithm_quickSortRecursive(pArr, 0, size - 1, cmp);
    }
}

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
    hknpBodyId() {}
    hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    int getIndex() const { return static_cast<int>(m_serialAndIndex); }
};

struct hknpMotionId {
    hkUint32 m_value;
    hknpMotionId() {}
    hknpMotionId(hkUint32 v) : m_value(v) {}
    int value() const { return static_cast<int>(m_value); }
};

class hkBitField {
public:
    hkUint32* m_words; // +0x00

    __forceinline bool get(int bitIndex) const {
        return ((m_words[bitIndex >> 5] >> (bitIndex & 0x1f)) & 1) != 0;
    }
};

struct hknpIdxRange {
    int m_start;       // +0x00
    int m_numElements; // +0x04
};

template<class T>
class hknpGrid {
public:
    T* m_cells;     // +0x00
    int m_numCells; // +0x08

    __forceinline int findCell(int globalIdx, int lo, int hi) const {
        --hi;
        while (lo <= hi) {
            int mid = (hi + lo) / 2;
            const hknpIdxRange& r = m_cells[mid];
            if (r.m_start > globalIdx) {
                hi = mid - 1;
            } else if (globalIdx < r.m_start + r.m_numElements) {
                return mid;
            } else {
                lo = mid + 1;
            }
        }
        return -1;
    }
};

class hkUnionFind {
public:
    int findRootOfNode(int i);
    hkResult assignGroups(hkArray<int, hkContainerHeapAllocator>& elementsPerGroup);
    hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator>& elementsPerGroup,
                           hkArray<int, hkContainerHeapAllocator>& orderedElements) const;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    struct ReadLock {
        hknpThreadSafetyCheck& m_c;
        __forceinline ReadLock(hknpThreadSafetyCheck& c) : m_c(c) { m_c.acquireReadAccess(); }
        __forceinline ~ReadLock() { m_c.releaseReadAccess(); }
    };
};

class hknpBody {
public:
    char pad00[0x40];
    hkUint32 m_flags;                  // +0x40
    char pad44[0x64 - 0x44];
    hknpBodyId m_nextAttachedBodyId;   // +0x64
    hknpMotionId m_motionId;           // +0x68
    char pad6c[0x90 - 0x6c];
};

class hknpMotion {
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;  // +0x28
    int m_solverId;                    // +0x2c
    char pad30[0x3e - 0x30];
    hkUint8 m_cellIndex;               // +0x3e
    char pad3f[0x80 - 0x3f];
};

struct hknpDeactivationState {
    hkUint32 m_referencePosition;
    hkUint32 m_referenceOrientation;
    hkInt16 m_accumVelocityDiff;
    hkUint8 m_frameCounter;
    hkUint8 m_numDeactivationChecks;
    hkUint8 m_velocityScaleSquared[2];
    hkUint8 m_pad[2];
};

class hknpDeactivatedIsland {
public:
    __forceinline void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void operator delete(void* p) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivatedIsland));
    }

    char pad00[0x20];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds; // +0x20
    char pad30[0x58 - 0x30];
    hkBool m_useExclusiveCacheRanges;                        // +0x58
    hkBool m_isMarkedForActivation;                          // +0x59
    char pad5a[0x60 - 0x5a];

    hknpDeactivatedIsland();
};

class hknpDeactivationManager {
public:
    hknpWorld* m_world;                                                  // +0x00
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates; // +0x08
    char pad18[0x48 - 0x18];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;   // +0x48
    char pad58[0x68 - 0x58];
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands; // +0x68
    char pad78[0x94 - 0x78];
    int m_largeIslandSize;                                               // +0x94

    void deactivateIsland(const hknpSimulationThreadContext& tl, hknpDeactivatedIsland* island);
};

class hknpMotionManager {
public:
    void* m_bodyManager;                                  // +0x00
    const hknpMotion* m_motions;                          // +0x08
    char pad10[0x30 - 0x10];
    hkArray< hkArray<hknpMotionId> > m_activeMotionGrid;  // +0x30

    __forceinline hknpMotionId getMotionIdFromSolverId(int globalSolverId, const hknpGrid<hknpIdxRange>* grid, bool useIdxGrid) const {
        if (!useIdxGrid) {
            return m_activeMotionGrid[0][globalSolverId];
        }
        int cellIdx = grid->findCell(globalSolverId, 0, grid->m_numCells);
        int localIdx = globalSolverId - grid->m_cells[cellIdx].m_start;
        return m_activeMotionGrid[cellIdx][localIdx];
    }
};

class hknpWorld {
public:
    char pad00[0x20];
    const hknpBody* m_bodies;                             // +0x20
    char pad28[0xd8 - 0x28];
    hknpMotionManager m_motionManager;                    // +0xd8
    char pad118[0x4a0 - 0x118];
    hknpDeactivationManager* m_deactivationManager;       // +0x4a0
    char pad4a8[0x690 - 0x4a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;    // +0x690

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_bodies[id.getIndex()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }
};

class hknpDeactivationStepInfo {
public:
    hkUnionFind* m_unionFind; // +0x00
    void* m_buffer;           // +0x08
    char m_data[384];         // +0x10
    int m_numBodies;          // +0x190
    int m_numThreads;         // +0x194
    bool m_canAddEdges;       // +0x198

    void createDeactivatedIslands(const hknpSimulationThreadContext& tl,
                                  const hknpWorld& world,
                                  const hkBitField& solverVelOkToDeactivate,
                                  hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
                                  bool useIdxGrid);
};

void hknpDeactivationStepInfo::createDeactivatedIslands(
    const hknpSimulationThreadContext& tl,
    const hknpWorld& world,
    const hkBitField& solverVelOkToDeactivate,
    hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
    bool useIdxGrid)
{
    const hknpWorld& w = world;
    const hkBitField& velOk = solverVelOkToDeactivate;
    hknpDeactivationManager* dm = w.m_deactivationManager;
    hkInplaceArray<int, 5> forcedDeactivationRoots;
    if (dm->m_bodiesMarkedForDeactivation.getSize() != 0) {
        int numMarked = dm->m_bodiesMarkedForDeactivation.getSize();
        for (int i = 0; i < numMarked; ++i) {
            hknpBodyId bodyId = dm->m_bodiesMarkedForDeactivation[i];
            const hknpBody& body = w.getBody(bodyId);
            if (!(body.m_flags & 8)) {
                dm->m_bodiesMarkedForDeactivation.popBack();
            } else {
                const hknpMotion& motion = w.getMotion(body.m_motionId);
                int globalSolverId = motion.m_solverId;
                if (useIdxGrid) {
                    globalSolverId += cellIdxToGlobalSolverId->m_cells[motion.m_cellIndex].m_start;
                }
                int root = m_unionFind->findRootOfNode(globalSolverId);
                forcedDeactivationRoots.pushBack(root);
            }
        }
        dm->m_bodiesMarkedForDeactivation.clear();
    }

    hkInplaceArray<int, 256> islandSizes;
    m_unionFind->assignGroups(islandSizes);
    hkInplaceArray<int, 256> orderedGroups;
    m_unionFind->sortByGroupId(islandSizes, orderedGroups);

    const hkArray<hknpDeactivationState>& deactivationStates = w.m_deactivationManager->m_deactivationStates;
    int islandIdx = 0;
    int startIdx = 0;
    for (; islandIdx < islandSizes.getSize(); ++islandIdx) {
        int islandSize = islandSizes[islandIdx];
        bool forcedDeactivation = false;
        int firstNode = orderedGroups[startIdx];
        int numForced = forcedDeactivationRoots.getSize();
        for (int k = 0; k < numForced; ++k) {
            if (forcedDeactivationRoots[k] == firstNode) {
                forcedDeactivation = true;
                break;
            }
        }

        if (!forcedDeactivation) {
            for (int j = 0; j < islandSize; ++j) {
                if (!velOk.get(orderedGroups[startIdx + j])) {
                    goto next_island;
                }
            }
        } else {
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                if (deactivationStates[motionId.value()].m_numDeactivationChecks == 0xff) {
                    goto next_island;
                }
            }
        }

        {
            hknpDeactivatedIsland* island = new hknpDeactivatedIsland();
            island->m_useExclusiveCacheRanges = (islandSize > w.m_deactivationManager->m_largeIslandSize);
            island->m_bodyIds.reserve(islandSize);
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                const hknpMotion& motion = w.getMotion(motionId);
                hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
                hknpBodyId bodyId = firstBodyId;
                do {
                    const hknpBody& body = w.getBody(bodyId);
                    island->m_bodyIds.pushBack(bodyId);
                    bodyId = body.m_nextAttachedBodyId;
                } while (bodyId != firstBodyId);
            }
            w.m_deactivationManager->m_newlyDeactivatedIslands.pushBack(island);
        }
    next_island:
        startIdx += islandSizes[islandIdx];
    }

    int numNew = w.m_deactivationManager->m_newlyDeactivatedIslands.getSize();
    for (int i = 0; i < numNew; ++i) {
        hknpDeactivationManager* mgr = w.m_deactivationManager;
        mgr->deactivateIsland(tl, mgr->m_newlyDeactivatedIslands[i]);
    }
    hknpDeactivationManager* mgr = w.m_deactivationManager;
    quickSortIslands(mgr->m_newlyDeactivatedIslands.begin(), mgr->m_newlyDeactivatedIslands.getSize(), CompareIslands());
}
}   // namespace f4m_141758020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
