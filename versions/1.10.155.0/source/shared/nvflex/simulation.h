#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/nvidia/include/flex.h"
#include "sdk/nvidia/include/flexext.h"
#include "shared/nvflex/callbacks.h"
#include "shared/nvflex/collisiongeometrycache.h"
#include "shared/nvflex/utility.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint4;
class TESObjectCELL;
class hkAabb;
struct FlexExtContainer;
struct FlexExtForceField;
struct FlexSolver;
struct hkAabb16;
namespace NVFlex { class DebrisRenderer; class PinnedArrayAllocator; struct DebrisTemplate; }

namespace NVFlex {

class Simulation {
public:
    struct Explosion {
        float age;  // 0x0
        float lifetime;  // 0x4
        NiPoint3 position;  // 0x8
        float radius;  // 0x14
        float strengthMin;  // 0x18
        float strengthMax;  // 0x1c
        float bias;  // 0x20
    };
    struct Instance {
        NVFlex::Quaternion rotation;  // 0x0
        NiPoint3 translation;  // 0x10
        int group;  // 0x1c
        int particleOffset;  // 0x20
        int sleepCounter;  // 0x24
        float lifetime;  // 0x28
        NiPointer<NiAVObject> node;  // 0x30
        NVFlex::DebrisTemplate * debris;  // 0x38
    };
    Simulation();
    ~Simulation();
    FlexSolver *getSolver() const { return solver; }
    int & activePhases(int);
    NiPoint3 & activePosition(int);
    NiPoint3 & activeVelocities(int);
    void beginAddDebris(TESObjectCELL * cell);
    bool addRigid(TESObjectCELL *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NVFlex::DebrisTemplate *);
    void endAddDebris(TESObjectCELL * cell);
    void addExplosion(const NiPoint3 & position, float radius, float strengthMin, float strengthMax, float bias, float lifetime);
    void computeBounds(hkAabb & aabb);
    hkAabb computeBounds(hkAabb16 & aabb);
    void getCollisionTri(int, NiPoint3 &, NiPoint3 &, NiPoint3 &);
    int numParticles() const;
    int numRigids() const;
    int numCollisionShapes() const;
    NiPoint3 & debrisTranslations(int);
    NVFlex::Quaternion & debrisRotations(int);
    void step(float dt, bool smoothReset);
    void finalize(float dt);
    void updateCollisionGeometryCache(float);
private:
    void updateInstances(float dt);
    void updateForceFields(float dt);
    void updateHostSideSolverData();
    void prepareCallbackParameters();
    void tick(float dt);
    FlexSolver * solver;  // 0x0
    FlexExtContainer * container;  // 0x8
    FlexParams parameters;  // 0x10
    FlexCallback predictBoundsCallback;  // 0x158
    NVFlex::PredictBoundsCallbackParameters predictBoundsCallbackParameters;  // 0x188
    float maxTimeStep;  // 0x194
    BSTArray<NiPoint4, BSTArrayHeapAllocator> newParticles;  // 0x198
    BSTArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;  // 0x1b0
    BSTArray<int, BSTArrayHeapAllocator> newPhases;  // 0x1c8
    BSTArray<int, NVFlex::PinnedArrayAllocator> rigidOffsets;  // 0x1e0
    BSTArray<int, NVFlex::PinnedArrayAllocator> rigidIndices;  // 0x1f8
    BSTArray<float, NVFlex::PinnedArrayAllocator> rigidCoefficients;  // 0x210
    BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator> rigidLocalPositions;  // 0x228
    BSTArray<int, NVFlex::PinnedArrayAllocator> rigidDebrisIds;  // 0x240
    BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> rigidRotations;  // 0x258
    BSTArray<NiPoint3, NVFlex::PinnedArrayAllocator> rigidTranslations;  // 0x270
    BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator> rigidRotationsPrev;  // 0x288
    BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsPrev;  // 0x2a0
    BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator> rigidRotationsNext;  // 0x2b8
    BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsNext;  // 0x2d0
    float tickCount;  // 0x2e8
    BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator> explosions;  // 0x2f0
    BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator> forceFields;  // 0x308
    BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator> instances;  // 0x320
    int groupCounter;  // 0x338
    NiPoint4 * positions;  // 0x340
    int * phases;  // 0x348
    NiPoint3 * velocities;  // 0x350
    int * activeIndices;  // 0x358
    int numActive;  // 0x360
    float killRadius;  // 0x364
    int maxNeighbors;  // 0x368
    int maxParticles;  // 0x36c
    NiPointer<NVFlex::DebrisRenderer> renderer;  // 0x370
    FlexExtSmoothTimeStepper timeStepper;  // 0x378
public:
    NVFlex::CollisionGeometryCache collisionGeometry;  // 0x580
    NiPoint3 * simLower;  // 0x738
    NiPoint3 * simUpper;  // 0x740
};

}  // namespace NVFlex
