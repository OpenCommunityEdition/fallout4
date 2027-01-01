#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x14026b210
// NVFlex::Simulation::Simulation   simulation.cpp:85
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14026b220 {
#define BSTARRAY_SPECIAL_MEMBERS

struct FlexSolver;
struct FlexExtContainer;
struct FlexExtForceField;
struct NiPoint4;
enum FlexRelaxationMode { GlobalRelaxation };
struct FlexParams {
  int mNumIterations;
  float mGravity[3];
  float mRadius;
  float mSolidRestDistance;
  float mFluidRestDistance;
  float mDynamicFriction;
  float mStaticFriction;
  float mParticleFriction;
  float mRestitution;
  float mAdhesion;
  float mSleepThreshold;
  float mMaxSpeed;
  float mShockPropagation;
  float mDissipation;
  float mDamping;
  float mInertiaBias;
  float mWind[3];
  float mDrag;
  float mLift;
  bool mFluid;
  float mCohesion;
  float mSurfaceTension;
  float mViscosity;
  float mVorticityConfinement;
  float mAnisotropyScale;
  float mAnisotropyMin;
  float mAnisotropyMax;
  float mSmoothing;
  float mSolidPressure;
  float mFreeSurfaceDrag;
  float mBuoyancy;
  float mDiffuseThreshold;
  float mDiffuseBuoyancy;
  float mDiffuseDrag;
  int mDiffuseBallistic;
  float mDiffuseSortAxis[3];
  float mPlasticThreshold;
  float mPlasticCreep;
  float mCollisionDistance;
  float mParticleCollisionMargin;
  float mShapeCollisionMargin;
  float mPlanes[8][4];
  int mNumPlanes;
  FlexRelaxationMode mRelaxationMode;
  float mRelaxationFactor;
};
extern "C" {
void *flexAlloc(int);
FlexSolver *flexCreateSolver(int, int, unsigned char);
FlexExtContainer *flexExtCreateContainer(FlexSolver *, int);
void flexExtGetParticleData(FlexExtContainer *, NiPoint4 **, NiPoint3 **, int **, void *, int **);
void flexSetParams(FlexSolver *, const FlexParams *);
}
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
struct FlexExtSmoothTimeStepper {
  float mData[128];
  int mCount;
  float mMaxDt;
  FlexExtSmoothTimeStepper() : mCount(0), mMaxDt(1.0f / 30.0f) {}
};
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> struct Timer {
  const char *name;
  double enterTime;
  bool myTimerOff;
  Timer(const char *);
  ~Timer();
};
class Simulation;
class Quaternion;
class CollisionGeometryCache {
  char cachedGeometry[440];

public:
  CollisionGeometryCache();
};
class PinnedArrayAllocator {
  void *pBuffer;
  unsigned uiAllocSize;

public:
  PinnedArrayAllocator() : pBuffer(0), uiAllocSize(0) {}
};
class DebrisRenderer : public NiRefObject {
  char m_debrisNodes[48];
  Simulation &m_sim;

public:
  DebrisRenderer(Simulation &);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *ptr) { MemoryManager::Instance().Deallocate(ptr, false); }
};
class Simulation {
  struct Explosion;
  struct Instance;
  FlexSolver *solver;
  FlexExtContainer *container;
  FlexParams parameters;
  char predictBoundsCallback[48], predictBoundsCallbackParameters[12];
  float maxTimeStep;
  BSTArray<NiPoint4, BSTArrayHeapAllocator> newParticles;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;
  BSTArray<int, BSTArrayHeapAllocator> newPhases;
  BSTArray<int, PinnedArrayAllocator> rigidOffsets;
  BSTArray<int, PinnedArrayAllocator> rigidIndices;
  BSTArray<float, PinnedArrayAllocator> rigidCoefficients;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidLocalPositions;
  BSTArray<int, PinnedArrayAllocator> rigidDebrisIds;
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsPrev;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsPrev;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsNext;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsNext;
  float tickCount;
  BSTArray<Explosion, BSTArrayHeapAllocator> explosions;
  BSTArray<FlexExtForceField, PinnedArrayAllocator> forceFields;
  BSTArray<Instance, BSTArrayHeapAllocator> instances;
  int groupCounter;
  NiPoint4 *positions;
  int *phases;
  NiPoint3 *velocities;
  int *activeIndices;
  int numActive;
  float killRadius;
  int maxNeighbors, maxParticles;
  DebrisRenderer *renderer;
  FlexExtSmoothTimeStepper timeStepper;
  CollisionGeometryCache collisionGeometry;
  NiPoint3 *simLower, *simUpper;

public:
  Simulation() throw();
};
} // namespace NVFlex
using namespace NVFlex;
extern Setting NVFlex_iQuality;
extern Setting NVFlex_fKillRadius0;
extern Setting NVFlex_iMaxParticles0;
extern Setting NVFlex_iMaxNeighbors0;
extern Setting NVFlex_fKillRadius1;
extern Setting NVFlex_iMaxParticles1;
extern Setting NVFlex_iMaxNeighbors1;
extern Setting NVFlex_fKillRadius2;
extern Setting NVFlex_iMaxParticles2;
extern Setting NVFlex_iMaxNeighbors2;
extern float default_gravity;
extern float NVFlex_adhesion;
extern float NVFlex_collisionDistance;
extern float NVFlex_damping;
extern float NVFlex_dissipation;
extern float NVFlex_frictionDynamic;
extern float NVFlex_frictionStatic;
extern float NVFlex_frictionParticle;
extern float NVFlex_maxSpeed;
extern float NVFlex_radius;
extern float NVFlex_restitution;
extern float NVFlex_sleepThreshold;
extern float NVFlex_solidRestDistance;

// src: PC_PDB_2019 0x14026b220
Simulation::Simulation() throw()
    : maxTimeStep(1.0f / 24.0f), tickCount(0), groupCounter(0), numActive(0), renderer(0) {
  Timer<timer::CPU> t("NVFlex::Simulation::Simulation");
  if (NVFlex_iQuality.uValue.i < 1) {
    killRadius = NVFlex_fKillRadius0.uValue.f;
    maxParticles = NVFlex_iMaxParticles0.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors0.uValue.i;
  } else if (NVFlex_iQuality.uValue.i == 1) {
    killRadius = NVFlex_fKillRadius1.uValue.f;
    maxParticles = NVFlex_iMaxParticles1.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors1.uValue.i;
  } else {
    killRadius = NVFlex_fKillRadius2.uValue.f;
    maxParticles = NVFlex_iMaxParticles2.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors2.uValue.i;
  }
  memset(&parameters, 0, sizeof(parameters));
  parameters.mAnisotropyScale = 1;
  float gravity = default_gravity;
  parameters.mAnisotropyMin = 0.1f;
  parameters.mAnisotropyMax = 2;
  parameters.mSmoothing = 1;
  parameters.mNumIterations = 3;
  parameters.mGravity[0] = 0;
  parameters.mGravity[1] = 0;
  parameters.mGravity[2] = gravity;
  parameters.mShockPropagation = 0;
  parameters.mInertiaBias = 0.005f;
  parameters.mRelaxationMode = GlobalRelaxation;
  parameters.mRelaxationFactor = 0.4f;
  parameters.mAdhesion = NVFlex_adhesion;
  parameters.mCollisionDistance = NVFlex_collisionDistance;
  parameters.mDamping = NVFlex_damping;
  parameters.mDissipation = NVFlex_dissipation;
  parameters.mDynamicFriction = NVFlex_frictionDynamic;
  parameters.mStaticFriction = NVFlex_frictionStatic;
  parameters.mParticleFriction = NVFlex_frictionParticle;
  parameters.mMaxSpeed = NVFlex_maxSpeed;
  parameters.mNumPlanes = 0;
  parameters.mPlanes[0][0] = 0;
  parameters.mPlanes[0][1] = 0;
  parameters.mPlanes[0][2] = 1;
  parameters.mPlanes[0][3] = 0;
  parameters.mRadius = NVFlex_radius;
  parameters.mRestitution = NVFlex_restitution;
  parameters.mSleepThreshold = NVFlex_sleepThreshold;
  parameters.mSolidRestDistance = NVFlex_solidRestDistance;
  parameters.mShapeCollisionMargin = NVFlex_radius * 0.125f;
  parameters.mParticleCollisionMargin = NVFlex_radius * 0.25f;
  parameters.mFluidRestDistance = NVFlex_radius * 0.5f;
  simLower = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  simUpper = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  NiPoint3 *lower = simLower;
  lower->x = FLT_MAX;
  lower->y = FLT_MAX;
  lower->z = FLT_MAX;
  NiPoint3 high = {-simLower->x, -simLower->y, -simLower->z};
  NiPoint3 *dest = simUpper;
  dest->x = high.x;
  dest->y = high.y;
  dest->z = high.z;
  solver = flexCreateSolver(maxParticles, 0, static_cast<unsigned char>(maxNeighbors));
  container = flexExtCreateContainer(solver, maxParticles);
  flexExtGetParticleData(container, &positions, &velocities, &phases, 0, &activeIndices);
  flexSetParams(solver, &parameters);
  DebrisRenderer *debris = new DebrisRenderer(*this);
  DebrisRenderer *old = renderer;
  if (old != debris) {
    if (debris)
      debris->IncRefCount();
    renderer = debris;
    if (old)
      old->DecRefCount();
  }
}
}   // namespace f4m_14026b220
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14026c710
// NVFlex::Simulation::updateCollisionGeometryCache   simulation.cpp:664
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14026c720 {
#define BSTARRAY_SPECIAL_MEMBERS

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct __declspec(align(16)) hkAabb16 { union { __m128i bounds; double packed[2]; }; };
struct hknpShapeType { enum Enum : int; };
class hknpShape : public hkReferencedObject {
public:
    virtual hknpShapeType::Enum getType() const;
};
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    bool HasFilterFlag(unsigned bit) const { return (m_collisionFilterInfo >> bit) & 1; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    char motionProperties[32];
};
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBodyManager {
    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[64];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager& m_bodyManager;
        int m_bodyIndex;
        BodyIterator(const hknpBodyManager& m) : m_bodyManager(m), m_bodyIndex(0) { next(); }
        void next() {
            while (++m_bodyIndex <= static_cast<int>(m_bodyManager.m_peakBodyIndex))
                if (m_bodyManager.m_bodies[m_bodyIndex].m_flags & 3) return;
            m_bodyIndex = -1;
        }
    };
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    char worldManagers[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        explicit ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };

    hknpBodyManager::BodyIterator getBodyIterator() const {
        ReadAccess read(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock {
    const hknpBSWorld* world;
    enum Mode { Read, Write, None } mode;
    explicit WorldLock(const hknpBSWorld* w) : world(w), mode(Read) {
        if (!bhkAutoWorldMark_UseEmptyMarks) hknpBSWorld_markForRead(w);
        else { world = 0; mode = None; }
    }
    ~WorldLock() {
        if (world) {
            if (mode == Read) hknpBSWorld_unmarkForRead(world);
            else hknpBSWorld_unmarkForWrite(world);
        }
    }
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() { if (this->data) { this->Deallocate(); size = 0; } }
    void add(const T& value) {
        unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<A>(this), this->capacity, sizeof(T));
        if (index != ~0u) new (static_cast<T*>(this->data) + index) T(value);
    }
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    bool IsTrigger() const;
};
struct FlexParams {
    int mNumIterations;
    float mGravity[3];
    float mRadius;
};
struct FlexSolver;
extern const char DAT_142c67ed0[], DAT_142c67f08[];
namespace NVFlex {
namespace timer { class CPU; }
template<class Clock> class Timer {
    const char* name;
    double enterTime;
    bool myTimerOff;
public:
    Timer(const char*);
    ~Timer();
};
typedef BSTArray<hknpBodyId, BSTArrayHeapAllocator> BodyArray;
const hknpBSWorld* getHavokWorld();
bool isEmpty(const hkAabb16&);
class CollisionGeometryCache {
public:
    void Add(const BodyArray&);
    void GetCollisionGeometries(float, const BodyArray&);
    void PushToDevice(FlexSolver*);
};
class Simulation {
public:
    FlexSolver* solver;
    struct FlexExtContainer* container;
    FlexParams parameters;
    char simulationData[0x580 - 2 * sizeof(void*) - sizeof(FlexParams)];
    CollisionGeometryCache collisionGeometry;
    hkAabb computeBounds(hkAabb16&);
    void updateCollisionGeometryCache(float) throw();  // Q14: no unwind frame in the original method.
};
// src: PC_PDB_2019 0x14026c720
void Simulation::updateCollisionGeometryCache(float) throw() {
    Timer<timer::CPU> t(DAT_142c67ed0);
    const hknpBSWorld* world = getHavokWorld();
    if (world) {
        BodyArray bodiesToCache;
        {
            WorldLock lock(world);
            hkAabb16 simAabb16;
            {
                hkAabb16 bounds;
                computeBounds(bounds);
                simAabb16 = bounds;
            }
            {
                Timer<timer::CPU> t2(DAT_142c67f08);
                hknpBodyManager::BodyIterator it = world->getBodyIterator();
                for (; it.m_bodyIndex != -1; it.next()) {
                    const hknpBody& body = it.m_bodyManager.m_bodies[it.m_bodyIndex];
                    if (body.m_flags & 0x10000000) continue;
                    bhkNPCollisionObject* object = bhkNPCollisionObject::Getbhk(body);
                    if (object && object->IsTrigger()) continue;
                    if (body.HasFilterFlag(14)) continue;
                    const int layer = body.m_collisionFilterInfo & 127;
                    const unsigned __int64 cachedLayers = 0xff833c3e2000ULL;
                    if (layer > 11 && (static_cast<unsigned>(layer) > 47 ||
                                       ((1ULL << layer) & cachedLayers) == 0)) continue;
                    if (!body.isAddedToWorld() && (!(layer == 8 || static_cast<unsigned>(layer - 32) <= 1) || layer == 32)) continue;
                    if (layer == 3 && body.m_shape && body.m_shape->getType() == 1) continue;
                    const __m128i& bounds = body.m_aabb.bounds;
                    hkAabb16 overlapAabb;
                    __m128i upper = _mm_min_epi16(bounds, simAabb16.bounds);
                    __m128i lower = _mm_max_epi16(bounds, simAabb16.bounds);
                    overlapAabb.bounds = upper;
                    overlapAabb.packed[0] = _mm_cvtsd_f64(_mm_castsi128_pd(lower));
                    if (!isEmpty(overlapAabb)) bodiesToCache.add(body.m_id);
                }
            }
        }
        collisionGeometry.Add(bodiesToCache);
        collisionGeometry.GetCollisionGeometries(parameters.mRadius, bodiesToCache);
        collisionGeometry.PushToDevice(solver);
    }
}
}
}   // namespace f4m_14026c720
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
