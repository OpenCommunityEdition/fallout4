#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include <atomic>
#include <utility>
#include <new>
#include "hkcdRay.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include <string.h>
#include <algorithm>

// @f4 0x1414bc8b0
// hknpWorld::setGravity   hknpworld.cpp:902
namespace f4m_1414bc8c0 {
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* self);

extern "C" void hknpWorld_setGravity(void* self, const void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hknpThreadSafetyCheck_acquireWriteAccess(p + 0x690);
    __m128 value = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(p + 0x5B0), value);
    hknpThreadSafetyCheck_releaseWriteAccess(p + 0x690);
}
}   // namespace f4m_1414bc8c0

// @f4 0x1414bc900
// hknpWorld::setCollisionFilter   hknpworld.cpp:911
namespace f4m_1414bc910 {
// hknpWorld_setCollisionFilter: under the object's lock, forwards the argument to its graph.

struct ObjectLock
{
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
};

struct ObjectLockGuard
{
    explicit ObjectLockGuard(ObjectLock& a_lock) throw() : lock(a_lock) { lock.hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~ObjectLockGuard() throw() { lock.hknpThreadSafetyCheck_releaseWriteAccess(); }

    ObjectLock& lock;
};

struct ForwardGraph
{
    void hknpModifierManager_setCollisionFilter(void* a_argument) throw();
};

struct LockedForwarder
{
    void hknpWorld_setCollisionFilter(void* a_argument);

    unsigned char pad000[0x150];
    ForwardGraph* graph;
    unsigned char pad158[0x538];
    ObjectLock lock;
};

void LockedForwarder::hknpWorld_setCollisionFilter(void* a_argument)
{
    ObjectLockGuard guard(lock);
    graph->hknpModifierManager_setCollisionFilter(a_argument);
}
}   // namespace f4m_1414bc910

// @f4 0x1414bfd20
// hknpWorld::createMotion   hknpworld.cpp:1157
namespace f4m_1414bfd30 {
class hknpWorld;
class hknpSpaceSplitter;
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionCinfo {
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
};
class hknpMotion {
    hkUint8 m_motionData[128];
};
class hknpMotionManager {
public:
    class hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    int deleteMarkedMotions();
    hknpMotionId allocateMotion();
    void initializeMotion(hknpMotion *__restrict motion, const hknpMotionCinfo &info, const hknpSpaceSplitter &splitter) const;
};
struct hknpDeactivationState {
    unsigned m_referencePosition, m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter, m_numDeactivationChecks, m_velocityScaleSquared[2];
    void initDeactivationState(int random, bool enableDeactivation);
};
class hknpDeactivationManager {
public:
    hknpWorld *m_world;
    hkArray<hknpDeactivationState> m_deactivationStates;
};
struct hknpWorldSignals {
    char bodySignals[64];
    void *m_motionBufferFull, *m_motionBufferChanged, *m_motionCreated;
};
extern void hkSignal2_fire(void *, hknpWorld *, hknpMotionManager *);
extern void hkSignal3_fire(void *, hknpWorld *, const hknpMotionCinfo *, hknpMotionId);
class hknpWorld : public hkReferencedObject {
public:
    char m_bodyManager[200];
    hknpMotionManager m_motionManager;
    char managerState[368-216-sizeof(hknpMotionManager)];
    hknpSpaceSplitter *m_spaceSplitter;
    char solverState[1184-376];
    hknpDeactivationManager *m_deactivationManager;
    char deactivationOptions[8];
    hknpWorldSignals m_signals;
    char worldState[1680-1200-sizeof(hknpWorldSignals)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpMotion &accessMotion(hknpMotionId id) {
        m_threadSafetyCheck.acquireWriteAccess();
        hknpMotion &motion = m_motionManager.m_motions[id.m_value];
        m_threadSafetyCheck.releaseWriteAccess();
        return motion;
    }
    hknpMotionId createMotion(const hknpMotionCinfo &motionCinfo);
};

struct WorldReadAccess {
    hknpThreadSafetyCheck &check;
    explicit WorldReadAccess(hknpThreadSafetyCheck &owner) : check(owner) { check.acquireReadAccess(); }
    ~WorldReadAccess() { check.releaseReadAccess(); }
};

// src: PC_PDB_2019 0x1414bfd30
hknpMotionId hknpWorld::createMotion(const hknpMotionCinfo &motionCinfo) {
    m_threadSafetyCheck.acquireWriteAccess();
    { WorldReadAccess read(m_threadSafetyCheck); }
    if (m_motionManager.m_firstFreeMotionId.m_value == hknpMotionId::InvalidValue &&
        !m_motionManager.deleteMarkedMotions()) {
        hkSignal2_fire(&m_signals.m_motionBufferFull, this, &m_motionManager);
        m_motionManager.deleteMarkedMotions();
    }

    hknpMotionId id = m_motionManager.allocateMotion();
    hknpMotion *motion = &accessMotion(id);
    m_motionManager.initializeMotion(motion, motionCinfo, *m_spaceSplitter);

    int count = id.m_value + 1;
    hkArray<hknpDeactivationState> &states = m_deactivationManager->m_deactivationStates;
    if (count > states.getSize())
        states.setSize(count);
    m_deactivationManager->m_deactivationStates[id.m_value].initDeactivationState(id.m_value, motionCinfo.m_enableDeactivation);
    hkSignal3_fire(&m_signals.m_motionCreated, this, &motionCinfo, id);
    m_threadSafetyCheck.releaseWriteAccess();
    return id;
}
}   // namespace f4m_1414bfd30

// @f4 0x1414c0630
// hknpWorld::disableConstraint   hknpworld.cpp:2526
namespace f4m_1414c0640 {
struct Lock_1414c0640
{
	char data[8];
};

void hknpThreadSafetyCheck_acquireWriteAccess(Lock_1414c0640* lock) throw();
void hknpThreadSafetyCheck_acquireReadAccess(Lock_1414c0640* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(Lock_1414c0640* lock) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(Lock_1414c0640* lock) throw();

struct Entry_1414c0640
{
	char pad0[0x16];
	uint8_t flags;      // 0x16
	char pad17[0x38 - 0x17];
};

struct Handle_1414c0640 { uint32_t id; };

struct Guard_1414c0640
{
	explicit Guard_1414c0640(Lock_1414c0640* l) throw() : lock(l) { hknpThreadSafetyCheck_releaseWriteAccess(l); }
	~Guard_1414c0640() throw() { hknpThreadSafetyCheck_releaseWriteAccess(lock); }
	Lock_1414c0640* lock;
};

struct World_1414c0640
{
	char pad0[0x128];
	Entry_1414c0640* entries;   // 0x128
	char pad130[0x568 - 0x130];
	char queue[0x690 - 0x568];  // 0x568
	Lock_1414c0640 lock;        // 0x690

	void hknpWorld_disableConstraint(Handle_1414c0640 h);
};

void hkSignal2_fire_2(void* queue, World_1414c0640* world, uint32_t id) throw();

void World_1414c0640::hknpWorld_disableConstraint(Handle_1414c0640 h)
{
	Lock_1414c0640* l = &lock;
	hknpThreadSafetyCheck_acquireWriteAccess(l);
	hknpThreadSafetyCheck_acquireReadAccess(l);
	hknpThreadSafetyCheck_releaseReadAccess(l);
	hknpThreadSafetyCheck_acquireWriteAccess(l);
	hknpThreadSafetyCheck_acquireReadAccess(l);
	hknpThreadSafetyCheck_releaseReadAccess(l);
	Entry_1414c0640* entry = &entries[h.id];
	Guard_1414c0640 guard(l);
	if (!(entry->flags & 4)) {
		entry->flags |= 4;
		hkSignal2_fire_2(queue, this, h.id);
	}
}
}   // namespace f4m_1414c0640

// @f4 0x1414c06e0
// hknpWorld::enableConstraint   hknpworld.cpp:2508
namespace f4m_1414c06f0 {
struct World;
struct WorldAccess;
struct EntityListeners;

struct EntityIndex
{
    uint32_t value;
    EntityIndex() {}
};

struct EntitySlot
{
    std::aligned_storage<0x16, 1>::type entityState;
    uint8_t flags;
    std::aligned_storage<0x21, 1>::type broadphaseState;
};

void hknpThreadSafetyCheck_acquireWriteAccess(WorldAccess* access);
void hknpThreadSafetyCheck_acquireReadAccess(WorldAccess* access);
void hknpThreadSafetyCheck_releaseReadAccess(WorldAccess* access);
void hknpThreadSafetyCheck_releaseWriteAccess(WorldAccess* access);
void hknpWorldEx_handleConstraintActivationMode(World* world, EntitySlot* slot, uint32_t reason);
void hkSignal2_fire_2(EntityListeners** listeners, World* world, EntityIndex index);

inline void EnterWorldWrite(WorldAccess* access)
{
    hknpThreadSafetyCheck_acquireWriteAccess(access);
    hknpThreadSafetyCheck_acquireReadAccess(access);
    hknpThreadSafetyCheck_releaseReadAccess(access);
}

struct World
{
    std::aligned_storage<0x128, 8>::type worldState;
    EntitySlot* entities;
    std::aligned_storage<0x430, 8>::type simulationState;
    EntityListeners* listeners;
    std::aligned_storage<0x128, 8>::type listenerState;
    WorldAccess& Access()
    {
        return *reinterpret_cast<WorldAccess*>(reinterpret_cast<uint8_t*>(this) + 0x690);
    }

    EntitySlot* GetSlot(EntityIndex index)
    {
        WorldAccess* access = &Access();
        EnterWorldWrite(access);
        EntitySlot* slot = &entities[index.value];
        hknpThreadSafetyCheck_releaseWriteAccess(access);
        return slot;
    }

    void hknpWorld_enableConstraint(EntityIndex index, uint32_t reason);
};

void World::hknpWorld_enableConstraint(EntityIndex index, uint32_t reason)
{
    WorldAccess* access = &Access();
    EnterWorldWrite(access);
    EntitySlot* slot = GetSlot(index);

    const uint8_t flags = slot->flags;
    if (flags & 4)
    {
        slot->flags = flags & ~4;
        hknpWorldEx_handleConstraintActivationMode(this, slot, reason);
        hkSignal2_fire_2(&listeners, this, index);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(access);
}
}   // namespace f4m_1414c06f0

// @f4 0x1414c0dc0
// hknpWorld::invalidateInactiveCachesForBodies   hknpworld.cpp:1934
namespace f4m_1414c0dd0 {
struct CheckLock {
    uint32_t state;
    void hknpThreadSafetyCheck_acquireWriteAccess();
    void hknpThreadSafetyCheck_releaseWriteAccess();
};

struct CheckLockScope {
    CheckLock* lock;
    CheckLockScope(CheckLock* l) : lock(l) { lock->hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~CheckLockScope() { lock->hknpThreadSafetyCheck_releaseWriteAccess(); }
};

struct Record {
    uint16_t key;           // 0x00
    uint16_t first;         // 0x02
    uint16_t second;        // 0x04
    uint16_t value[4];      // 0x06
    uint16_t last;          // 0x0e
};

struct Material {
    uint8_t unk00[0x59];
    uint8_t disabled;       // 0x59
};

struct MaterialTable {
    uint8_t unk00[0x18];
    Material** items;       // 0x18
};

struct Entry {
    uint8_t unk00[0x40];
    uint32_t flags;         // 0x40
    uint8_t unk44[0x34];
    int32_t material;       // 0x78
    uint8_t unk7c[0x14];
};

struct IndexList {
    int32_t* data;
    int32_t count;
};

struct Owner {
    uint8_t unk00[0x20];
    Entry* entries;             // 0x20
    uint8_t unk28[0x10];
    Record* records;            // 0x38
    uint8_t unk40[0x460];
    MaterialTable* materials;   // 0x4a0
    uint8_t unk4a8[0x1e8];
    CheckLock lock;             // 0x690

    void hknpWorld_invalidateInactiveCachesForBodies(IndexList* list);
};

void Owner::hknpWorld_invalidateInactiveCachesForBodies(IndexList* list)
{
    CheckLockScope scope(&lock);
    for (int32_t i = 0; i < list->count; ++i) {
        int32_t id = list->data[i];
        Entry* entry = &entries[id];
        uint32_t flags = entry->flags;
        if ((flags & 2) && !(flags & 8) && materials->items[entry->material]->disabled == 0) {
            entry->flags = flags | 0x400;
            Record* record = &records[id];
            record->first = 0xffff;
            record->second = 0xffff;
            record->key = 0xffff;
            record->value[0] = 0;
            record->value[1] = 0;
            record->value[2] = 0;
            record->value[3] = 0;
            record->last = 0;
        }
    }
}
}   // namespace f4m_1414c0dd0

// @f4 0x1414c2050
// hknpWorld::setThreadSafetyAccessChecksEnabled   hknpworld.cpp:3384
namespace f4m_1414c2060 {
struct Object;

struct Object
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
};

void hknpThreadSafetyCheck_setEnabled(void*);

void hknpWorld_setThreadSafetyAccessChecksEnabled(Object* apArg1)
{
    hknpThreadSafetyCheck_setEnabled(&apArg1->m690);
}
}   // namespace f4m_1414c2060

// @f4 0x1414c2070
// hknpWorld::addBodyToMotion   hknpworld.cpp:1011
namespace f4m_1414c2080 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// Callees of the target, declared by the names the pack gives them.
int hkString_memCmp(const void* a, const void* b, int n);  // hkString::memCmp
void hknpMotionUtil_calcSweptBodyAabb(void* body, const void* motion, const void* quality,
                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                   void* intSpaceUtil);                 // hknpMotionUtil::calcSweptBodyAabb

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414c2080
struct hknpMotionId
{
	int m_value;
};

class hknpMotion;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual float calcMinAngleBetweenFaces() const;        // +0x80

    unsigned char m_unknown008[8];
    unsigned char m_flags;                                 // 0x10
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                        // 0x00
    unsigned int m_supportedFlags;                         // 0x04
    unsigned int m_requestedFlags;                         // 0x08
    float m_contactCachingRelativeMovementThreshold;        // 0x0c
};

struct hknpBodyQualityLibrary
{
    hknpBodyQuality m_qualities[1];                         // two reserved entries precede the first real quality
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* q);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    hkTransformf m_transform;                              // 0x00
    unsigned int m_flags;                                  // 0x40
    unsigned int m_collisionFilterInfo;                     // 0x44
    const hknpShape* m_shape;                               // 0x48
    hkAabb16 m_aabb;                                       // 0x50
    unsigned int m_id;                                     // 0x60
    hknpBodyId m_nextAttachedBodyId;                        // 0x64
    hknpMotionId m_motionId;                                // 0x68
    int m_broadPhaseId;                                    // 0x6c
    unsigned short m_materialId;                            // 0x70
    unsigned char m_qualityId;                              // 0x72
    unsigned char m_timAngle;                               // 0x73
    unsigned short m_maxTimDistance;                        // 0x74
    unsigned short m_maxContactDistance;                    // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;     // 0x7c
    unsigned char m_spuFlags;                              // 0x7e
    unsigned char m_shapeSizeDiv16;                         // 0x7f
    unsigned long long m_motionToBodyRotation;              // 0x80
    unsigned long long m_userData;                         // 0x88
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                 // 0x00
    hkQuaternionf m_orientation;                            // 0x10
    hkHalf m_inverseInertia[4];                             // 0x20
    hknpBodyId m_firstAttachedBodyId;                       // 0x28
    unsigned int m_solverId;                                // 0x2c
    unsigned char m_unknown030[0x0a];
    hkHalf m_maxLinearAccelerationDistancePerStep;          // 0x3a
    hkHalf m_maxRotationToPreventTunneling;                 // 0x3c
    unsigned char m_unknown03e[2];
    hkVector4f m_linearVelocity;                            // 0x40
    unsigned char m_unknown050[0x30];
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;                              // 0x00
    hkVector4f m_bitOffsetHigh;                             // 0x10
    hkVector4f m_bitScale;                                  // 0x20
    hkVector4f m_bitScaleInv;                               // 0x30
    hkAabb m_aabb;                                         // 0x40
    hkIntSpaceUtil(const hkIntSpaceUtil& rhs_) : m_bitOffsetLow(rhs_.m_bitOffsetLow), m_bitOffsetHigh(rhs_.m_bitOffsetHigh), m_bitScale(rhs_.m_bitScale), m_bitScaleInv(rhs_.m_bitScaleInv), m_aabb(rhs_.m_aabb) {  }
    hkIntSpaceUtil() {}
};

// src: PC_PDB_2019 0x1414c2080
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyManager
{
    unsigned char m_unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
    unsigned char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpMotionManager
{
    unsigned char m_unknown000[8];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions; // 0x08
    unsigned char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpWorldSignals
{
    unsigned char m_unknown000[0x88];
    unsigned char m_bodyChanged[0x60];
};

// src: PDB 1.10.155
class hknpWorld
{
protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* __restrict worldQbody);

public:
    unsigned char m_unknown000[0x10];
    hknpBodyManager m_bodyManager;                         // 0x10
    hknpMotionManager m_motionManager;                     // 0xd8
    unsigned char m_unknown120[0x60];
    hkIntSpaceUtil m_intSpaceUtil;                         // 0x180
    hkSimdFloat32 m_collisionTolerance;                     // 0x1e0
    unsigned char m_unknown1f0[0x140];
    hknpSolverInfo m_solverInfo;                            // 0x330
    unsigned char m_unknown470[0x40];
    hknpWorldSignals m_signals;                             // 0x4b0
    unsigned char m_unknown598[0x40];
    hknpBodyQualityLibrary* m_qualityLibrary;               // 0x5d8
    unsigned char m_unknown5e0[0xb0];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690
};

struct CheckSlot { hknpThreadSafetyCheck* p; };

struct QualitySlot { hknpBodyQualityLibrary* p; };

// src: PC_PDB_2019 0x1414c2080
void hknpWorld::addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody)
{
    CheckSlot checkSlot = { &m_threadSafetyCheck };

    checkSlot.p->acquireReadAccess();
    checkSlot.p->releaseReadAccess();

    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    const int motionIndex = motionId.m_value;

    checkSlot.p->acquireWriteAccess();
    hknpMotion& motion = m_motionManager.m_motions[motionIndex];
    checkSlot.p->releaseWriteAccess();

    const int firstIdx = motion.m_firstAttachedBodyId.m_value;
    int finalMotionId = motionId.m_value;
    body.m_motionId.m_value = finalMotionId;
    if (firstIdx == 0x7fffffff)
    {
        hknpBodyId nextBodyId = bodyId;
        motion.m_firstAttachedBodyId = nextBodyId;
        body.m_nextAttachedBodyId = nextBodyId;
    }
    else
    {
        hknpBody& firstBody = m_bodyManager.m_bodies[firstIdx];
        body.m_nextAttachedBodyId = firstBody.m_nextAttachedBodyId;
        firstBody.m_nextAttachedBodyId = bodyId;
        finalMotionId = motionId.m_value;
    }
    body.m_motionId.m_value = finalMotionId;

    int inertiaCmp;
    {
        hkUint32 zeroInertia[2] = { 0, 0 };
        inertiaCmp = hkString_memCmp(motion.m_inverseInertia, zeroInertia, 8);
    }
    if (inertiaCmp != 0 || motion.m_solverId == 0)
    {
        body.m_flags &= ~4u;
    }
    else
    {
        body.m_flags |= 4u;
    }

    checkSlot.p->acquireReadAccess();
    QualitySlot qualitySlot = { m_qualityLibrary };
    checkSlot.p->releaseReadAccess();

    hknpBodyQuality& quality = qualitySlot.p->m_qualities[(unsigned __int64)body.m_qualityId + 2];
    if ((quality.m_requestedFlags & 0x10000) != 0)
    {
        const hknpShape* shape = body.m_shape;
        if ((shape->m_flags & 1) != 0)
        {
            float maxAng = motion.m_maxRotationToPreventTunneling;
            float current = motion.m_maxRotationToPreventTunneling;
            float minAngle = shape->calcMinAngleBetweenFaces();
            current = hkMath::min2(current, hkMath::min2(maxAng, hkMath::max2(minAngle * 0.5f, 0.05f)));
            motion.m_maxRotationToPreventTunneling = current;
        }
    }

    const float zero = 0.0f;
    if (!(body.m_transform.getTranslation()(3) <= zero))
    {
        hkSimdFloat32 maxLinearAcceleration;
        maxLinearAcceleration.load<1>(&motion.m_maxLinearAccelerationDistancePerStep);
        hkSimdFloat32 limit;
        limit.setFromFloat(body.m_transform.getTranslation()(3));
        maxLinearAcceleration.setMin(maxLinearAcceleration, limit);
        maxLinearAcceleration.store<1>(&motion.m_maxLinearAccelerationDistancePerStep);
    }

    hkQuaternionf q;
    if (worldQbody != nullptr)
        q = *worldQbody;
    else
        q.set(body.m_transform.getRotation());

    body.updateMotionToBodyTransform(motion, &q);

    if (body.m_broadPhaseId + 1 != 0)
        hknpMotionUtil_calcSweptBodyAabb(&body, &motion, &quality, m_collisionTolerance, m_solverInfo, &m_intSpaceUtil);

    body.updateComCenteredBoundingRadius(motion);

    hkSimdFloat32 speed = motion.m_linearVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 timDistance;
    timDistance.setMul(m_solverInfo.m_distanceToLinearTim, m_solverInfo.m_deltaTime);
    timDistance.mul(speed);
    timDistance.storeSaturateUint16(&body.m_maxTimDistance);
}
}   // namespace f4m_1414c2080

// @f4 0x1414c2430
// hknpWorld::registerBodyAtActiveList   hknpworld.cpp:1121
namespace f4m_1414c2440 {
// The number of a body.
struct BodyId {
    int value() const { return m_value; }

    int m_value;
};

// The number of a setting a body is given.
struct SettingId {
    uint32_t value() const { return m_value; }

    uint32_t m_value;
};

// A body of the world; 128 bytes.
struct Body {
    enum { InvalidId = 0x7FFFFFFF };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The bodies of the world.
struct BodyManager {
    void hknpMotionManager_addActiveMotion(Body* body, BodyId id);

    uint64_t unk00;
    Body* m_bodies;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
};

// What is kept for each body beside the body itself.
struct BodyRecord {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t setting;
    uint8_t state;
    uint32_t unk0C;
};

// The table of the records.
struct BodyRecordTable {
    uint64_t unk00;
    BodyRecord* m_records;
};

// The part of the world that is told about a changed setting.
struct SettingListener {
    void hknpBodyManager_addSingleBodyToActiveGroup(SettingId setting);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
};

// A guard entered and left around the change.
struct ChangeGuard {
    void hknpThreadSafetyCheck_acquireWriteAccess();
    void hknpThreadSafetyCheck_releaseWriteAccess();
};

// The simulation world.
struct World {
    void hknpWorld_registerBodyAtActiveList(SettingId setting, BodyId id);

    uint64_t unk00;
    uint64_t unk08;
    SettingListener m_listener;
    BodyManager m_bodyManager;
    BodyRecordTable* m_recordTable;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    ChangeGuard m_guard;
};

// Gives a body a new setting: stores it in the body's record, resets the record's state unless it is unset, and
// tells the body manager and the listener.
void World::hknpWorld_registerBodyAtActiveList(SettingId setting, BodyId id)
{
    BodyRecord& record = m_recordTable->m_records[id.value()];
    record.setting = static_cast<uint8_t>(setting.value() & 3);
    if (record.state != 0xFF) {
        record.state = 0;
    }

    int index = id.value();
    m_guard.hknpThreadSafetyCheck_acquireWriteAccess();
    Body* body = &m_bodyManager.m_bodies[index];
    m_guard.hknpThreadSafetyCheck_releaseWriteAccess();
    if (body->unk2C == Body::InvalidId) {
        m_bodyManager.hknpMotionManager_addActiveMotion(body, id);
    }
    m_listener.hknpBodyManager_addSingleBodyToActiveGroup(setting);
}
}   // namespace f4m_1414c2440

// @f4 0x1414c24e0
// hknpWorld::unregisterBodyAtActiveList   hknpworld.cpp:1137
namespace f4m_1414c24f0 {
uint64_t hknpThreadSafetyCheck_acquireReadAccess(uint64_t);
uint64_t hknpThreadSafetyCheck_releaseReadAccess(uint64_t);
uint64_t hknpBodyManager_removeSingleBodyFromActiveList(uint64_t, uint32_t);
uint64_t hknpBodyManager_removeActiveBodyGroup(uint64_t, uint32_t);

void hknpWorld_unregisterBodyAtActiveList(uint64_t arg1, uint64_t arg2)
{
    hknpThreadSafetyCheck_acquireReadAccess((arg1 + 0x690));
    hknpThreadSafetyCheck_releaseReadAccess(arg1 + 0x690);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x40);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(arg2 + 0x60);
    if (!((value3 & 8) == 0)) {
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x64);
        if (!(value5 != static_cast<uint32_t>(static_cast<int64_t>(value4)))) {
            hknpBodyManager_removeActiveBodyGroup(arg1 + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
            return;
        }
        hknpBodyManager_removeSingleBodyFromActiveList(arg1 + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        *reinterpret_cast<uint32_t*>(value7 + ((static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8)) * 8) + 0x78) = 0x7fffffff;
        return;
    }
    return;
}
}   // namespace f4m_1414c24f0

// @f4 0x1414c2580
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_1414c2590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_1414c2590

// @f4 0x1414c2590
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_1414c25a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void nopClosestPoints_f()
{
}
}   // namespace f4m_1414c25a0

// @f4 0x1414c25a0
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_1414c25b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedShapeCast_f()
{
}
}   // namespace f4m_1414c25b0

// @f4 0x1414c25b0
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_1414c25c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void nopShapeCast_f()
{
}
}   // namespace f4m_1414c25c0

// @f4 0x1414c2f20
// `anonymous namespace'::hknpClosestPointFuncs::convexVsCompressedMesh   hknpcollisionquerydispatcher.inl:467
namespace f4m_1414c2f30 {
void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToConvex(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f30

// @f4 0x1414c2f40
// `anonymous namespace'::hknpClosestPointFuncs::convexVsExternMesh   hknpcollisionquerydispatcher.inl:482
namespace f4m_1414c2f50 {
void hknpExternMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsExternMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpExternMeshShapeUtil_getClosestPointsToConvex(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f50

// @f4 0x1414c2f60
// `anonymous namespace'::hknpClosestPointFuncs::convexVsHeightField   hknpcollisionquerydispatcher.inl:497
namespace f4m_1414c2f70 {
void hknpHeightFieldShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsHeightField(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f70

// @f4 0x1414c2f80
// `anonymous namespace'::hknpClosestPointFuncs::convexVsStaticCompound   hknpcollisionquerydispatcher.inl:512
namespace f4m_1414c2f90 {
void hknpStaticCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsStaticCompound(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpStaticCompoundShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2f90

// @f4 0x1414c2fa0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsDynamicCompound   hknpcollisionquerydispatcher.inl:527
namespace f4m_1414c2fb0 {
void hknpDynamicCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsDynamicCompound(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpDynamicCompoundShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2fb0

// @f4 0x1414c2fc0
// `anonymous namespace'::hknpClosestPointFuncs::compressedMeshVsCompressedMesh   hknpcollisionquerydispatcher.inl:542
namespace f4m_1414c2fd0 {
void hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_compressedMeshVsCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2fd0

// @f4 0x1414c2fe0
// `anonymous namespace'::hknpClosestPointFuncs::heightFieldVsCompressedMesh   hknpcollisionquerydispatcher.inl:557
namespace f4m_1414c2ff0 {
void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c2ff0

// @f4 0x1414c3000
// `anonymous namespace'::hknpClosestPointFuncs::heightFieldVsHeightfield   hknpcollisionquerydispatcher.inl:572
namespace f4m_1414c3010 {
void hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsHeightfield(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1414c3010

// @f4 0x1414c3020
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1414c3030 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1414c3030
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1414c3030
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1414c3030
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1414c3030* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1414c3030
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1414c3030
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1414c3030
{
    Context_1414c3030(const Context_1414c3030& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1414c3030 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1414c3030
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1414c3030
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1414c3030* shape,
                         unsigned int key, ChildShape_1414c3030* child, void** queryData);
};

struct Walker_1414c3030
{
    void* dispatcher;                       // 0x00
    ChildListener_1414c3030* listener;      // 0x08
    ChildShape_1414c3030* childShape;       // 0x10
};

struct ChildData_1414c3030
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1414c3030
{
    ChildData_1414c3030 lower;
    ChildData_1414c3030 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1414c3030* child, ChildData_1414c3030* data, ChildData_1414c3030* out0,
                   ChildData_1414c3030* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1414c3030* walker, Query_1414c3030* query, Context_1414c3030* context,
                   const Filter_1414c3030* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1414c3030* walker, const Query_1414c3030* query, const Context_1414c3030* context,
                   const Filter_1414c3030* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1414c3030* shape = (Shape_1414c3030*)query->shape;
    ChildCollection_1414c3030* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1414c3030 data;
        children->GetChild(i, &data);
        ChildShape_1414c3030* child = walker->childShape;
        ChildBounds_1414c3030 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1414c3030 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1414c3030 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1414c3030

// @f4 0x1414c3260
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1414c3270 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_1414c3270

// @f4 0x1414c35a0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1414c35b0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_1414c35b0

// @f4 0x1414c41e0
// hknpWorldEx::handleConstraintActivationMode   hknpworld.cpp:2472
namespace f4m_1414c41f0 {
struct hknpIslandIdDiscriminant;
typedef hkHandle<hkUint16, 0xFFFF, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyId
{
    hkInt32 m_serialAndIndex;
};

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

struct hknpActivationMode
{
    enum Enum
    {
        ACTIVATE_IF_NECESSARY = 0,
        FORCE_ACTIVATE = 1
    };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    hkUint8 pad0[0x40];
    hkFlags<int, hkUint32> m_flags;
    hkUint8 pad44[0x28];
    hkUint32 m_motionId;
    hkUint8 pad70[8];
    hknpIslandId m_islandId;
    hkUint8 pad7a[0x16];
};

struct hknpIsland
{
    hkUint8 pad0[0x52];
    hknpIslandId m_next;
    hknpIslandId m_root;
    hkUint8 pad56[3];
    bool m_isQueued;
};

class hknpDeactivationManager
{
public:
    void connectDeactivatedIslands(hknpIslandId a, hknpIslandId b);

    hkUint8 pad0[0x18];
    hkArray<hknpIsland*> m_islands;
    hkUint8 pad28[0x30];
    hkArray<hknpIslandId> m_islandsToActivate;

    __forceinline void requestIslandActivation(hknpIslandId id)
    {
        hknpIslandId cur = m_islands[id.valueUnchecked()]->m_root;
        do
        {
            hknpIsland* isl = m_islands[cur.valueUnchecked()];
            if (!isl->m_isQueued)
            {
                isl->m_isQueued = true;
                m_islandsToActivate.pushBack(cur);
            }
            cur = isl->m_next;
        }
        while (cur != hknpIslandId::invalid());
    }
};

class hknpWorld
{
public:
    hkUint8 pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 pad28[0x470];
    hkUint8 m_enableDeactivation;
    hkUint8 pad499[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 pad4a8[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[id.m_serialAndIndex];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    // src: PC_PDB_2019 0x1414c41f0
    void handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode);
};

static __forceinline bool CanActivateBody(const hknpBody& body)
{
    union
    {
        hkUint32 u;
        hkUint8 b[4];
    } maskedFlags;
    maskedFlags.u = body.m_flags.get(9);
    return maskedFlags.b[0] == 0 && (body.m_motionId + 1) != 0;
}

void hknpWorldEx::handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode)
{
    hknpThreadSafetyCheck& tsc = m_threadSafetyCheck;
    tsc.acquireReadAccess();
    int enabled = m_enableDeactivation != 0;
    tsc.releaseReadAccess();
    if (!enabled)
        return;

    const hknpBody& bodyA = getBody(constraint->m_bodyIdA);
    const hknpBody& bodyB = getBody(constraint->m_bodyIdB);

    bool canA = CanActivateBody(bodyA);
    bool canB = CanActivateBody(bodyB);

    if (activationMode == hknpActivationMode::ACTIVATE_IF_NECESSARY && canA && canB)
    {
        hknpIslandId islandA = bodyA.m_islandId;
        hknpIslandId islandB = bodyB.m_islandId;
        if (islandA != islandB)
        {
            m_deactivationManager->connectDeactivatedIslands(islandA, islandB);
        }
        return;
    }

    if (canA && (bodyB.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyA.m_islandId);
    }

    if (canB && (bodyA.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyB.m_islandId);
    }
}
}   // namespace f4m_1414c41f0

// @f4 0x1414c4420
// hknpWorldEx::removeActiveMotionIfNoAddedBodies   hknpworld.cpp:2435
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414c4430 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionId {unsigned value;};
struct hknpBody {unsigned __int64 field00;unsigned __int64 field08;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned field60; hknpBodyId nextAttachedBodyId;hknpMotionId motionId; unsigned broadPhaseId;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;};
struct hknpMotionManager {void* field00; hknpMotion* motions; void removeActiveMotion(hknpMotion&,hknpMotionId);};
struct hknpWorldEx {unsigned __int64 field00,field08,field10; hknpMotionManager* motionManager; hknpBody* bodies; void removeActiveMotionIfNoAddedBodies(hknpMotionId);};
// src: PC_PDB_2019 0x1414c4430
void hknpWorldEx::removeActiveMotionIfNoAddedBodies(hknpMotionId id){
 if(id.value==0) return;
 hknpMotion& motion=motionManager->motions[static_cast<int>(id.value)];
 if(motion.m_solverId.value()==0x7fffffff) return;
 hknpBodyId first=motion.m_firstAttachedBodyId;
 hknpBodyId current=first;
 do {
  const hknpBody& body=bodies[static_cast<int>(current.m_value)];
  if(body.broadPhaseId+1) return;
  current=body.nextAttachedBodyId;
 } while(current.m_value!=first.m_value);
 motionManager->removeActiveMotion(motion,id);
}
}   // namespace f4m_1414c4430
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414c4a70
// hknpWorldEx::postCollide   hknpworld.cpp:2906
namespace f4m_1414c4a80 {
// src: PC_PDB_2019 0x1414c4a80

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl

namespace hkBlockStreamBase
{
    class Block
    {
    public:
        typedef hkUint16 CountType;

        unsigned char m_unknown000[8];
        int m_blockIndexInStream;
    };

    class Stream
    {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    class Range
    {
    public:
        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
            Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        // align(16): without it the function differs on both unit flag sets (measured)
        __declspec(align(16)) Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };
}
// src: Havok 2014.1.0 SDK, hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl

class hkCommand;
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const {}
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    hkBlockStreamBase::Writer m_writer;
};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class hknpEventDispatcher;
class hkPrimaryCommandDispatcher;

struct hkSignal
{
    __forceinline bool hasSubscriptions()
    {
        return (m_slots & ~(unsigned __int64)3) != 0;
    }

    unsigned __int64 m_slots;
};

template <typename TArg1, typename TArg2>
class hkSignal2 : public hkSignal
{
public:
    void fire(TArg1 arg1, TArg2 arg2);
};

class hknpWorldSignals
{
public:
    unsigned char m_unknown000[0xd0];
    hkSignal2<hknpWorld*, hknpSolverData*> m_postCollide;
    unsigned char m_unknown0d8[0x10];
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpInternalCommandProcessor
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    unsigned char m_unknown000[0x18];
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpCommandGrid;

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    unsigned char m_unknown008[0x3a0 - 8];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* primaryDispatcher, hknpEventDispatcher* eventDispatcher);

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

class hknpWorld
{
public:
    unsigned char m_unknown000[0x4b0];
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    unsigned char m_unknown5a0[0x648 - 0x5a0];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    unsigned char m_unknown658[0x670 - 0x658];
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postCollide(hknpSolverData* solverData);
};

void hknpWorldEx::postCollide(hknpSolverData* solverData)
{
    if (m_simulationStage != 8)
    {
        return;
    }

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 616 B without
    monitorStream->timerCommand("TtPostCollide");

    hknpSimulationThreadContext* threadContext = m_simulationContext->getThreadContext();

    {
        monitorStream->timerCommand("TtDispatchCommands");
        m_eventDispatcher->beginDispatch(solverData, threadContext);
        m_internalPhysicsCommandDispatcher->beginDispatch(solverData, threadContext);
        m_simulationContext->dispatchPostCollideCommands(threadContext->m_world.val()->m_commandDispatcher, m_eventDispatcher.val());
        m_internalPhysicsCommandDispatcher->endDispatch();
        m_eventDispatcher->endDispatch();
        monitorStream->timerCommand("Et");
    }

    for (int i = 0; i < m_simulationContext->m_numCpuThreads; ++i)
    {
        hknpSimulationThreadContext& context = m_simulationContext->m_threadContexts[i];   // Q14: the current thread context, kept for the bytes (the PDB lists no such local); 551 B with it, 568 B without
        context.m_currentGridEntryRange.setStartPoint(&context.m_commandWriter.val()->m_writer);
    }

    if (m_signals.m_postCollide.hasSubscriptions())
    {
        monitorStream->timerCommand("TtPostCollideSignal");
        m_signals.m_postCollide.fire(this, solverData);
        monitorStream->timerCommand("Et");
    }

    monitorStream->timerCommand("EtPostCollide");
}
}   // namespace f4m_1414c4a80

// @f4 0x1414c4f10
// hknpWorldEx::postSolve   hknpworld.cpp:3134
namespace f4m_1414c4f20 {
// src: PC_PDB_2019 0x1414c4f20
// hknpWorldEx::postSolve: after the solver, applies the scheduled body changes, dispatches the commands, fires the
// post-solve signal, keeps the contact caches and deletes the solver data and the simulation context, all inside
// the "PostSolve" timer (Havok/Physics/Physics/Dynamics/World/hknpWorldEx.cpp).

extern unsigned long hkMonitorStream_m_instance;   // thread-local slot of the monitor stream

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream& getInstance() { return *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    __forceinline void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    // a timer command that takes the time before advancing the end pointer and stores it after
    __forceinline void timerBegin(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            unsigned int time = (unsigned int)__rdtsc();
            m_end = (char*)(h + 1);
            h->m_time0 = time;
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkThreadLocalBlockStreamAllocator;
class hkPrimaryCommandDispatcher;

namespace hkBlockStreamBase
{
    class Stream
    {
    public:
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);

        char m_data[0x100];
    };
}

class hknpSimulationThreadContext
{
public:
    char m_pad[0x270];
    void* m_270;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    void* m_280;
};

class hknpSimulationContext
{
public:
    ~hknpSimulationContext();
    void clear();
    hknpSimulationThreadContext* getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);

    void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    char m_data[0x2fb0];
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        char m_pad[0x100];
        hkBlockStreamBase::Stream m_contactCacheStream;
        hkBlockStreamBase::Stream m_childContactCacheStream;
        char m_pad300[0x200];
    };

    virtual void clear(void* a, void* b);

    char m_pad8[0x138];
    ThreadData* m_threadDataData;
    int m_threadDataSize;
    int m_threadDataCapacityAndFlags;
    hknpSimulationContext* m_simulationContext;
    char m_pad158[0x8];
};

class hknpWorld;

template <typename T>
class hkSignal1
{
public:
    bool hasSubscriptions() const { return (m_slots & ~(unsigned __int64)3) != 0; }
    void fire(T t);

    unsigned __int64 m_slots;
};

class hknpBodyManager
{
    friend class hknpWorld;
    friend class hknpWorldEx;
protected:
    void clearAllScheduledBodyChanges();
public:
    char m_data[0xc8];
};

class hknpVirtualA
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};

class hknpWorld
{
public:
    char m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    char m_padd8[0x160 - 0xd8];
    hknpVirtualA* m_160;
    char m_pad168[0x208 - 0x168];
    bool m_keepContactCaches;
    char m_pad209[7];
    hkBlockStreamBase::Stream m_contactCacheStream;
    char m_pad310[0x3fc - 0x310];
    int m_postSolveCount;
    char m_pad400[0x590 - 0x400];
    hkSignal1<hknpWorld*> m_postSolveSignal;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    char m_pad5a0[0x648 - 0x5a0];
    hknpVirtualA* m_648;
    char m_pad650[0x670 - 0x650];
    int m_simulationStage;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postSolve(hknpSolverData* solverData);
};

void hknpWorldEx::postSolve(hknpSolverData* solverData)
{
    if (m_simulationStage != 0x40)
    {
        return;
    }

    hkMonitorStream::getInstance().timerCommand("TtPostSolve");

    hknpSimulationContext* simulationContext = solverData->m_simulationContext;
    hknpSimulationThreadContext* threadContext = simulationContext->getThreadContext();

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtclearAllScheduledBodyChanges");
        m_bodyManager.clearAllScheduledBodyChanges();
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDispatchCommands");
        simulationContext->dispatchCommands(m_commandDispatcher);
        m_648->vf6();
        timerStream.timerCommand("Et");
    }

    m_postSolveCount++;

    if (m_postSolveSignal.hasSubscriptions())
    {
        hkMonitorStream::getInstance().timerBegin("TtPostSolveSignal");
        m_postSolveSignal.fire(this);
        hkMonitorStream::getInstance().timerCommand("Et");
    }

    if (m_keepContactCaches)
    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtcopyContactCaches");
        m_contactCacheStream.clear(threadContext->m_tempAllocator);
        for (int i = 0, n = solverData->m_threadDataSize; i < n; i++)
        {
            hknpSolverData::ThreadData& threadData = solverData->m_threadDataData[i];
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_childContactCacheStream);
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_contactCacheStream);
        }
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDeleteSimulationContext");
        solverData->clear(threadContext->m_280, threadContext->m_270);
        delete solverData;
        simulationContext->clear();
        delete simulationContext;
        timerStream.timerCommand("Et");
    }

    m_160->vf9();

    hkMonitorStream::getInstance().timerCommand("EtPostSolve");
}
}   // namespace f4m_1414c4f20

// @f4 0x1414c5310
// hknpWorldEx::removeBodiesWhichLeftTheBroadPhase   hknpworld.cpp:2563
namespace f4m_1414c5320 {
struct hknpActivationMode { enum Enum { Activate = 1 }; };
class hknpWorld { public: void removeBodies(const hknpBodyId*, int, hknpActivationMode::Enum); };
struct BodyRecord { unsigned char unknown[8]; hknpBodyId id; };

void hknpWorldEx_removeBodiesWhichLeftTheBroadPhase(hknpWorld* world, void*, const BodyRecord* record)
{
    world->removeBodies(&record->id, 1, hknpActivationMode::Activate);
}
}   // namespace f4m_1414c5320

// @f4 0x1414c5330
// hknpWorldEx::freezeBodiesWhichLeftTheBroadPhase   hknpworld.cpp:2569
namespace f4m_1414c5340 {
// Default transform vector shared by the engine's transform tables.
extern const float DAT_143828470[4];

// Applies a transform to the indexed element using the supplied default vectors.
extern void hknpWorld_setBodyVelocity(void* owner, int index, const float* defaultA, const float* defaultB);
// Stores a 16-bit state tag on the indexed element.
extern void hknpWorld_setBodyMotionProperties(void* owner, int index, uint16_t state);

// A handle carrying the target element index at offset 8.
struct ElementHandle {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;
};

// src: reasoned name - applies the default transform to the indexed element, then tags it with state 3.
void SetIndexedTransformAndState(void* owner, void* reserved, ElementHandle* handle)
{
    hknpWorld_setBodyVelocity(owner, handle->index, DAT_143828470, DAT_143828470);
    hknpWorld_setBodyMotionProperties(owner, handle->index, 3);
}
}   // namespace f4m_1414c5340

// @f4 0x1414c5380
// hknpWorldEx::onMaterialAddedSignal   hknpworld.cpp:3293
namespace f4m_1414c5390 {
uint64_t hknpThreadSafetyCheck_acquireReadAccess(uint64_t);
uint64_t hknpThreadSafetyCheck_releaseReadAccess(uint64_t);
uint64_t hkBitFieldBase_setSizeAndFill(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t hknpWorldEx_onMaterialAddedSignal(uint64_t arg1)
{
    hknpThreadSafetyCheck_acquireReadAccess((arg1 + 0x690));
    hknpThreadSafetyCheck_releaseReadAccess(arg1 + 0x690);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x5c8);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x30);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x5f0);
    if (value5 == value4) {
        return value3;
    }
    const uint64_t callResult3 = hkBitFieldBase_setSizeAndFill(arg1 + 0x5e0, 0, value4, 0);
    return callResult3;
}
}   // namespace f4m_1414c5390

// @f4 0x1414c53e0
// hknpWorldEx::onMaterialModifiedSignal   hknpworld.cpp:3287
namespace f4m_1414c53f0 {
class hknpThreadSafetyCheck  // src: symbol registry
{
public:
	void acquireReadAccess();
	void releaseReadAccess();
};

struct hknpShortId
{
	uint16_t value;
};

class hknpIdBitTracker
{
public:
	void hknpWorldEx_onMaterialModifiedSignal(hknpShortId a_id);

	uint8_t               unk000[0x5E0];
	uint32_t*             bits;         // 5E0
	uint8_t               unk5E8[0xA8];
	hknpThreadSafetyCheck threadCheck;  // 690
};

void hknpIdBitTracker::hknpWorldEx_onMaterialModifiedSignal(hknpShortId a_id)
{
	threadCheck.acquireReadAccess();
	threadCheck.releaseReadAccess();
	int32_t index = a_id.value;
	bits[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace f4m_1414c53f0

// @f4 0x1414c5440
// hknpWorldEx::onQualityModifiedSignal   hknpworld.cpp:3338
namespace f4m_1414c5450 {
struct UpdateQueue;
void hknpThreadSafetyCheck_acquireReadAccess(UpdateQueue* queue);
void hknpThreadSafetyCheck_releaseReadAccess(UpdateQueue* queue);

struct BitIndex {
    uint8_t value;
};

struct UpdateSystem {
    void hknpWorldEx_onQualityModifiedSignal(BitIndex bit);

    uint8_t unk000[0x5f8];
    uint32_t* dirtyBits;
    uint8_t unk600[0x90];
    uint8_t queue[8];
};

// Flushes the queue and marks the bit dirty.
void UpdateSystem::hknpWorldEx_onQualityModifiedSignal(BitIndex bit) {
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    int32_t index = bit.value;
    dirtyBits[index >> 5] |= 1 << (index & 0x1f);
}
}   // namespace f4m_1414c5450

// @f4 0x1414c54a0
// `anonymous namespace'::setupModifierManager   hknpworld.cpp:221
namespace f4m_1414c54b0 {
typedef uint64_t code_t(...);

void hknpModifierManager_addModifier(uint32_t *a1, uint32_t a2, int64_t *a3, int a4);
void hknpModifierManager_setSolver(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionDetector(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionFilter(int64_t a1, int64_t a2);

void setupModifierManager_f(int64_t a1, int64_t *a2, uint64_t a3, uint64_t a4, int64_t a5)
{
  uint32_t u1;
  uint32_t u2;

  if (*(short *)((int64_t)a2 + 10) != 0) {
    do {
      u1 = *(uint32_t *)(a2 + 1);
      u2 = (u1 - 1 ^ u1) & 0xffff ^ u1;
    } while (_InterlockedCompareExchange((long *)(a2 + 1), (long)(u2), (long)(u1)) != (long)(u1));
    if ((short)u2 == 0) {
      (**(code_t **)(*a2 + 0x18))(a2);
    }
  }
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x60, a2 + 2, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x80, a2 + 3, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x200000, a2 + 0xc, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x100000, a2 + 10, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x400000, a2 + 4, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x800000, a2 + 0xe, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x1000000, a2 + 0xb, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x2000000, a2 + 0xd, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x40, a2 + 5, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x80, a2 + 6, 1);
  *(int64_t **)(a5 + 0x550) = a2 + 7;
  *(int64_t **)(a5 + 0x558) = a2 + 8;
  *(int64_t **)(a5 + 0x560) = a2 + 9;
  int64_t ref = *(int64_t *)(a1 + 0xa8);
  if (ref != 0) {
    hknpModifierManager_setCollisionFilter(a5, ref);
  }
  hknpModifierManager_setCollisionDetector(a5, 1, (uint64_t)(a2 + 0x13));
  hknpModifierManager_setCollisionDetector(a5, 2, (uint64_t)(a2 + 0x11));
  hknpModifierManager_setCollisionDetector(a5, 6, (uint64_t)(a2 + 0xf));
  hknpModifierManager_setCollisionDetector(a5, 3, (uint64_t)(a2 + 0x15));
  hknpModifierManager_setCollisionDetector(a5, 4, (uint64_t)(a2 + 0x17));
  hknpModifierManager_setCollisionDetector(a5, 5, (uint64_t)(a2 + 0x19));
  hknpModifierManager_setCollisionDetector(a5, 0, (uint64_t)(a2 + 0x1b));
  hknpModifierManager_setSolver(a5, 0, a3);
  hknpModifierManager_setSolver(a5, 1, a4);
}
}   // namespace f4m_1414c54b0

// @f4 0x1414c5790
// `anonymous namespace'::_isCollisionEnabled<2,hknpShapeCastQuery>   hknpcollisionquerydispatcher.inl:72
namespace f4m_1414c57a0 {
// isCollisionEnabled_f: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct MessageData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t unknown18;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool isCollisionEnabled_f(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::isCollisionEnabled_f(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}
}   // namespace f4m_1414c57a0

// @f4 0x1414c5870
// `anonymous namespace'::_isCollisionEnabled<4,hknpClosestPointsQuery>   hknpcollisionquerydispatcher.inl:72
namespace f4m_1414c5880 {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};



unsigned char isCollisionEnabled_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_1414c5880

// @f4 0x1414c5a20
// `anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpCompressedMeshShape>   hknpcollisionquerydispatcher.inl:771
namespace f4m_1414c5a30 {
void hknpCompressedMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpCompressedMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_1414c5a30

// @f4 0x1414c5a70
// `anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpDynamicCompoundShape>   hknpcollisionquerydispatcher.inl:771
namespace f4m_1414c5a80 {
void hknpDynamicCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_2(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpDynamicCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_1414c5a80

// @f4 0x1414c5ac0
// `anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpExternMeshShape>   hknpcollisionquerydispatcher.inl:771
namespace f4m_1414c5ad0 {
void hknpExternMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_3(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpExternMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_1414c5ad0

// @f4 0x1414c5b10
// `anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpHeightFieldShape>   hknpcollisionquerydispatcher.inl:771
namespace f4m_1414c5b20 {
void hknpHeightFieldShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_4(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpHeightFieldShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_1414c5b20

// @f4 0x1414c5b60
// `anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpStaticCompoundShape>   hknpcollisionquerydispatcher.inl:771
namespace f4m_1414c5b70 {
void hknpStaticCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_5(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpStaticCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_1414c5b70

// @f4 0x1414c5dd0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c5de0 {
struct hkVector4_1414c5de0
{
    __m128 m_quad;
};

struct hkTransform_1414c5de0
{
    hkVector4_1414c5de0 m_col0;
    hkVector4_1414c5de0 m_col1;
    hkVector4_1414c5de0 m_col2;
    hkVector4_1414c5de0 m_translation;
};

struct QueryFilterData_1414c5de0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c5de0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c5de0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c5de0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c5de0* queryFilterData, void* targetShape, hkTransform_1414c5de0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c5de0* targetFilterData, void* queryInfo, const hkTransform_1414c5de0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c5de0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c5de0

// @f4 0x1414c5f50
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsCompressedMesh>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c5f60 {
struct hkVector4_1414c5f60
{
    __m128 m_quad;
};

struct hkTransform_1414c5f60
{
    hkVector4_1414c5f60 m_col0;
    hkVector4_1414c5f60 m_col1;
    hkVector4_1414c5f60 m_col2;
    hkVector4_1414c5f60 m_translation;
};

struct QueryFilterData_1414c5f60
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c5f60 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c5f60 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c5f60 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsCompressedMesh(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c5f60* queryFilterData, void* targetShape, hkTransform_1414c5f60* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_2(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c5f60* targetFilterData, void* queryInfo, const hkTransform_1414c5f60* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c5f60 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsCompressedMesh(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c5f60

// @f4 0x1414c60d0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsDynamicCompound>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c60e0 {
struct hkVector4_1414c60e0
{
    __m128 m_quad;
};

struct hkTransform_1414c60e0
{
    hkVector4_1414c60e0 m_col0;
    hkVector4_1414c60e0 m_col1;
    hkVector4_1414c60e0 m_col2;
    hkVector4_1414c60e0 m_translation;
};

struct QueryFilterData_1414c60e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c60e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c60e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c60e0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsDynamicCompound(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c60e0* queryFilterData, void* targetShape, hkTransform_1414c60e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_3(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c60e0* targetFilterData, void* queryInfo, const hkTransform_1414c60e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c60e0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsDynamicCompound(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c60e0

// @f4 0x1414c6250
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsExternMesh>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c6260 {
struct hkVector4_1414c6260
{
    __m128 m_quad;
};

struct hkTransform_1414c6260
{
    hkVector4_1414c6260 m_col0;
    hkVector4_1414c6260 m_col1;
    hkVector4_1414c6260 m_col2;
    hkVector4_1414c6260 m_translation;
};

struct QueryFilterData_1414c6260
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6260 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6260 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6260 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsExternMesh(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6260* queryFilterData, void* targetShape, hkTransform_1414c6260* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_4(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6260* targetFilterData, void* queryInfo, const hkTransform_1414c6260* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6260 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsExternMesh(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6260

// @f4 0x1414c63d0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsHeightField>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c63e0 {
struct hkVector4_1414c63e0
{
    __m128 m_quad;
};

struct hkTransform_1414c63e0
{
    hkVector4_1414c63e0 m_col0;
    hkVector4_1414c63e0 m_col1;
    hkVector4_1414c63e0 m_col2;
    hkVector4_1414c63e0 m_translation;
};

struct QueryFilterData_1414c63e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c63e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c63e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c63e0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsHeightField(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c63e0* queryFilterData, void* targetShape, hkTransform_1414c63e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_5(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c63e0* targetFilterData, void* queryInfo, const hkTransform_1414c63e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c63e0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsHeightField(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c63e0

// @f4 0x1414c6550
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsStaticCompound>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c6560 {
struct hkVector4_1414c6560
{
    __m128 m_quad;
};

struct hkTransform_1414c6560
{
    hkVector4_1414c6560 m_col0;
    hkVector4_1414c6560 m_col1;
    hkVector4_1414c6560 m_col2;
    hkVector4_1414c6560 m_translation;
};

struct QueryFilterData_1414c6560
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6560 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6560 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6560 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsStaticCompound(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6560* queryFilterData, void* targetShape, hkTransform_1414c6560* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_6(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6560* targetFilterData, void* queryInfo, const hkTransform_1414c6560* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6560 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsStaticCompound(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6560

// @f4 0x1414c66d0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c66e0 {
struct hkVector4_1414c66e0
{
    __m128 m_quad;
};

struct hkTransform_1414c66e0
{
    hkVector4_1414c66e0 m_col0;
    hkVector4_1414c66e0 m_col1;
    hkVector4_1414c66e0 m_col2;
    hkVector4_1414c66e0 m_translation;
};

struct QueryFilterData_1414c66e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c66e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c66e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c66e0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_externMeshVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c66e0* queryFilterData, void* targetShape, hkTransform_1414c66e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_7(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c66e0* targetFilterData, void* queryInfo, const hkTransform_1414c66e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c66e0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_externMeshVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c66e0

// @f4 0x1414c6850
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::heightFieldVsCompressedMesh>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414c6860 {
struct hkVector4_1414c6860
{
    __m128 m_quad;
};

struct hkTransform_1414c6860
{
    hkVector4_1414c6860 m_col0;
    hkVector4_1414c6860 m_col1;
    hkVector4_1414c6860 m_col2;
    hkVector4_1414c6860 m_translation;
};

struct QueryFilterData_1414c6860
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6860 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6860 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6860 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_heightFieldVsCompressedMesh(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6860* queryFilterData, void* targetShape, hkTransform_1414c6860* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_8(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6860* targetFilterData, void* queryInfo, const hkTransform_1414c6860* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6860 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_heightFieldVsCompressedMesh(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6860

// @f4 0x1414c6b20
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpCompressedMeshShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1414c6b30 {
// src: PC_PDB_2019 0x1414c6b30

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6b30 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6b30
}   // namespace f4m_1414c6b30

// @f4 0x1414c6d50
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpDynamicCompoundShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1414c6d60 {
// src: PC_PDB_2019 0x1414c6d60

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6d60 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_2(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_2(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6d60
}   // namespace f4m_1414c6d60

// @f4 0x1414c6f80
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpExternMeshShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1414c6f90 {
// src: PC_PDB_2019 0x1414c6f90

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6f90 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_3(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_3(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6f90
}   // namespace f4m_1414c6f90

// @f4 0x1414c71b0
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpHeightFieldShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1414c71c0 {
// src: PC_PDB_2019 0x1414c71c0

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_4(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c71c0 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_4(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_4(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c71c0
}   // namespace f4m_1414c71c0

// @f4 0x1414c73e0
// `anonymous namespace'::hknpCastShapeFuncs::shapeCastFlipped<&`anonymous namespace'::hknpCastShapeFuncs::castShapeFunc<hknpStaticCompoundShape> >   hknpcollisionquerydispatcher.inl:723
namespace f4m_1414c73f0 {
// src: PC_PDB_2019 0x1414c73f0

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_5(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c73f0 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_5(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_5(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c73f0
}   // namespace f4m_1414c73f0

// @f4 0x1414c78b0
// `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>   hknpcollisionquerydispatcher.inl:276
namespace f4m_1414c78c0 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>.
// src: PC_PDB_2019 0x1414c78c0
static const int UNWRAP = 1;
void unwrapLodShapeClosestPointsFunc_f(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_1414c78c0

// @f4 0x1414c7b80
// `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>   hknpcollisionquerydispatcher.inl:276
namespace f4m_1414c7b90 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>.
// src: PC_PDB_2019 0x1414c7b90
void unwrapLodShapeClosestPointsFunc_2(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2((int)updatedQuery.m_levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_closestPointsFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_1414c7b90

// @f4 0x1414c7eb0
// `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>   hknpcollisionquerydispatcher.inl:276
namespace f4m_1414c7ec0 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>.
// src: PC_PDB_2019 0x1414c7ec0
static const int UNWRAP = 0;
void unwrapLodShapeClosestPointsFunc_3(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lod = hkMath::min2((int)updatedQuery.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_1414c7ec0

// @f4 0x1414c8ae0
// `anonymous namespace'::unwrapMaskedShapeClosestPointsFunc<1>   hknpcollisionquerydispatcher.inl:212
namespace f4m_1414c8af0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c8af0
template <>
void unwrapMaskedShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414c8af0

// @f4 0x1414c8d70
// `anonymous namespace'::unwrapMaskedShapeClosestPointsFunc<2>   hknpcollisionquerydispatcher.inl:212
namespace f4m_1414c8d80 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c8d80
template <>
void unwrapMaskedShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414c8d80

// @f4 0x1414c9000
// `anonymous namespace'::unwrapMaskedShapeClosestPointsFunc<0>   hknpcollisionquerydispatcher.inl:212
namespace f4m_1414c9010 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c9010
template <>
void unwrapMaskedShapeClosestPointsFunc<0>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    updatedQuery.m_shape = maskedShape->m_shape;

    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, targetShape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414c9010

// @f4 0x1414c9280
// `anonymous namespace'::unwrapMaskedShapeShapeCastFunc<1>   hknpcollisionquerydispatcher.inl:244
namespace f4m_1414c9290 {
// src: PC_PDB_2019 0x1414c9290
class hknpBody;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
class hkRefCountedProperties;

struct hknpShapeType
{
    enum Enum { NUM_SHAPE_TYPES = 20 };
};

struct hknpCollisionDispatchType
{
    enum Enum { NUM_DISPATCH_TYPES = 11 };
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};

    virtual hknpShapeType::Enum getType() const;

    __declspec(align(8)) hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: RTTI hknpMaskedShape. Member names describe the wrapped shape and its mask.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    hknpShapeKeyMask* m_childShapeKeyMask;
    const hknpShapeKeyMask* m_shapeKeyMask;
};

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    hknpQueryFilterData() {}
    hknpQueryFilterData(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }
};

// src: reasoned names for the key and its bit count.
struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numKeyBits;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld),
          m_shapeKeyMask(other.m_shapeKeyMask)
    {
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }
};

struct hknpCollisionQueryType
{
    enum Enum { SHAPE_CAST = 2 };
};

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;

        FilterInput(const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                    const hknpShape* shape)
            : m_filterData(filterData), m_body(shapeInfo.m_body), m_rootShape(shapeInfo.m_rootShape),
              m_parentShape(shapeInfo.m_parentShape), m_shapeKey(shapeInfo.m_shapeKeyPath.m_key),
              m_shape(shape)
        {}
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryIsA,
                                    const FilterInput& query, const FilterInput& target) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<int> m_levelOfDetail;
};

// src: reasoned names for the ray origin, direction, and inverse direction.
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpClosestPointsQuery;

// src: reasoned names for the shape type map and query dispatch tables.
class hknpCollisionQueryDispatcherBase
{
public:
    typedef void (*ClosestPointsFunc)(
        hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&,
        bool, hknpCollisionQueryCollector*);
    typedef void (*ShapeCastFunc)(
        hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&,
        bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

    hknpCollisionDispatchType::Enum m_shapeTypeToDispatchType[hknpShapeType::NUM_SHAPE_TYPES];
    ClosestPointsFunc m_closestPointsFuncs[hknpCollisionDispatchType::NUM_DISPATCH_TYPES]
                                        [hknpCollisionDispatchType::NUM_DISPATCH_TYPES];
    ShapeCastFunc m_shapeCastFuncs[hknpCollisionDispatchType::NUM_DISPATCH_TYPES]
                                 [hknpCollisionDispatchType::NUM_DISPATCH_TYPES];
};

namespace
{
template <int MaskedShapes>
void unwrapMaskedShapeShapeCastFunc(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);

template <>
// src: PC_PDB_2019 0x1414c9290
void unwrapMaskedShapeShapeCastFunc<1>(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery;
    hkString::memCpy16<sizeof(updatedQuery)>(&updatedQuery, &query);
    hknpShapeQueryInfo updatedQueryShapeInfo = queryShapeInfo;
    updatedQueryShapeInfo.m_shapeKeyMask = nullptr;
    hknpShapeQueryInfo updatedTargetShapeInfo = targetShapeInfo;

    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_shapeKeyMask;
    targetShape = maskedTargetShape->m_childShape;

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;
    if (updatedQuery.m_filter)
    {
        const hknpCollisionFilter::FilterInput queryInput(updatedQuery.m_filterData,
                                                         updatedQueryShapeInfo, updatedQuery.m_shape);
        const hknpCollisionFilter::FilterInput targetInput(targetShapeFilterData,
                                                          updatedTargetShapeInfo, targetShape);
        if (!updatedQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,
                                                       !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    const hknpShapeType::Enum queryType = updatedQuery.m_shape->getType();
    const hknpCollisionDispatchType::Enum queryDispatchType =
        queryContext->m_dispatcher->m_shapeTypeToDispatchType[queryType];
    const hknpShapeType::Enum targetType = targetShape->getType();
    const hknpCollisionDispatchType::Enum targetDispatchType =
        queryContext->m_dispatcher->m_shapeTypeToDispatchType[targetType];
    dispatcher->m_shapeCastFuncs[queryDispatchType][targetDispatchType](
        queryContext, updatedQuery, updatedQueryShapeInfo, targetShape, targetShapeFilterData,
        updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace f4m_1414c9290

// @f4 0x1414c9800
// `anonymous namespace'::unwrapMaskedShapeShapeCastFunc<0>   hknpcollisionquerydispatcher.inl:244
namespace f4m_1414c9810 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpBody;
class hkRefCountedProperties;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;
struct hknpCollisionQueryContext;
struct hknpBodyIdPair;
struct hknpClosestPointsQuery;
class hknpWorld;
namespace hknpCollisionQueryType { enum Enum : int; }

// Failed material lookups return the 16-bit invalid handle.
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;                       // 00
    hkPadSpu<unsigned int> m_collisionFilterInfo;      // 04
    hkPadSpu<unsigned __int64> m_userData;             // 08
};

struct hknpShapeKeyPath
{
    unsigned int uiUnknown00;  // meaning unknown
    int uiUnknown04;  // meaning unknown
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                     // 00
    hkPadSpu<const hknpShape*> m_rootShape;               // 08
    hkPadSpu<const hknpShape*> m_parentShape;             // 10
    hknpShapeKeyPath m_shapeKeyPath;                      // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;         // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;     // 28
    hkPadSpu<float> m_shapeConvexRadius;                  // 30
    hkPadSpu<unsigned int> m_shapeIsScaled;               // 34
    hkPadSpu<unsigned int> m_shapeScaleMode;              // 38
    hkVector4f m_shapeScale;                              // 40
    hkVector4f m_shapeScaleOffset;                        // 50
};

namespace hknpShapeType { enum Enum : int; }
namespace hknpCollisionDispatchType { enum Enum : int; }

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;

    virtual hknpShapeType::Enum getType() const;

    hkFlags<FlagsEnum, unsigned short> m_flags;               // 10
    unsigned char m_numShapeKeyBits;      // 12
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;         // 13
    float m_convexRadius;                 // 14
    unsigned __int64 m_userData;          // 18
    hkRefCountedProperties* m_properties;                   // 20
};

// Layout follows the masked-shape and scaled-convex-shape layouts.
class __declspec(align(16)) hknpDecoratorShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* uiUnknown30;  // meaning unknown
    int uiUnknown38;  // meaning unknown
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    hknpShapeKeyMask* m_mask;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData uiUnknown00;  // meaning unknown
        hkPadSpu<const hknpBody*> uiUnknown10;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown18;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown20;  // meaning unknown
        hkPadSpu<unsigned int> uiUnknown28;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown30;  // meaning unknown
    };

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct __declspec(align(16)) hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> uiUnknown00;  // meaning unknown
    hknpQueryFilterData m_filterData;             // 08
    hkPadSpu<unsigned char> m_levelOfDetail;      // 18
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;           // 20
    hkcdRay m_ray;                                // 30
    hkPadSpu<float> m_accuracy;                   // 60
    hkPadSpu<float> m_startTolerance;             // 64
    hkPadSpu<float> m_hitTolerance;               // 68
    hkPadSpu<const hknpBody*> m_body;             // 70
};

typedef void (*ShapeCastFunction)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                  const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                  const hknpQueryFilterData& targetShapeFilterData,
                                  const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                  bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                  hknpCollisionQueryCollector* startCollector);

// Dispatcher tables use shape-type rows and columns.
struct hknpCollisionQueryDispatcherBase
{
    int uiUnknown00[20];  // Maps shape types to dispatch indices.
    // Closest-points dispatch table preceding the shape-cast table.
    void (*uiUnknown50[11][11])(
        hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
        const hkTransformf&, bool, hknpCollisionQueryCollector*);
    ShapeCastFunction uiUnknown418[11][11];  // Shape-cast dispatch table.
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 00
};

namespace {

template <int N>
void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x1414c9810
template <>
void unwrapMaskedShapeShapeCastFunc<0>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                       bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo;
    updatedQueryShapeInfo.m_body = queryShapeInfo.m_body;
    updatedQueryShapeInfo.m_rootShape = queryShapeInfo.m_rootShape;
    updatedQueryShapeInfo.m_parentShape = queryShapeInfo.m_parentShape;
    updatedQueryShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
    updatedQueryShapeInfo.m_shapeToWorld = queryShapeInfo.m_shapeToWorld;
    updatedQueryShapeInfo.m_shapeKeyMask = nullptr;
    updatedQueryShapeInfo.m_shapeIsScaled = queryShapeInfo.m_shapeIsScaled;
    updatedQueryShapeInfo.m_shapeScaleMode = queryShapeInfo.m_shapeScaleMode;
    updatedQueryShapeInfo.m_shapeConvexRadius = queryShapeInfo.m_shapeConvexRadius;
    updatedQueryShapeInfo.m_shapeScale = queryShapeInfo.m_shapeScale;
    updatedQueryShapeInfo.m_shapeScaleOffset = queryShapeInfo.m_shapeScaleOffset;
    hknpShapeQueryInfo updatedTargetShapeInfo;
    updatedTargetShapeInfo.m_body = targetShapeInfo.m_body;
    updatedTargetShapeInfo.m_rootShape = targetShapeInfo.m_rootShape;
    updatedTargetShapeInfo.m_parentShape = targetShapeInfo.m_parentShape;
    updatedTargetShapeInfo.m_shapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    updatedTargetShapeInfo.m_shapeToWorld = targetShapeInfo.m_shapeToWorld;
    updatedTargetShapeInfo.m_shapeKeyMask = nullptr;
    updatedTargetShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    updatedTargetShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    updatedTargetShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    updatedTargetShapeInfo.m_shapeScale = targetShapeInfo.m_shapeScale;
    updatedTargetShapeInfo.m_shapeScaleOffset = targetShapeInfo.m_shapeScaleOffset;

    // Unwrap the query shape: cast its core shape, filtered by its key mask.
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(updatedQuery.m_shape.val());
    updatedQueryShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    const hknpShape* coreShape = maskedShape->uiUnknown30;
    updatedQuery.m_shape = coreShape;

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.uiUnknown00.val())
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.uiUnknown00 = updatedQuery.m_filterData;
        shapeInputA.uiUnknown10 = updatedQueryShapeInfo.m_body;
        shapeInputA.uiUnknown18 = updatedQueryShapeInfo.m_rootShape;
        shapeInputA.uiUnknown20 = updatedQueryShapeInfo.m_parentShape;
        shapeInputA.uiUnknown28 = updatedQueryShapeInfo.m_shapeKeyPath.uiUnknown00;
        shapeInputA.uiUnknown30 = coreShape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.uiUnknown00 = targetShapeFilterData;
        shapeInputB.uiUnknown10 = updatedTargetShapeInfo.m_body;
        shapeInputB.uiUnknown18 = updatedTargetShapeInfo.m_rootShape;
        shapeInputB.uiUnknown20 = updatedTargetShapeInfo.m_parentShape;
        shapeInputB.uiUnknown28 = updatedTargetShapeInfo.m_shapeKeyPath.uiUnknown00;
        shapeInputB.uiUnknown30 = targetShape;

        if (!updatedQuery.uiUnknown00->isCollisionEnabled(
                static_cast<hknpCollisionQueryType::Enum>(2), !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const hknpShapeType::Enum queryShapeType = updatedQuery.m_shape->getType();
    const int queryType = queryContext->m_dispatcher->uiUnknown00[queryShapeType];
    const hknpShapeType::Enum targetShapeType = targetShape->getType();
    const int targetType = queryContext->m_dispatcher->uiUnknown00[targetShapeType];
    dispatcher->uiUnknown418[queryType][targetType](
        queryContext, updatedQuery, updatedQueryShapeInfo, targetShape, targetShapeFilterData,
        updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
}   // namespace f4m_1414c9810

// @f4 0x1414c9ac0
// `anonymous namespace'::unwrapScaledConvexShapeClosestPointsFunc<1>   hknpcollisionquerydispatcher.inl:354
namespace f4m_1414c9ad0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c9ad0
template <>
void unwrapScaledConvexShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414c9ad0

// @f4 0x1414c9d80
// `anonymous namespace'::unwrapScaledConvexShapeClosestPointsFunc<2>   hknpcollisionquerydispatcher.inl:354
namespace f4m_1414c9d90 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c9d90
template <>
void unwrapScaledConvexShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledQueryShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_childShape;
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledTargetShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414c9d90

// @f4 0x1414ca0a0
// `anonymous namespace'::unwrapScaledConvexShapeClosestPointsFunc<0>   hknpcollisionquerydispatcher.inl:354
namespace f4m_1414ca0b0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414ca0b0
template <>
void unwrapScaledConvexShapeClosestPointsFunc<0>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    updatedQuery.m_shape = scaledShape->m_childShape;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        targetShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414ca0b0

// @f4 0x1414ca360
// `anonymous namespace'::unwrapScaledConvexShapeShapeCastFunc<1>   hknpcollisionquerydispatcher.inl:389
namespace f4m_1414ca370 {
typedef __m128 hkQuadFloat32;

// Havok's vector constants (one and epsilon).
extern const hkQuadFloat32 DAT_143828480;
extern const hkQuadFloat32 DAT_143828680;

// Storage padded for the SPU (a plain wrapper on the PC).
template <class T>
struct hkPadSpu {
    void operator=(const T& arValue) { m_storage = arValue; }
    operator T() const { return m_storage; }

    T m_storage;
};

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& arOther) { m_quad = arOther.m_quad; }
    void operator=(const hkVector4f& arOther) { m_quad = arOther.m_quad; }

    // True when the first three components equal those of the other vector within the tolerance.
    bool allEqual3(const hkVector4f& arOther, const hkQuadFloat32& arEpsilon) const {
        const hkQuadFloat32 kDiff = _mm_sub_ps(m_quad, arOther.m_quad);
        const hkQuadFloat32 kAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(kDiff), 1), 1));
        const int iMask = _mm_movemask_ps(_mm_cmple_ps(kAbs, arEpsilon));
        return (iMask & 7) == 7;
    }

    hkQuadFloat32 m_quad;
};

class hknpShape {
public:
    virtual ~hknpShape();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;

    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    const void* m_properties;
    uint64_t m_reserved;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

struct hknpQueryFilterData {
    void operator=(const hknpQueryFilterData& arOther) {
        m_materialId = arOther.m_materialId;
        m_collisionFilterInfo = arOther.m_collisionFilterInfo;
        m_userData = arOther.m_userData;
    }

    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int m_size;
};

struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& arOther) {
        m_body = arOther.m_body;
        m_rootShape = arOther.m_rootShape;
        m_parentShape = arOther.m_parentShape;
        m_shapeKeyPath = arOther.m_shapeKeyPath;
        m_shapeToWorld = arOther.m_shapeToWorld;
        m_shapeKeyMask = NULL;
        m_shapeIsScaled = arOther.m_shapeIsScaled;
        m_shapeScaleMode = arOther.m_shapeScaleMode;
        m_shapeScale = arOther.m_shapeScale;
        m_shapeScaleOffset = arOther.m_shapeScaleOffset;
        m_shapeConvexRadius = arOther.m_shapeConvexRadius;
    }

    hkPadSpu<const void*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const void*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<int> m_shapeIsScaled;
    hkPadSpu<int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const void* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        uint32_t m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void dummy4();
    virtual bool isCollisionEnabled(int aeQueryType, bool abTargetShapeIsB, const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;
};

__declspec(align(16)) struct hknpClosestPointsQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t m_reserved18;
    const hknpShape* m_shape;
    uint64_t m_reserved28;
    uint64_t m_reserved30;
    uint64_t m_reserved38;
    hkQuadFloat32 m_data40;
    hkQuadFloat32 m_data50;
    hkQuadFloat32 m_data60;
    hkQuadFloat32 m_data70;
};

struct hknpCollisionQueryContext;

typedef void (*ClosestPointsFunc)(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                                  const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                                  const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                                  const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown);

struct hknpCollisionQueryDispatcher {
    int m_dispatchTypes[0x106];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
};

// Closest points against a scaled convex shape: applies the scale to the target info and dispatches to the child shape.
void unwrapScaledConvexShapeShapeCastFunc_f(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                   const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                   const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                   const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown) {
    const hknpScaledConvexShapeBase& kScaled = static_cast<const hknpScaledConvexShapeBase&>(arTargetShape);
    hknpClosestPointsQuery kQuery = arQuery;
    hknpShapeQueryInfo kQueryShapeInfo(arQueryShapeInfo);
    hknpShapeQueryInfo kTargetShapeInfo(arTargetShapeInfo);
    kTargetShapeInfo.m_shapeConvexRadius = arTargetShape.m_convexRadius;
    hkVector4f kOne;
    kOne.m_quad = DAT_143828480;
    if (!kScaled.m_scale.allEqual3(kOne, DAT_143828680)) {
        kTargetShapeInfo.m_shapeIsScaled = 1;
        kTargetShapeInfo.m_shapeScale = kScaled.m_scale;
        kTargetShapeInfo.m_shapeScaleOffset = kScaled.m_translation;
    }
    const hknpShape* pChildShape = kScaled.m_childShape;
    ClosestPointsFunc (*pFuncs)[11] = arQueryContext.m_dispatcher->m_closestPointsFuncs;
    if (kQuery.m_filter) {
        hknpCollisionFilter::FilterInput kShapeInputA;
        const hknpQueryFilterData& rQueryFilterData = kQuery.m_filterData;
        kShapeInputA.m_filterData = rQueryFilterData;
        kShapeInputA.m_body = kQueryShapeInfo.m_body;
        kShapeInputA.m_rootShape = kQueryShapeInfo.m_rootShape;
        kShapeInputA.m_parentShape = kQueryShapeInfo.m_parentShape;
        kShapeInputA.m_shapeKey = kQueryShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputA.m_shape = kQuery.m_shape;
        hknpCollisionFilter::FilterInput kShapeInputB;
        kShapeInputB.m_filterData = arTargetShapeFilterData;
        kShapeInputB.m_body = kTargetShapeInfo.m_body;
        kShapeInputB.m_rootShape = kTargetShapeInfo.m_rootShape;
        kShapeInputB.m_parentShape = kTargetShapeInfo.m_parentShape;
        kShapeInputB.m_shapeKey = kTargetShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputB.m_shape = pChildShape;
        if (!kQuery.m_filter->isCollisionEnabled(2, !abQueryAndTargetSwapped, kShapeInputA, kShapeInputB)) {
            return;
        }
    }
    const int iTypeA = arQueryContext.m_dispatcher->m_dispatchTypes[kQuery.m_shape->getType()];
    pFuncs[iTypeA][arQueryContext.m_dispatcher->m_dispatchTypes[pChildShape->getType()]](
        arQueryContext, kQuery, kQueryShapeInfo, *pChildShape, arTargetShapeFilterData, kTargetShapeInfo, apQueryToTarget,
        abQueryAndTargetSwapped, apCollector, apUnknown);
}
}   // namespace f4m_1414ca370

// @f4 0x1414cb8d0
// hknpDefaultModifierSet::hknpDefaultModifierSet
namespace f4m_1414cb8e0 {
// src: PC_PDB_2019 0x1414cb8e0
class hkReferencedObject { public: virtual void Slot0(); uint32_t m_memSizeAndFlags; hkReferencedObject() { m_memSizeAndFlags = 0xffff0001; } };
class hknpManifoldEventCreator { public: hknpManifoldEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseEventCreator { public: hknpContactImpulseEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseClippedEventCreator { public: hknpContactImpulseClippedEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceEventCreator { public: hknpConstraintForceEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceExceededEventCreator { public: hknpConstraintForceExceededEventCreator() {} virtual void Slot0(); };
class hknpNeighborWeldingModifier { public: hknpNeighborWeldingModifier() {} virtual void Slot0(); };
class hknpMotionWeldingModifier { public: hknpMotionWeldingModifier() {} virtual void Slot0(); };
class hknpTriangleWeldingModifier { public: hknpTriangleWeldingModifier() {} virtual void Slot0(); };
class hknpRestitutionModifier { public: hknpRestitutionModifier() {} virtual void Slot0(); };
class hknpSoftContactModifier { public: hknpSoftContactModifier() {} virtual void Slot0(); };
class hknpTriggerModifier { public: hknpTriggerModifier() {} virtual void Slot0(); };
class hknpSurfaceVelocityModifier { public: hknpSurfaceVelocityModifier(); virtual void Slot0(); };
class hknpMassChangerModifier { public: hknpMassChangerModifier() {} virtual void Slot0(); };
class hknpShapeKeyArrayCacheCdDetector { public: hknpShapeKeyArrayCacheCdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpSetShapeKeyACdDetector { public: hknpSetShapeKeyACdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexConvexCollisionDetector { public: hknpConvexConvexCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexCompositeCollisionDetector { public: hknpConvexCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpCompositeCompositeCollisionDetector { public: hknpCompositeCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpSignedDistanceFieldCollisionDetector { public: hknpSignedDistanceFieldCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpTriggerCollisionDetector { public: hknpTriggerCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpDefaultModifierSet : public hkReferencedObject {
public:
    hknpDefaultModifierSet();
    hknpManifoldEventCreator m_ManifoldEventCreator;
    hknpContactImpulseEventCreator m_ContactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_ContactImpulseClippedEventCreator;
    hknpConstraintForceEventCreator m_ConstraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_ConstraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_NeighborWeldingModifier;
    hknpMotionWeldingModifier m_MotionWeldingModifier;
    hknpTriangleWeldingModifier m_TriangleWeldingModifier;
    hknpRestitutionModifier m_RestitutionModifier;
    hknpSoftContactModifier m_SoftContactModifier;
    hknpTriggerModifier m_TriggerModifier;
    hknpSurfaceVelocityModifier m_SurfaceVelocityModifier;
    hknpMassChangerModifier m_MassChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_ShapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_SetShapeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_ConvexConvexCollisionDetector;
    hknpConvexCompositeCollisionDetector m_ConvexCompositeCollisionDetector;
    hknpCompositeCompositeCollisionDetector m_CompositeCompositeCollisionDetector;
    hknpSignedDistanceFieldCollisionDetector m_SignedDistanceFieldCollisionDetector;
    hknpTriggerCollisionDetector m_TriggerCollisionDetector;
};

hknpDefaultModifierSet::hknpDefaultModifierSet() {}
}   // namespace f4m_1414cb8e0

// @f4 0x1414ccf10
// hknpCollisionCacheStream::~hknpCollisionCacheStream
namespace f4m_1414ccf20 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void hknpCollisionCacheStream_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414ccf20

// @f4 0x1414cd4c0
// hknpWorldSignals::~hknpWorldSignals
namespace f4m_1414cd4d0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Member30_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Member40_Object
{
	char data[0x8];
};

struct Member48_Object
{
	char data[0x8];
};

struct Member50_Object
{
	char data[0x8];
};

struct Member58_Object
{
	char data[0x8];
};

struct Member60_Object
{
	char data[0x8];
};

struct Member68_Object
{
	char data[0x8];
};

struct Member70_Object
{
	char data[0x8];
};

struct Member78_Object
{
	char data[0x8];
};

struct Member80_Object
{
	char data[0x8];
};

struct Member88_Object
{
	char data[0x8];
};

struct Member90_Object
{
	char data[0x8];
};

struct Member98_Object
{
	char data[0x8];
};

struct Membera0_Object
{
	char data[0x8];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

struct Memberc0_Object
{
	char data[0x8];
};

struct Memberc8_Object
{
	char data[0x8];
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Memberd8_Object
{
	char data[0x8];
};

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
	Member28_Object k28;
	Member30_Object k30;
	Member38_Object k38;
	Member40_Object k40;
	Member48_Object k48;
	Member50_Object k50;
	Member58_Object k58;
	Member60_Object k60;
	Member68_Object k68;
	Member70_Object k70;
	Member78_Object k78;
	Member80_Object k80;
	Member88_Object k88;
	Member90_Object k90;
	Member98_Object k98;
	Membera0_Object ka0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
	Memberb8_Object kb8;
	Memberc0_Object kc0;
	Memberc8_Object kc8;
	Memberd0_Object kd0;
	Memberd8_Object kd8;
	Membere0_Object ke0;
};

void hkSignal_destroy(void*);

void hknpWorldSignals_dtor(Object* apThis)
{
	hkSignal_destroy(&apThis->ke0);
	hkSignal_destroy(&apThis->kd8);
	hkSignal_destroy(&apThis->kd0);
	hkSignal_destroy(&apThis->kc8);
	hkSignal_destroy(&apThis->kc0);
	hkSignal_destroy(&apThis->kb8);
	hkSignal_destroy(&apThis->kb0);
	hkSignal_destroy(&apThis->ka8);
	hkSignal_destroy(&apThis->ka0);
	hkSignal_destroy(&apThis->k98);
	hkSignal_destroy(&apThis->k90);
	hkSignal_destroy(&apThis->k88);
	hkSignal_destroy(&apThis->k80);
	hkSignal_destroy(&apThis->k78);
	hkSignal_destroy(&apThis->k70);
	hkSignal_destroy(&apThis->k68);
	hkSignal_destroy(&apThis->k60);
	hkSignal_destroy(&apThis->k58);
	hkSignal_destroy(&apThis->k50);
	hkSignal_destroy(&apThis->k48);
	hkSignal_destroy(&apThis->k40);
	hkSignal_destroy(&apThis->k38);
	hkSignal_destroy(&apThis->k30);
	hkSignal_destroy(&apThis->k28);
	hkSignal_destroy(&apThis->k20);
	hkSignal_destroy(&apThis->k18);
	hkSignal_destroy(&apThis->k10);
	hkSignal_destroy(&apThis->k8);
	hkSignal_destroy(apThis);
}
}   // namespace f4m_1414cd4d0

// @f4 0x1414cda80
// hknpMultithreadedSimulation::operator new   hknpmultithreadedsimulation.h:32
namespace f4m_1414cda90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpMultithreadedSimulation_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x1a0);
}
}   // namespace f4m_1414cda90

// @f4 0x1414cf1f0
// hkPrimaryCommandDispatcher::`scalar deleting destructor'
namespace f4m_1414cf200 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPrimaryCommandDispatcher_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1414cf200(void* self, uint32_t flags) {
    hkPrimaryCommandDispatcher_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace f4m_1414cf200

// @f4 0x1414cf360
// hknpCollisionCacheManager::`scalar deleting destructor'
namespace f4m_1414cf370 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCollisionCacheManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1414cf370(void* self, uint32_t flags) {
    hknpCollisionCacheManager_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xc40);
    }
    return self;
}
}   // namespace f4m_1414cf370

// @f4 0x1414cf3e0
// hknpCollisionQueryDispatcherBase::`scalar deleting destructor'
namespace f4m_1414cf3f0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct ThreadData_1414cf3f0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    void* region;                    
};

struct Region_1414cf3f0
{
    void* vtable;                    
};

struct HandlerVtable_1414cf3f0
{
    void* unk00;
    void* unk08;
    void (*release)(Region_1414cf3f0* region, void* object, uint32_t size);
};

void* hknpCollisionQueryDispatcherBase_scalar_deleting_destructor(void* object, uint8_t shouldRelease)
{
    void* result = object;
    if ((shouldRelease & 1) != 0 && object != 0)
    {
        void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        Region_1414cf3f0* region = (Region_1414cf3f0*)*(void**)((uint8_t*)tls + 0x58);
        HandlerVtable_1414cf3f0* vtable = (HandlerVtable_1414cf3f0*)region->vtable;
        vtable->release(region, object, 0x7e0);
    }
    return result;
}
}   // namespace f4m_1414cf3f0

// @f4 0x1414cf490
// hknpConstraint::`scalar deleting destructor'
namespace f4m_1414cf4a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpConstraint;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hknpConstraint
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x16];
    unsigned short m26; // +0x26
    void* m28; // +0x28
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree(void*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x1414cf4a0 (hknpConstraint scalar deleting destructor)
hknpConstraint* hknpConstraint_ScalarDeletingDestructor(hknpConstraint* self, int flags)
{
    void* value3 = self->m28;
    if ((unsigned __int64)((unsigned __int64)self->m28) > 1)
    {
        void* value = self->m28;
        int value2 = self->m26;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(value, value2);
        value3 = value;
    }
    if (self->m8 != 0)
    {
        HkRemoveReference(self->m8);
    }
    self->m8 = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(self, 0x38);
    }
    return self;
}
}   // namespace f4m_1414cf4a0

// @f4 0x1414cf570
// hknpConstraintAtomSolver::`scalar deleting destructor'
namespace f4m_1414cf580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414cf580(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf580

// @f4 0x1414cf810
// hknpDeactivationManager::`scalar deleting destructor'
namespace f4m_1414cf820 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpDeactivationManager_dtor();

struct ThreadData_1414cf820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* manager;
};

struct ManagerVtable_1414cf820
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* object, void* arg, uint32_t size);
};

void* hknpDeactivationManager_scalar_deleting_destructor(void* object, int flags)
{
    hknpDeactivationManager_dtor();

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData_1414cf820* data = (ThreadData_1414cf820*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* manager = data->manager;
        ManagerVtable_1414cf820* vtable = *(ManagerVtable_1414cf820**)manager;
        vtable->unk10(manager, object, 0xc8);
    }

    return object;
}
}   // namespace f4m_1414cf820

// @f4 0x1414cfa20
// hknpModifierManager::`scalar deleting destructor'
namespace f4m_1414cfa30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpModifierManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1414cfa30(void* self, uint32_t flags) {
    hknpModifierManager_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x618);
    }
    return self;
}
}   // namespace f4m_1414cfa30

// @f4 0x1414cfb50
// hknpPostCollideTask::`scalar deleting destructor'
namespace f4m_1414cfb60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414cfb60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cfb60

// @f4 0x1414cfbb0
// hknpPostSolveTask::`scalar deleting destructor'
namespace f4m_1414cfbc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414cfbc0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cfbc0

// @f4 0x1414cfd30
// hknpSimulationContext::`scalar deleting destructor'
namespace f4m_1414cfd40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpSimulationContext_dtor(void* object, uint32_t flags);

struct Manager_1414cfd40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t kind);
};

struct TLS_1414cfd40
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    Manager_1414cfd40* manager;      
};

void* hknpSimulationContext_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hknpSimulationContext_dtor(object, flags);
    if ((flags & 1) != 0 && object != 0)
    {
        TLS_1414cfd40* tls = (TLS_1414cfd40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->manager->unk10(object, 0x2fb0);
    }
    return object;
}
}   // namespace f4m_1414cfd40

// @f4 0x1414cffc0
// hknpWorld::`scalar deleting destructor'
namespace f4m_1414cffd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorld_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414cffd0(hkObj* self, uint32_t flags) {
    hknpWorld_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x6d0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cffd0

// @f4 0x1414d0020
// hknpWorldEx::_allocateBody   hknpworld.cpp:279
namespace f4m_1414d0030 {
struct Result { char data[0x20]; };
struct Cache {
    int hknpBodyManager_freeDestroyedBodyIds();
    void hknpBodyManager_allocateBody(Result*);
};
struct Builder { void hkSignal2_fire_3(void* owner, Cache* cache); };
struct Owner {
    char pad[0x10]; Cache cache; char pad2[0x23]; int state; char pad3[0x4c0 - 0x38]; Builder builder;
    Result hknpWorldEx_allocateBody();
};
Result Owner::hknpWorldEx_allocateBody() {
    if (state == 0x7fffffff) {
        if (cache.hknpBodyManager_freeDestroyedBodyIds() == 0) {
            builder.hkSignal2_fire_3(this, &cache);
            cache.hknpBodyManager_freeDestroyedBodyIds();
        }
    }
    Result r;
    cache.hknpBodyManager_allocateBody(&r);
    return r;
}
}   // namespace f4m_1414d0030

// @f4 0x1414d0090
// hknpWorldEx::_allocateConstraint   hknpworld.cpp:309
namespace f4m_1414d00a0 {
extern void hkSignal2_fire_4(uint64_t, uint64_t, uint64_t);
extern void hknpConstraintManager_allocateConstraint(uint64_t, uint64_t);
extern uint32_t hknpConstraintManager_freeDestroyedConstraintIds(uint64_t);

uint64_t hknpWorldEx_allocateConstraint(int64_t argument1,uint64_t argument2)
{
  int value1;

  if ((*(int *)(argument1 + 0x13c) == 0x7fffffff) &&
     (value1 = hknpConstraintManager_freeDestroyedConstraintIds((uint64_t)(argument1 + 0x120)), value1 == 0)) {
    hkSignal2_fire_4((uint64_t)(argument1 + 0x540), (uint64_t)(argument1), (uint64_t)(argument1 + 0x120));
    hknpConstraintManager_freeDestroyedConstraintIds((uint64_t)(argument1 + 0x120));
  }
  hknpConstraintManager_allocateConstraint((uint64_t)(argument1 + 0x120), (uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1414d00a0

// @f4 0x1414d0110
// hknpWorldEx::_allocateMotion   hknpworld.cpp:294
namespace f4m_1414d0120 {
class World;

// Index of a motion slot; 0x7fffffff marks an invalid index.
struct MotionId
{
    uint32_t value;

    MotionId() {}
};

struct MotionManager
{
    void* unk00;
    void* motions;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t firstFree;

    int hknpMotionManager_deleteMarkedMotions();
    MotionId hknpMotionManager_allocateMotion();
};

struct MotionBufferFullSignal
{
    void hkSignal2_fire(World* world, MotionManager* manager);
};

class World
{
public:
    MotionId hknpWorldEx_allocateMotion();

    MotionManager* GetMotionManager()
    {
        return reinterpret_cast<MotionManager*>(reinterpret_cast<uint8_t*>(this) + 0xd8);
    }
    MotionBufferFullSignal* GetMotionBufferFullSignal()
    {
        return reinterpret_cast<MotionBufferFullSignal*>(reinterpret_cast<uint8_t*>(this) + 0x4f0);
    }
};

// Allocates a motion slot; when none is free, compacts the buffer and, if nothing was reclaimed, fires the
// buffer-full signal so listeners can release motions before compacting again.
MotionId World::hknpWorldEx_allocateMotion()
{
    if (GetMotionManager()->firstFree == 0x7fffffff)
    {
        if (GetMotionManager()->hknpMotionManager_deleteMarkedMotions() == 0)
        {
            GetMotionBufferFullSignal()->hkSignal2_fire(this, GetMotionManager());
            GetMotionManager()->hknpMotionManager_deleteMarkedMotions();
        }
    }
    return GetMotionManager()->hknpMotionManager_allocateMotion();
}
}   // namespace f4m_1414d0120

// @f4 0x1414d06e0
// hknpWorldEx::_detachBodyFromMotion   hknpworld.cpp:343
namespace f4m_1414d06f0 {
struct hknpBodyId
{
    int value() const { return (int)m_serialAndIndex; }
    bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

class hknpBody
{
public:
    uint64_t m_transform0;
    uint64_t m_transform8;
    uint64_t m_transform10;
    uint64_t m_transform18;
    uint64_t m_transform20;
    uint64_t m_transform28;
    uint64_t m_transform30;
    uint64_t m_transform38;
    unsigned int m_flags;                  // 40
    unsigned int m_collisionFilterInfo;    // 44
    const void* m_shape;                   // 48
    uint64_t m_aabb0;                      // 50
    uint64_t m_aabb8;                      // 58
    hknpBodyId m_id;                       // 60
    hknpBodyId m_nextAttachedBodyId;       // 64
    unsigned int m_motionId;               // 68
    unsigned int m_broadPhaseId;           // 6c
    uint64_t unk70;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation;       // 80
    uint64_t m_userData;                   // 88
};

class hknpMotion
{
public:
    float m_centerOfMassAndMassFactor[4];  // 00
    float m_orientation[4];                // 10
    uint64_t m_inverseInertia;             // 20
    hknpBodyId m_firstAttachedBodyId;      // 28
};

class hknpWorldEx
{
public:
    void _detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpBody* m_bodies;   // 20
};

// src: PC_PDB_2019 0x1414d06f0
void hknpWorldEx::_detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion)
{
    hknpBodyId prevId = body->m_nextAttachedBodyId;
    while (m_bodies[prevId.value()].m_nextAttachedBodyId != bodyId)
        prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;
    hknpBody* prev = &m_bodies[prevId.value()];
    if (prev == body)
    {
        motion->m_firstAttachedBodyId.m_serialAndIndex = 0x7fffffff;
    }
    else
    {
        prev->m_nextAttachedBodyId = body->m_nextAttachedBodyId;
        motion->m_firstAttachedBodyId = prevId;
    }
    body->m_nextAttachedBodyId = bodyId;
}
}   // namespace f4m_1414d06f0

// @f4 0x1414d0770
// `anonymous namespace'::_dispatchClosestPointsQuery   hknpcollisionquerydispatcher.inl:107
namespace f4m_1414d0780 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1414d0780
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1414d0780

// @f4 0x1414d0910
// `anonymous namespace'::_dispatchShapeCastQuery   hknpcollisionquerydispatcher.inl:129
namespace f4m_1414d0920 {
void dispatchShapeCastQuery(int64_t a1,int64_t *a2,int64_t *a3,uint64_t *a4, int64_t *a5,uint16_t *a6,uint64_t *a7,uint64_t a8, char a9,uint64_t a10,uint64_t a11)
{
    int v1;
    int64_t *v2;
    char v3;
    int v4;
    uint64_t v5;
    struct { uint16_t f0 [2]; uint32_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t *f7; } m_s98;
    struct { uint16_t f0 [2]; uint32_t f1; int64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t f7; } m_s60;

    v2 = (int64_t *)*a3;
    if (v2 != (int64_t *)0x0) {
        m_s60.f0[0] = (uint16_t)a3[1];
        m_s60.f1 = *(uint32_t *)((int64_t)a3 + 0xc);
        m_s60.f2 = a3[2];
        m_s60.f3 = *a4;
        m_s60.f4 = a4[1];
        m_s60.f5 = a4[2];
        m_s60.f6 = *(uint32_t *)(a4 + 3);
        m_s60.f7 = a3[4];
        m_s98.f0[0] = *a6;
        m_s98.f1 = *(uint32_t *)(a6 + 2);
        m_s98.f2 = *(uint64_t *)(a6 + 4);
        m_s98.f3 = *a7;
        m_s98.f4 = a7[1];
        m_s98.f5 = a7[2];
        m_s98.f6 = *(uint32_t *)(a7 + 3);
        m_s98.f7 = a5;
        v3 = (*(char (**)(int64_t *, uint64_t, bool, uint16_t *, uint16_t *))(*v2 + 0x28))(v2,2,a9 == '\0',m_s60.f0,m_s98.f0);
        if (v3 == '\0') {
            return;
        }
    }
    v5 = (*(uint64_t (**)(int64_t *))(*(int64_t *)a3[4] + 0x20))((int64_t *)a3[4]);
    v1 = *(int *)(*a2 + (int64_t)(int)v5 * 4);
    v4 = (*(int (**)(int64_t *))(*a5 + 0x20))(a5);
    (*(void (**)(int64_t *, int64_t *, uint64_t *, int64_t *, uint16_t *, uint64_t *, uint64_t, char, uint64_t, uint64_t))(a1 + ((int64_t)*(int *)(*a2 + (int64_t)v4 * 4) + (int64_t)v1 * 0xb) * 8))(a2,a3,a4,a5,a6,a7,a8,a9,a10,a11);
    return;
}
}   // namespace f4m_1414d0920

// @f4 0x1414d17c0
// `anonymous namespace'::_initializeGetClosestPoints   hknpcollisionquerydispatcher.inl:1009
namespace f4m_1414d17d0 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_2;
extern char hknpClosestPointFuncs_convexVsCompressedMesh;
extern char hknpClosestPointFuncs_convexVsExternMesh;
extern char hknpClosestPointFuncs_convexVsStaticCompound;
extern char hknpClosestPointFuncs_convexVsDynamicCompound;
extern char hknpClosestPointFuncs_convexVsHeightField;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield;
extern char nopClosestPoints_2;
extern char hknpClosestPointFuncs_convexVsConvex;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_2;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_4;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_6;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_3;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_5;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_8;
extern char hknpClosestPointFuncs_externMeshVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_7;
extern char hknpClosestPointFuncs_compoundVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped;
extern char hknpClosestPointFuncs_compoundVsCompound;
extern char unwrapMaskedShapeClosestPointsFunc_f;
extern char unwrapMaskedShapeClosestPointsFunc_2;
extern char unwrapLodShapeClosestPointsFunc_3;
extern char unwrapLodShapeClosestPointsFunc_f;
extern char unwrapScaledConvexShapeClosestPointsFunc_f;
extern char unwrapScaledConvexShapeClosestPointsFunc_2;
extern char unwrapMaskedShapeClosestPointsFunc_3;
extern char unwrapLodShapeClosestPointsFunc_2;
extern char unwrapScaledConvexShapeClosestPointsFunc_3;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints_2);
        }
        table->entry[row][0] = &nopClosestPoints_2;
        table->entry[0][row] = &nopClosestPoints_2;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_2);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_4);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_6);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_3);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield);
    RegisterEntry(mask, table, 3, 3, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 3, 2, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 3, 6, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 4, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 4, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 5, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 5, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &unwrapMaskedShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, index, 8, &unwrapMaskedShapeClosestPointsFunc_2);
        RegisterEntry(mask, table, 7, index, &unwrapLodShapeClosestPointsFunc_3);
        RegisterEntry(mask, table, index, 7, &unwrapLodShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_2);
    }
    RegisterEntry(mask, table, 8, 8, &unwrapMaskedShapeClosestPointsFunc_3);
    RegisterEntry(mask, table, 7, 7, &unwrapLodShapeClosestPointsFunc_2);
    RegisterEntry(mask, table, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_3);
}
}   // namespace f4m_1414d17d0

// @f4 0x1414d1b90
// `anonymous namespace'::_initializeShapeCast   hknpcollisionquerydispatcher.inl:1090
namespace f4m_1414d1ba0 {
extern "C" {
void notImplementedShapeCast_f();
void nopShapeCast_f();
void hknpCastShapeFuncs_castShapeConvex();
void hknpCastShapeFuncs_shapeCastFlipped();
void hknpCastShapeFuncs_castShapeFunc_4();
void hknpCastShapeFuncs_shapeCastFlipped_2();
void hknpCastShapeFuncs_castShapeFunc();
void hknpCastShapeFuncs_shapeCastFlipped_3();
void hknpCastShapeFuncs_castShapeFunc_3();
void hknpCastShapeFuncs_shapeCastFlipped_4();
void hknpCastShapeFuncs_castShapeFunc_5();
void hknpCastShapeFuncs_shapeCastFlipped_5();
void hknpCastShapeFuncs_castShapeFunc_2();
void unwrapMaskedShapeShapeCastFunc_f();
void unwrapMaskedShapeShapeCastFunc_2();
void unwrapLodShapeShapeCastFunc();
void unwrapLodShapeShapeCastFunc_2();
void unwrapScaledConvexShapeShapeCastFunc_2();
void unwrapScaledConvexShapeShapeCastFunc_f();
void unwrapMaskedShapeShapeCastFunc_3();
void unwrapLodShapeShapeCastFunc_3();
void unwrapScaledConvexShapeShapeCastFunc_3();
}

typedef void (*DispatchFn_1414d1ba0)();

struct DispatchTable_1414d1ba0 {
    DispatchFn_1414d1ba0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_1414d1ba0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_1414d1ba0 fnAB, DispatchFn_1414d1ba0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table, int col, DispatchFn_1414d1ba0 fnPair1, DispatchFn_1414d1ba0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast_f);
        }
        table.set(-1, i, 0, nopShapeCast_f);
        table.set(-1, 0, i, nopShapeCast_f);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex);

    SetCastBlock_1414d1ba0(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped, hknpCastShapeFuncs_castShapeFunc_4);
    SetCastBlock_1414d1ba0(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_2, hknpCastShapeFuncs_castShapeFunc);
    SetCastBlock_1414d1ba0(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_3, hknpCastShapeFuncs_castShapeFunc_3);
    SetCastBlock_1414d1ba0(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_4, hknpCastShapeFuncs_castShapeFunc_5);
    SetCastBlock_1414d1ba0(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_5, hknpCastShapeFuncs_castShapeFunc_2);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f, unwrapMaskedShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc, unwrapLodShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_2, unwrapScaledConvexShapeShapeCastFunc_f);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}   // namespace f4m_1414d1ba0

// @f4 0x1414d1eb0
// `anonymous namespace'::_initializeUnwrapClosestPointsFunctions   hknpcollisionquerydispatcher.inl:955
namespace f4m_1414d1ec0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ec0
void initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_3);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_2);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_3);
}
}
}   // namespace f4m_1414d1ec0

// @f4 0x1414d1fe0
// `anonymous namespace'::_initializeUnwrapShapeCastFunctions   hknpcollisionquerydispatcher.inl:983
namespace f4m_1414d1ff0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ff0
void initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_f);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}
}   // namespace f4m_1414d1ff0

// @f4 0x1414d2fb0
// hknpCollisionDetector::collide   hknpcollisiondetector.h:43
namespace f4m_1414d2fc0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
class hknpShape;
struct hknpCollisionCache;
struct hknpCsContactJacInjector;

// hknpCollisionDetector dispatches collision tests through a virtual entry point.
// src: PC_PDB_2019 0x1414d2fc0
class hknpCollisionDetector
{
public:
	virtual void collide(hknpSimulationThreadContext const& tl, hknpModifierSharedData const& sharedData, hknpCdBody* cdBodyA, hknpShape const* shapeA, hknpCdBody* cdBodyB, hknpShape const* shapeB, hknpCollisionCache* collisionCache, hknpCsContactJacInjector* jacInjector);
};

void hknpCollisionDetector::collide(hknpSimulationThreadContext const& tl, hknpModifierSharedData const& sharedData, hknpCdBody* cdBodyA, hknpShape const* shapeA, hknpCdBody* cdBodyB, hknpShape const* shapeB, hknpCollisionCache* collisionCache, hknpCsContactJacInjector* jacInjector)
{
}
}   // namespace f4m_1414d2fc0

// @f4 0x1414d3230
// hknpConstraintManager::destroyConstraint   hknpconstraintmanager.inl:63
namespace f4m_1414d3240 {
struct ConstraintId_1414d3240
{
    unsigned int m_value;
};

struct Constraint_1414d3240
{
    ConstraintId_1414d3240 id;
    ConstraintId_1414d3240 next;
    char pad08[0x30];
};

void hknpConstraint_scalar_deleting_destructor(Constraint_1414d3240*, unsigned int);

struct ConstraintManager_1414d3240
{
    void* m_world;
    Constraint_1414d3240* m_constraintBuffer;
    unsigned int m_capacity;
    char m_constraintBufferIsUserOwned;
    ConstraintId_1414d3240 m_firstDestroyedConstraintId;
    ConstraintId_1414d3240 m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    ConstraintId_1414d3240 m_peakConstraintId;
};

// src: PC_PDB_2019 0x1414d3240
void hknpConstraintManager_destroyConstraint(ConstraintManager_1414d3240* manager, ConstraintId_1414d3240 id)
{
    Constraint_1414d3240* constraint = &manager->m_constraintBuffer[id.m_value];
    hknpConstraint_scalar_deleting_destructor(constraint, 0);
    constraint->id.m_value = 0x7fffffff;
    constraint->next = manager->m_firstDestroyedConstraintId;
    (&manager->m_firstDestroyedConstraintId)[0] = id;
    ++manager->m_numDestroyedConstraints;
    --manager->m_numAllocatedConstraints;
}
}   // namespace f4m_1414d3240

// @f4 0x1414d3280
// hknpSetShapeKeyACdDetector::destructAndKillJacobian   hknpcollisiondetector.h:141
namespace f4m_1414d3290 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason { enum Enum { eInvalid = -1 }; };

class hknpShapeKeyArrayCacheCdDetector {
public:
    virtual void hknpSetShapeKeyACdDetector_destructAndKillJacobian(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* __restrict cdBodyA,
        hknpCdBodyBase* __restrict cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d3290
void hknpShapeKeyArrayCacheCdDetector::hknpSetShapeKeyACdDetector_destructAndKillJacobian(
    hknpSimulationThreadContext const&,
    hknpModifierSharedData const&,
    hknpCollisionCache*,
    hknpCollisionCacheStream*,
    hknpCollisionCacheStream*,
    hknpCdBodyBase* __restrict,
    hknpCdBodyBase* __restrict,
    hknpCollisionCacheDestructReason::Enum) {}
}   // namespace f4m_1414d3290

// @f4 0x1414d3290
// hknpShapeKeyArrayCacheCdDetector::destructAndKillJacobian   hknpcollisiondetector.h:166
namespace f4m_1414d32a0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason
{
    enum Enum { kUnknown = 0 };
};

class hknpShapeKeyArrayCacheCdDetector
{
public:
    virtual void destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCollisionCache* cacheToDestruct,
                                         hknpCollisionCacheStream* childCdCacheStream,
                                         hknpCollisionCacheStream* childCdCacheStreamPpu,
                                         hknpCdBodyBase* __restrict cdBodyA,
                                         hknpCdBodyBase* __restrict cdBodyB,
                                         hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d32a0
void hknpShapeKeyArrayCacheCdDetector::destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                                               hknpModifierSharedData const& sharedData,
                                                               hknpCollisionCache* cacheToDestruct,
                                                               hknpCollisionCacheStream* childCdCacheStream,
                                                               hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                               hknpCdBodyBase* __restrict cdBodyA,
                                                               hknpCdBodyBase* __restrict cdBodyB,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace f4m_1414d32a0

// @f4 0x1414d32a0
// hknpSimulationThreadContext::endCommands   hknpsimulationthreadcontext.inl:49
namespace f4m_1414d32b0 {
class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint8 m_header[0x20];         // +0x00
        hkUint8 m_data[0xfe0];          // +0x20
    };
    struct Stream
    {
        void* m_allocator;          // +0x00
        int m_numTotalElements;     // +0x08
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:

        __forceinline void* reserve(int numBytes)
        {
            const int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= 0xfe0)
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        Stream* m_blockStream;          // +0x00
        Block* m_currentBlock;          // +0x08
        int m_currentByteLocation;      // +0x10
        int m_currentBlockNumElems;     // +0x14
    };

    struct Range
    {
        void setEndPoint(const Writer* __restrict it);
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict it)
        {
            const hkUint16 byteLocation = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = it->m_currentBlock;
            m_startByteLocation = byteLocation;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // +0x00
        hkUint16 m_startByteLocation;       // +0x08
        hkUint16 m_startBlockNumElements;   // +0x0a
        int m_numElements;                  // +0x0c
    };

    struct __declspec(align(16)) LinkedRange : public Range
    {
        __forceinline void appendPersistentRange(Writer* __restrict writer, const LinkedRange& range)
        {
            LinkedRange* __restrict r = (LinkedRange*)writer->reserve(sizeof(LinkedRange));
            *r = range;
            if (isEmpty()) {
                *this = *r;
            } else {
                r->m_next = m_next;
                m_next = r;
            }
            writer->advance(sizeof(LinkedRange));
        }
        LinkedRange* m_next;                // +0x10
    };
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;     // +0x10
};

class hknpCommandGrid
{
public:
    __forceinline void addRange(hkBlockStreamBase::Writer& writer, int index, const hkBlockStreamBase::LinkedRange& range)
    {
        hkBlockStreamBase::LinkedRange& entry = m_entries[index];
        if (entry.isEmpty())
            entry = range;
        else
            entry.appendPersistentRange(&writer, range);
    }
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext
{
public:
    void endCommands(int gridEntryIndex) const;

    char m_pad[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;                    // +0x3a0
    hknpCommandGrid* m_commandGrid;                                 // +0x3a8
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange; // +0x3b0
};

// src: PC_PDB_2019 0x1414d32b0
void hknpSimulationThreadContext::endCommands(int gridEntryIndex) const
{
    hkBlockStreamBase::LinkedRange* range = &m_currentGridEntryRange;
    range->setEndPoint(&m_commandWriter->m_writer);
    hkBlockStreamBase::Writer* writer = &m_commandWriter->m_writer;
    if (!range->isEmpty())
        m_commandGrid->addRange(*writer, gridEntryIndex, *range);
    range->setStartPoint(&m_commandWriter->m_writer);
}
}   // namespace f4m_1414d32b0

// @f4 0x1414d43c0
// hknpSimulationContext::getThreadContext   hknpsimulationcontext.inl:25
namespace f4m_1414d43d0 {
// src: reasoned; a 0x3e0-byte entry
struct Entry_1414d43d0 {
    char data[0x3e0];
};

// src: reasoned layout: entries start at +0x10
struct Table_1414d43d0 {
    char header[0x10];
    Entry_1414d43d0 entries[1];  // 10
};

// src: reasoned; address of entry i. Name unknown.
Entry_1414d43d0* hknpSimulationContext_getThreadContext(Table_1414d43d0* table, int i)
{
    return &table->entries[i];
}
}   // namespace f4m_1414d43d0

// @f4 0x1414d4410
// hknpShapeManager::isAnyShapeMutated   hknpshapemanager.h:36
namespace f4m_1414d4420 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x20];
	unsigned char u20;
};

struct Arg1
{
	unsigned char u0;
};



Arg1* hknpShapeManager_isAnyShapeMutated(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u20;
	return apArg1;
}
}   // namespace f4m_1414d4420

// @f4 0x1414d4610
// hknpPostCollideTask::process   hknpworld.cpp:171
namespace f4m_1414d4620 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void hknpWorldEx_postCollide(void*, void*);

void hknpPostCollideTask_process(Object* apArg1)
{
    hknpWorldEx_postCollide(apArg1->m10, apArg1->m18);
}
}   // namespace f4m_1414d4620

// @f4 0x1414d4620
// hknpPostSolveTask::process   hknpworld.cpp:194
namespace f4m_1414d4630 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void hknpWorldEx_postSolve(void*, void*);

void hknpPostSolveTask_process(Object* apArg1)
{
    hknpWorldEx_postSolve(apArg1->m10, apArg1->m18);
}
}   // namespace f4m_1414d4630

// @f4 0x1414d4680
// hkArray<hknpBodyId,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1414d4690 {
struct HavokAllocator;

struct BodyId
{
    uint32_t value;
};

struct BodyIdArray
{
    BodyId* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

extern HavokAllocator hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(HavokAllocator* allocator, BodyIdArray* array, uint32_t elementSize);

void hkArray_pushBack_2(BodyIdArray* array, const BodyId& id)
{
    const int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu);
    if (array->size == capacity)
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, sizeof(BodyId));

    BodyId* entry = array->entries + array->size;
    if (entry)
        *entry = id;
    ++array->size;
}
}   // namespace f4m_1414d4690

// @f4 0x1414d48d0
// hknpDeactivationManager::reserveNumMotions   hknpdeactivationmanager.inl:52
namespace f4m_1414d48e0 {
struct ArrayStorage {
    void* data;
    unsigned size;
    unsigned capacity;
};

struct Sized {
    char pad0[8];
    ArrayStorage array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* table, ArrayStorage* array, int newCapacity, int elemSize);

void hknpDeactivationManager_reserveNumMotions(Sized* self, int count) {
    if (count > (int)self->array.size) {
        int capacity = self->array.capacity & 0x3fffffff;
        ArrayStorage* array = &self->array;
        if (capacity < count) {
            int doubled = capacity * 2;
            int newCapacity = count < doubled ? doubled : count;
            int result;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCapacity, 0x10);
        }
        array->size = count;
    }
}
}   // namespace f4m_1414d48e0
