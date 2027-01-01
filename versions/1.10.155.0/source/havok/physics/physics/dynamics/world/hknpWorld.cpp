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

// @f4 0x1414c1ef0
// hknpWorld::checkConsistency   hknpworld.cpp:2708
namespace f4m_1414c1f00 {
// Does nothing (an empty override or callback).
void hknpWorld_checkConsistency()
{
}
}   // namespace f4m_1414c1f00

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

// @f4 0x1414c5950
// hknpGrid<hkBlockStreamBase::LinkedRange>::addRange<hkBlockStream<hkCommand>::Writer,hkBlockStreamBase::LinkedRange>   hknpgrid.inl:85
namespace f4m_1414c5960 {
namespace hkBlockStreamBase
{
    struct Range
    {
        void* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int32_t m_numElements;
    };

    __declspec(align(16)) struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };

    struct Writer
    {
        void* m_blockStream;
        void* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNumElems;
        void* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad21[0x3];
        int32_t m_accessSize;
    };
}

struct Object;
typedef hkBlockStreamBase::Writer Object3;

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

struct Grid
{
    struct Array
    {
        hkBlockStreamBase::LinkedRange* m_data;
        uint8_t pad0[0x8];
        int32_t m_size;
        int32_t m_capacityAndFlags;
    };

    Array m_entries;

    void hknpGrid_addRange(hkBlockStreamBase::Writer& writer, int entryIndex,
        const hkBlockStreamBase::LinkedRange& range) const;
};

void Grid::hknpGrid_addRange(hkBlockStreamBase::Writer& writer, int entryIndex,
    const hkBlockStreamBase::LinkedRange& range) const
{
    if (range.m_numElements != 0)
    {
        hkBlockStreamBase::LinkedRange* entry = m_entries.m_data + entryIndex;
        if (entry->m_numElements == 0)
        {
            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            _mm_store_ps(reinterpret_cast<float*>(entry), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(entry) + 0x10), second);
        }
        else
        {
            int32_t currentByteLocation = writer.m_currentByteLocation;
            hkBlockStreamBase::LinkedRange* newRange;
            if (currentByteLocation + 0x20 <= 0xfe0)
            {
                newRange = reinterpret_cast<hkBlockStreamBase::LinkedRange*>(
                    reinterpret_cast<uint8_t*>(writer.m_currentBlock) + 0x20 + currentByteLocation);
            }
            else
            {
                newRange = static_cast<hkBlockStreamBase::LinkedRange*>(
                    hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer, reinterpret_cast<Object*>(&writer)));
            }

            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            hkBlockStreamBase::LinkedRange* next = entry->m_next;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            writer.m_currentByteLocation += 0x20;
            ++writer.m_currentBlockNumElems;
            entry->m_next = newRange;
            _mm_store_ps(reinterpret_cast<float*>(newRange), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(newRange) + 0x10), second);
            newRange->m_next = next;
        }
    }
}
}   // namespace f4m_1414c5960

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

// @f4 0x1414c5cf0
// hkArrayUtil::destruct<hkTaskGraph::TaskInfo>   hkarrayutil.inl:66
namespace f4m_1414c5d00 {
// hkArrayUtil_destruct: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct<Entry>(Entry* t, int n);
}   // namespace f4m_1414c5d00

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

// @f4 0x1414c6a00
// hkDeallocateChunk<char>   hkmemoryrouter.h:327
namespace f4m_1414c6a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock_1414c6a10 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkDeallocateChunk_f(void* self, uint32_t value)
{
    TlsBlock_1414c6a10* tls = static_cast<TlsBlock_1414c6a10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, self, value);
}
}   // namespace f4m_1414c6a10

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

// @f4 0x1414c7670
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:97
namespace f4m_1414c7680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* DAT_142c86ac8[];
extern const void* DAT_142dbb830[];

struct Allocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    Allocator* allocator;
};

struct hknpEventHandlerInput;
struct hknpEvent;
class hknpWorldEx {};
typedef void (hknpWorldEx::*EventCallback)(const hknpEventHandlerInput&, const hknpEvent&);

struct EventSignal;

struct EventSlotLink
{
    const void* dispatch;
    EventSlotLink* next;

    EventSlotLink(const uintptr_t& head)
        : dispatch(DAT_142c86ac8)
    {
        next = reinterpret_cast<EventSlotLink*>(head & ~uintptr_t(3));
    }
};

struct EventSlot : EventSlotLink
{
    struct Receiver
    {
        hknpWorldEx* target;
        explicit Receiver(hknpWorldEx* target) : target(target) {}
    } receiver;
    EventCallback callback;

    EventSlot(EventSignal& signal, hknpWorldEx* receiver, EventCallback callback);
};

struct EventSignal
{
    uintptr_t taggedHead;

    void Link(EventSlotLink* slot)
    {
        const uint32_t tags = static_cast<uint32_t>(taggedHead) & 3;
        taggedHead = tags | reinterpret_cast<uintptr_t>(slot);
    }

    EventSlot* hkSignal2_subscribe(hknpWorldEx* receiver, EventCallback callback);
};

inline EventSlot::EventSlot(EventSignal& signal, hknpWorldEx* receiver, EventCallback handler)
    : EventSlotLink(signal.taggedHead), receiver(receiver)
{
    signal.Link(this);
    callback = handler;
    dispatch = DAT_142dbb830;
}

EventSlot* EventSignal::hkSignal2_subscribe(hknpWorldEx* receiver, EventCallback callback)
{
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->allocator->Allocate(sizeof(EventSlot));
    return storage ? new (storage) EventSlot(*this, receiver, callback) : 0;
}
}   // namespace f4m_1414c7680

// @f4 0x1414c7700
// hkSignal1<hknpBodyQualityId>::subscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>   hksignalslots.hxx:97
namespace f4m_1414c7710 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dbb870[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dbb870);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_1414c7710

// @f4 0x1414c7790
// hkSignal1<hknpMaterialId>::subscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>   hksignalslots.hxx:97
namespace f4m_1414c77a0 {
// src: PDB 1.10.155 - hkSignal1<hknpMaterialId>::subscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142dbb850[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal1_subscribe_2(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142dbb850;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_1414c77a0

// @f4 0x1414c7820
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::unsubscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:110
namespace f4m_1414c7830 {
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe(void* object, void* result, void* context, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, context, &value, 8);
    return result;
}
}   // namespace f4m_1414c7830

// @f4 0x1414c7850
// hkSignal1<hknpBodyQualityId>::unsubscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>   hksignalslots.hxx:110
namespace f4m_1414c7860 {
// Typed convenience wrapper: forwards an 8-byte value (by address and size) to the generic hkSignal_unsubscribeInternal and returns
// its result.

struct WriteResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct ValueWriter
{
	WriteResult hkSignal_unsubscribeInternal(void* a_key, const void* a_data, uint32_t a_size);
	WriteResult hkSignal1_unsubscribe(void* a_key, uint64_t a_value);
};

WriteResult ValueWriter::hkSignal1_unsubscribe(void* a_key, uint64_t a_value)
{
	return hkSignal_unsubscribeInternal(a_key, &a_value, sizeof(a_value));
}
}   // namespace f4m_1414c7860

// @f4 0x1414c7880
// hkSignal1<hknpMaterialId>::unsubscribe<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>   hksignalslots.hxx:110
namespace f4m_1414c7890 {
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal1_unsubscribe_2(void* object, void* result, void* context, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, context, &value, 8);
    return result;
}
}   // namespace f4m_1414c7890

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

// @f4 0x1414cbbd0
// hknpSimulationContext::hknpSimulationContext
namespace f4m_1414cbbe0 {
// Per-thread simulation state (0x3e0 bytes); constructed out of line.
struct hknpSimulationThreadContext
{
    hknpSimulationThreadContext();
    char m_data[0x3e0];
};

// Havok dynamic array: data, size, capacity with the don't-deallocate flag in the top bit.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

// Array with 32-byte aligned inline storage for N elements.
template <class T, int N>
struct hkInplaceArrayAligned32 : hkArray<T>
{
    __declspec(align(32)) unsigned char m_storage[N * sizeof(T)];

    hkInplaceArrayAligned32()
    {
        this->m_data = reinterpret_cast<T*>(m_storage);
        this->m_size = 0;
        this->m_capacityAndFlags = N | 0x80000000;
    }
};

struct hknpTaskSlot
{
    void* m_task;
};

// src: PC_PDB_2019 0x1414cbbe0
struct hknpSimulationContext
{
    void* m_vtableOrHeader;                                  // +0x00
    void* m_header08;                                        // +0x08
    hknpSimulationThreadContext m_threadContexts[12];        // +0x10
    hkArray<void*> m_pendingCommands;                        // +0x2e90
    char m_gap2ea0[0x20];                                    // +0x2ea0
    hkInplaceArrayAligned32<hknpTaskSlot, 24> m_tasks;                // +0x2ec0

    hknpSimulationContext();
};

hknpSimulationContext::hknpSimulationContext()
{
}
}   // namespace f4m_1414cbbe0

// @f4 0x1414cbdd0
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbde0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor();
};

void BufferStub::hkArray_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cbde0

// @f4 0x1414cbe30
// hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>::~hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbe40 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_2(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414cbe40

// @f4 0x1414cbe90
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::~hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbea0 {
// hkArray_dtor_3: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the container allocator unless the array
// does not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkRefPtr, hkReferencedObject, hkMemoryAllocator),
// whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.
// The container allocator is a placeholder global.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArray_dtor_3();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArray<T>::hkArray_dtor_3()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        ContainerAllocator().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArray<Entry>::hkArray_dtor_3();
}   // namespace f4m_1414cbea0

// @f4 0x1414cbf60
// hkArray<hkMassElement,hkContainerHeapAllocator>::~hkArray<hkMassElement,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cbf70 {
struct _1414cbf70_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1414cbf70_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cbf70_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cbf70_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cbf70

// @f4 0x1414cbfc0
// hkArray<hknpBodyId,hkContainerTempAllocator>::~hkArray<hknpBodyId,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414cbfd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cbfd0

// @f4 0x1414cc020
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::~hkArray<hknpBodyIdPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc030 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_5();
};

void BufferStub::hkArray_dtor_5()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc030

// @f4 0x1414cc080
// hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc090 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_6(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc090

// @f4 0x1414cc0e0
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::~hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc0f0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_7(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc0f0

// @f4 0x1414cc140
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::~hkArray<hknpSolverVelocity,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414cc150 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_8(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc150

// @f4 0x1414cc220
// hkBlockStream<char>::~hkBlockStream<char>   hkblockstream.inl:33
namespace f4m_1414cc230 {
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
void hkBlockStream_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc230

// @f4 0x1414cc290
// hkBlockStream<hknpBodyIdPair>::~hkBlockStream<hknpBodyIdPair>   hkblockstream.inl:33
namespace f4m_1414cc2a0 {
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
void hkBlockStream_dtor_2(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc2a0

// @f4 0x1414cc300
// hkBlockStream<hknpCollisionCache>::~hkBlockStream<hknpCollisionCache>   hkblockstream.inl:33
namespace f4m_1414cc310 {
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
void hkBlockStream_dtor_3(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc310

// @f4 0x1414cc370
// hkBlockStream<hkCommand>::~hkBlockStream<hkCommand>   hkblockstream.inl:33
namespace f4m_1414cc380 {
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
void hkBlockStream_dtor_4(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414cc380

// @f4 0x1414cc3e0
// hkInplaceArray<hkMassElement,2,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,2,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc3f0 {
struct _1414cc3f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1414cc3f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cc3f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cc3f0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cc3f0

// @f4 0x1414cc440
// hkInplaceArray<hknpBodyId,512,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,512,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc450

// @f4 0x1414cc4a0
// hkInplaceArray<hknpBodyId,128,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc4b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cc4b0

// @f4 0x1414cc500
// hkInplaceArray<hknpBodyIdPair,128,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyIdPair,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414cc510 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArray_dtor_3();
};

void BufferStub::hkInplaceArray_dtor_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc510

// @f4 0x1414cc560
// hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator>::~hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator>   hkarray.h:433
namespace f4m_1414cc570 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArrayAligned16_dtor();
};

void BufferStub::hkInplaceArrayAligned16_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cc570

// @f4 0x1414cc5c0
// hkRefPtr<hkBlockStreamAllocator>::~hkRefPtr<hkBlockStreamAllocator>   hkrefptr.inl:61
namespace f4m_1414cc5d0 {
class hkClass;

class hkReferencedObject1414cc5d0 {
public:
    virtual ~hkReferencedObject1414cc5d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc5d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc5d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc5d0(hkReferencedObject1414cc5d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc5d0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc5d0

// @f4 0x1414cc620
// hkRefPtr<hkReferencedObject>::~hkRefPtr<hkReferencedObject>   hkrefptr.inl:61
namespace f4m_1414cc630 {
class hkClass;

class hkReferencedObject1414cc630 {
public:
    virtual ~hkReferencedObject1414cc630();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc630 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc630 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc630(hkReferencedObject1414cc630*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc630* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc630

// @f4 0x1414cc680
// hkRefPtr<hkSecondaryCommandDispatcher>::~hkRefPtr<hkSecondaryCommandDispatcher>   hkrefptr.inl:61
namespace f4m_1414cc690 {
class hkClass;

class hkReferencedObject1414cc690 {
public:
    virtual ~hkReferencedObject1414cc690();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc690 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc690 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc690(hkReferencedObject1414cc690*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc690* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc690

// @f4 0x1414cc6e0
// hkRefPtr<hkTask>::~hkRefPtr<hkTask>   hkrefptr.inl:61
namespace f4m_1414cc6f0 {
class hkClass;

class hkReferencedObject1414cc6f0 {
public:
    virtual ~hkReferencedObject1414cc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc6f0(hkReferencedObject1414cc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc6f0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc6f0

// @f4 0x1414cc740
// hkRefPtr<hknpBodyQualityLibrary>::~hkRefPtr<hknpBodyQualityLibrary>   hkrefptr.inl:61
namespace f4m_1414cc750 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct HavokObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void RemoveReference()
    {
        long previous;
        uint32_t next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    HavokObject* object;

    void hkRefPtr_dtor();
};

void Reference::hkRefPtr_dtor()
{
    HavokObject* current = object;
    if (current && current->state.parts.allocationSize)
        current->RemoveReference();
    object = 0;
}
}   // namespace f4m_1414cc750

// @f4 0x1414cc7a0
// hkRefPtr<hknpEventDispatcher>::~hkRefPtr<hknpEventDispatcher>   hkrefptr.inl:61
namespace f4m_1414cc7b0 {
class hkClass;

class hkReferencedObject1414cc7b0 {
public:
    virtual ~hkReferencedObject1414cc7b0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc7b0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc7b0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc7b0(hkReferencedObject1414cc7b0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc7b0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc7b0

// @f4 0x1414cc800
// hkRefPtr<hknpInternalCommandProcessor>::~hkRefPtr<hknpInternalCommandProcessor>   hkrefptr.inl:61
namespace f4m_1414cc810 {
class hkClass;

class hkReferencedObject1414cc810 {
public:
    virtual ~hkReferencedObject1414cc810();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc810 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc810 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc810(hkReferencedObject1414cc810*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc810* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc810

// @f4 0x1414cc860
// hkRefPtr<hknpMaterialLibrary>::~hkRefPtr<hknpMaterialLibrary>   hkrefptr.inl:61
namespace f4m_1414cc870 {
struct RefObject {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void release() {}
    union {
        volatile long refCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct PointerHolder {
    RefObject* object;
};

void hkRefPtr_dtor_2(PointerHolder* holder)
{
    RefObject* object;
    memcpy(&object, holder, sizeof(object));
    if (object == nullptr || object->flags == 0) {
        holder->object = nullptr;
        return;
    }

    long oldCount;
    long newCount;
    do {
        oldCount = object->refCount;
        newCount = (oldCount & 0xFFFF0000L) | ((oldCount - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(&object->refCount, newCount, oldCount) != oldCount);

    if ((newCount & 0xFFFFL) == 0)
        object->release();
    holder->object = nullptr;
}
}   // namespace f4m_1414cc870

// @f4 0x1414cc8c0
// hkRefPtr<hknpMotionPropertiesLibrary>::~hkRefPtr<hknpMotionPropertiesLibrary>   hkrefptr.inl:61
namespace f4m_1414cc8d0 {
class hkClass;

class hkReferencedObject1414cc8d0 {
public:
    virtual ~hkReferencedObject1414cc8d0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc8d0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc8d0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc8d0(hkReferencedObject1414cc8d0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc8d0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc8d0

// @f4 0x1414cc920
// hkRefPtr<hknpShapeTagCodec>::~hkRefPtr<hknpShapeTagCodec>   hkrefptr.inl:61
namespace f4m_1414cc930 {
class hkClass;

class hkReferencedObject1414cc930 {
public:
    virtual ~hkReferencedObject1414cc930();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414cc930 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414cc930 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414cc930(hkReferencedObject1414cc930*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414cc930* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414cc930

// @f4 0x1414ccaa0
// hknpGrid<hkBlockStreamBase::LinkedRange>::~hknpGrid<hkBlockStreamBase::LinkedRange>
namespace f4m_1414ccab0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hknpGrid_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414ccab0

// @f4 0x1414cccd0
// hkBlockStreamBase::Stream::~Stream   hkblockstreambasestream.inl:17
namespace f4m_1414ccce0 {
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
void hkBlockStreamBase_Stream_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414ccce0

// @f4 0x1414ccd40
// hkTaskGraph::TaskInfo::~TaskInfo
namespace f4m_1414ccd50 {
class hkClass;

class hkReferencedObject1414ccd50 {
public:
    virtual ~hkReferencedObject1414ccd50();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414ccd50 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414ccd50 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414ccd50(hkReferencedObject1414ccd50*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414ccd50* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414ccd50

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

// @f4 0x1414ccf90
// hknpCommandGrid::~hknpCommandGrid
namespace f4m_1414ccfa0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hknpCommandGrid_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414ccfa0

// @f4 0x1414cd010
// hknpConstraint::~hknpConstraint   hknpconstraint.inl:21
namespace f4m_1414cd020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void deallocateChunk(void* p, int numBytes)
    {
        getInstance().heap().blockFree(p, numBytes);
    }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkpConstraintData : public hkReferencedObject {};

class hknpConstraint
{
public:
    ~hknpConstraint() throw();

    uint32_t m_bodyIdA;                 // 0x00
    uint32_t m_bodyIdB;                 // 0x04
    hkpConstraintData* m_data;          // 0x08
    char pad10[0x16];
    unsigned short m_runtimeSize;       // 0x26
    void* m_runtime;                    // 0x28
    uint64_t m_userData;                // 0x30
};

// src: PC_PDB_2019 0x1414cd020
hknpConstraint::~hknpConstraint() throw()
{
    if ((uintptr_t)m_runtime > 1)
        hkMemoryRouter::deallocateChunk(m_runtime, m_runtimeSize);
    if (m_data)
        m_data->removeReference();
    m_data = 0;
}
}   // namespace f4m_1414cd020

// @f4 0x1414cd2a0
// hknpSimulationContext::~hknpSimulationContext
namespace f4m_1414cd2b0 {
struct MemoryPool1414cd2b0;

// Virtual table of the allocator the arrays below return their blocks to; slot 4 frees a block of the given size.
struct MemoryPoolVtbl1414cd2b0 {
    void* slots0[4];
    void (*Free)(MemoryPool1414cd2b0* self, void* block, uint32_t bytes);   // 20
};

struct MemoryPool1414cd2b0 {
    MemoryPoolVtbl1414cd2b0* vtbl;
};

extern MemoryPool1414cd2b0 hkContainerHeapAllocator_s_alloc;

// Array whose block comes from the pool; a negative capacity marks a block it does not own,
// and the top two bits of the capacity are flags.
template <class T>
struct PoolArray1414cd2b0 {
    T* data;
    uint32_t size;
    int32_t capacity;

    void Release()
    {
        int32_t held = capacity;
        size = 0;
        if (held >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->Free(&hkContainerHeapAllocator_s_alloc, data, (held & 0x3fffffff) * sizeof(T));
        data = 0;
        capacity = 0x80000000;
    }
};

struct Record1414cd2b0 {
    uint64_t parts[4];
};

// One of the twelve 0x3e0-byte slots; only its trailing list owns memory.
struct Slot1414cd2b0 {
    char pad000[0x2c0];
    PoolArray1414cd2b0<void*> items;
    char pad2d0[0x110];
};

struct Owner1414cd2b0 {
    char pad00[0x10];
    Slot1414cd2b0 slots[12];
    PoolArray1414cd2b0<Record1414cd2b0> records;
    char pad2ea0[0x20];
    PoolArray1414cd2b0<void*> pointers;

    void hknpSimulationContext_dtor();
};

// Frees every pool array the object owns, in reverse member order.
// src: reasoned name (FUN_ placeholder until the owning class is known)
void Owner1414cd2b0::hknpSimulationContext_dtor()
{
    pointers.Release();
    records.Release();
    Slot1414cd2b0* slot = &slots[12];
    for (int i = 11; i >= 0; --i) {
        --slot;
        slot->items.Release();
    }
}
}   // namespace f4m_1414cd2b0

// @f4 0x1414cd3a0
// hknpSimulationThreadContext::~hknpSimulationThreadContext
namespace f4m_1414cd3b0 {
// src: PC_PDB_2019 0x1414cd3b0

class hkMemoryAllocator {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    // The heap allocator behind Havok containers.  src: RTTI (struct key)
    struct Allocator : public hkMemoryAllocator {
        static hkMemoryAllocator& get();
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::Allocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}


// A Havok array: frees its buffer unless it does not own it.
template <class T>
class hkArray1414cd3b0 {
public:
    ~hkArray1414cd3b0() { clearAndDeallocate(); }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            hkContainerHeapAllocator::Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpSimulationThreadContext {
public:
    ~hknpSimulationThreadContext();

    uint8_t unk000[0x2c0];
    hkArray1414cd3b0<void*> m_array;
};

// Releases the context's array.
hknpSimulationThreadContext::~hknpSimulationThreadContext()
{
}
}   // namespace f4m_1414cd3b0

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

// @f4 0x1414cd600
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator new   hksignalslots.hxx:51
namespace f4m_1414cd610 {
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
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414cd610

// @f4 0x1414cd630
// hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>::operator new   hksignalslots.hxx:51
namespace f4m_1414cd640 {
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
void* hkSignal1_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414cd640

// @f4 0x1414cd660
// hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>::operator new   hksignalslots.hxx:51
namespace f4m_1414cd670 {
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
void* hkSignal1_MemberSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_1414cd670

// @f4 0x1414cd690
// hkDebugCommandProcessor::operator new   hkdebugcommands.h:70
namespace f4m_1414cd6a0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDebugCommandProcessor_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd6a0

// @f4 0x1414cd6c0
// hkPrimaryCommandDispatcher::operator new   hkcommandstream.h:110
namespace f4m_1414cd6d0 {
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
void* hkPrimaryCommandDispatcher_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x38);
}
}   // namespace f4m_1414cd6d0

// @f4 0x1414cd6f0
// hkTask::operator new   hktask.h:29
namespace f4m_1414cd700 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkTask_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd700

// @f4 0x1414cd720
// hknpActionManager::operator new   hknpactionmanager.h:33
namespace f4m_1414cd730 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpActionManager_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd730

// @f4 0x1414cd750
// hknpApiCommandProcessor::operator new   hknpcommands.h:114
namespace f4m_1414cd760 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpApiCommandProcessor_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd760

// @f4 0x1414cd780
// hknpBodyQualityLibrary::operator new   hknpbodyqualitylibrary.h:36
namespace f4m_1414cd790 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBodyQualityLibrary_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd790

// @f4 0x1414cd7b0
// hknpCollisionCacheManager::operator new   hknpcollisioncachemanager.h:31
namespace f4m_1414cd7c0 {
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
void* hknpCollisionCacheManager_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xc40);
}
}   // namespace f4m_1414cd7c0

// @f4 0x1414cd7e0
// hknpCollisionDispatcher::operator new   hknpcollisiondispatcher.h:31
namespace f4m_1414cd7f0 {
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
void* hknpCollisionDispatcher_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xd0);
}
}   // namespace f4m_1414cd7f0

// @f4 0x1414cd810
// hknpCollisionQueryDispatcher::operator new   hknpcollisionquerydispatcher.h:154
namespace f4m_1414cd820 {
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
void* hknpCollisionQueryDispatcher_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x7e0);
}
}   // namespace f4m_1414cd820

// @f4 0x1414cd840
// hknpConstraintSolver::operator new   hknpconstraintsolver.h:210
namespace f4m_1414cd850 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpConstraintSolver_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd850

// @f4 0x1414cd870
// hknpDeactivationManager::operator new   hknpdeactivationmanager.h:95
namespace f4m_1414cd880 {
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
void* hknpDeactivationManager_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xc8);
}
}   // namespace f4m_1414cd880

// @f4 0x1414cd8a0
// hknpDefaultBroadPhaseConfig::operator new   hknpbroadphaseconfig.h:95
namespace f4m_1414cd8b0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDefaultBroadPhaseConfig_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd8b0

// @f4 0x1414cd8d0
// hknpDefaultModifierSet::operator new   hknpdefaultmodifierset.h:35
namespace f4m_1414cd8e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct FUN_1414cd8e0_Handler {
    virtual void Unknown00();
    virtual void Handle(uint32_t value);
};

struct FUN_1414cd8e0_ThreadData {
    uint8_t base[0x58];
    FUN_1414cd8e0_Handler* handler;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Forwards the value to the current thread's handler.
void hknpDefaultModifierSet_op_new(uint64_t value)
{
    FUN_1414cd8e0_ThreadData* data = (FUN_1414cd8e0_ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->handler->Handle((uint32_t)value);
}
}   // namespace f4m_1414cd8e0

// @f4 0x1414cd900
// hknpDynamicSpaceSplitter::operator new   hknpspacesplitter.h:225
namespace f4m_1414cd910 {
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
void* hknpDynamicSpaceSplitter_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x170);
}
}   // namespace f4m_1414cd910

// @f4 0x1414cd930
// hknpEventDispatcher::operator new   hknpeventdispatcher.h:82
namespace f4m_1414cd940 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpEventDispatcher_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd940

// @f4 0x1414cd960
// hknpEventMergeAndDispatcher::operator new   hknpeventmergeanddispatcher.h:23
namespace f4m_1414cd970 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpEventMergeAndDispatcher_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd970

// @f4 0x1414cd990
// hknpHybridBroadPhase::operator new   hknphybridbroadphase.h:34
namespace f4m_1414cd9a0 {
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
void* hknpHybridBroadPhase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa0);
}
}   // namespace f4m_1414cd9a0

// @f4 0x1414cd9c0
// hknpInternalCommandProcessor::operator new   hknpinternalcommands.h:154
namespace f4m_1414cd9d0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpInternalCommandProcessor_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cd9d0

// @f4 0x1414cd9f0
// hknpMaterialLibrary::operator new   hknpmateriallibrary.h:35
namespace f4m_1414cda00 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMaterialLibrary_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cda00

// @f4 0x1414cda20
// hknpModifierManager::operator new   hknpmodifiermanager.h:33
namespace f4m_1414cda30 {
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
void* hknpModifierManager_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x618);
}
}   // namespace f4m_1414cda30

// @f4 0x1414cda50
// hknpMotionPropertiesLibrary::operator new   hknpmotionpropertieslibrary.h:34
namespace f4m_1414cda60 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMotionPropertiesLibrary_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cda60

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

// @f4 0x1414cdab0
// hknpNullShapeTagCodec::operator new   hknpnullshapetagcodec.h:22
namespace f4m_1414cdac0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpNullShapeTagCodec_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1414cdac0

// @f4 0x1414cdae0
// hknpSimulationContext::operator new   hknpsimulationcontext.h:41
namespace f4m_1414cdaf0 {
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
void* hknpSimulationContext_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x2fb0);
}
}   // namespace f4m_1414cdaf0

// @f4 0x1414cdb10
// hknpSingleCellSpaceSplitter::operator new   hknpspacesplitter.h:171
namespace f4m_1414cdb20 {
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
void* hknpSingleCellSpaceSplitter_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1414cdb20

// @f4 0x1414cdb40
// hknpSingleThreadedSimulation::operator new   hknpsinglethreadedsimulation.h:20
namespace f4m_1414cdb50 {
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
void* hknpSingleThreadedSimulation_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(8);
}
}   // namespace f4m_1414cdb50

// @f4 0x1414cdb70
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414cdb80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414cdb80

// @f4 0x1414cdbb0
// hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414cdbc0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1414cdbc0

// @f4 0x1414cdbf0
// hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>::operator delete   hksignalslots.hxx:51
namespace f4m_1414cdc00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Free(void* memory, size_t size);
};

struct ThreadData
{
    uint8_t unk00[0x58];
    Allocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter; // thread-local storage slot of the thread data

// Returns a 0x20-byte block to the current thread's allocator.
void hkSignal1_MemberSlot_op_delete_2(void* block)
{
    if (block)
    {
        ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        thread->allocator->Free(block, 0x20);
    }
}
}   // namespace f4m_1414cdc00

// @f4 0x1414cdc30
// hkSignal1<hknpBodyQualityId>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1414cdc40 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1414cdc40

// @f4 0x1414cdc70
// hkSignal1<hknpMaterialId>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1414cdc80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1414cdc80

// @f4 0x1414cdcb0
// hkTaskGraph::TaskInfo::operator delete   hktaskgraph.h:29
namespace f4m_1414cdcc0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkTaskGraph_TaskInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414cdcc0

// @f4 0x1414cdcf0
// hkDebugCommandProcessor::operator delete   hkdebugcommands.h:70
namespace f4m_1414cdd00 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDebugCommandProcessor_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414cdd00

// @f4 0x1414cdd40
// hkPrimaryCommandDispatcher::operator delete   hkcommandstream.h:110
namespace f4m_1414cdd50 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPrimaryCommandDispatcher_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace f4m_1414cdd50

// @f4 0x1414cdd80
// hkSecondaryCommandDispatcher::operator delete   hkcommandstream.h:70
namespace f4m_1414cdd90 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkSecondaryCommandDispatcher_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414cdd90

// @f4 0x1414cddd0
// hkTask::operator delete   hktask.h:29
namespace f4m_1414cdde0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTask_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414cdde0

// @f4 0x1414cde20
// hknpApiCommandProcessor::operator delete   hknpcommands.h:114
namespace f4m_1414cde30 {
// hknpApiCommandProcessor_op_delete: frees a Havok referenced object to the thread's Havok heap, using its stored
// allocation size unless that is the 0xffff marker (then a_size).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class HavokHeap
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BlockFree(void* a_block, int a_bytes);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    HavokHeap* heap;
};

struct hkReferencedObject
{
    void* vtable;
    uint16_t pad08;
    uint16_t memSizeAndFlags;
};

void hknpApiCommandProcessor_op_delete(hkReferencedObject* a_object, uint64_t a_size)
{
    int size = static_cast<int>(a_size);
    if (a_object->memSizeAndFlags != 0xffff) {
        size = a_object->memSizeAndFlags;
    }
    static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(a_object, size);
}
}   // namespace f4m_1414cde30

// @f4 0x1414cde70
// hknpCollisionCacheManager::operator delete   hknpcollisioncachemanager.h:31
namespace f4m_1414cde80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionCacheManager_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xc40);
    }
}
}   // namespace f4m_1414cde80

// @f4 0x1414cdeb0
// hknpCollisionDispatcher::operator delete   hknpcollisiondispatcher.h:31
namespace f4m_1414cdec0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionDispatcher_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xd0);
    }
}
}   // namespace f4m_1414cdec0

// @f4 0x1414cdef0
// hknpCollisionQueryDispatcherBase::operator delete   hknpcollisionquerydispatcher.h:102
namespace f4m_1414cdf00 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionQueryDispatcherBase_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x7e0);
    }
}
}   // namespace f4m_1414cdf00

// @f4 0x1414cdf30
// hknpCompositeCompositeCollisionDetector::operator delete   hknpcompositecompositecollisiondetector.h:21
namespace f4m_1414cdf40 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompositeCompositeCollisionDetector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414cdf40

// @f4 0x1414cdf70
// hknpConstraint::operator delete   hknpconstraint.h:58
namespace f4m_1414cdf80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraint_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace f4m_1414cdf80

// @f4 0x1414cdfb0
// hknpConstraintForceEventCreator::operator delete   hknpconstraintforceeventcreator.h:21
namespace f4m_1414cdfc0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraintForceEventCreator_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414cdfc0

// @f4 0x1414cdff0
// hknpConstraintForceExceededEventCreator::operator delete   hknpconstraintforceexceededeventcreator.h:22
namespace f4m_1414ce000 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraintForceExceededEventCreator_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce000

// @f4 0x1414ce030
// hknpConstraintSolver::operator delete   hknpconstraintsolver.h:210
namespace f4m_1414ce040 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpConstraintSolver_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414ce040

// @f4 0x1414ce080
// hknpContactImpulseClippedEventCreator::operator delete   hknpcontactimpulseclippedeventcreator.h:21
namespace f4m_1414ce090 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpContactImpulseClippedEventCreator_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce090

// @f4 0x1414ce0c0
// hknpContactImpulseEventCreator::operator delete   hknpcontactimpulseeventcreator.h:20
namespace f4m_1414ce0d0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpContactImpulseEventCreator_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce0d0

// @f4 0x1414ce100
// hknpConvexCompositeCollisionDetector::operator delete   hknpconvexcompositecollisiondetector.h:69
namespace f4m_1414ce110 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConvexCompositeCollisionDetector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414ce110

// @f4 0x1414ce140
// hknpConvexConvexCollisionDetector::operator delete   hknpconvexconvexcollisiondetector.h:35
namespace f4m_1414ce150 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConvexConvexCollisionDetector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414ce150

// @f4 0x1414ce180
// hknpDeactivationManager::operator delete   hknpdeactivationmanager.h:95
namespace f4m_1414ce190 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDeactivationManager_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xc8);
    }
}
}   // namespace f4m_1414ce190

// @f4 0x1414ce1c0
// hknpDefaultModifierSet::operator delete   hknpdefaultmodifierset.h:35
namespace f4m_1414ce1d0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpDefaultModifierSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414ce1d0

// @f4 0x1414ce210
// hknpInternalCommandProcessor::operator delete   hknpinternalcommands.h:154
namespace f4m_1414ce220 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpInternalCommandProcessor_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414ce220

// @f4 0x1414ce260
// hknpManifoldEventCreator::operator delete   hknpmanifoldeventcreator.h:21
namespace f4m_1414ce270 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpManifoldEventCreator_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce270

// @f4 0x1414ce2a0
// hknpMassChangerModifier::operator delete   hknpmasschangermodifier.h:22
namespace f4m_1414ce2b0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpMassChangerModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce2b0

// @f4 0x1414ce2e0
// hknpModifierManager::operator delete   hknpmodifiermanager.h:33
namespace f4m_1414ce2f0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpModifierManager_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x618);
    }
}
}   // namespace f4m_1414ce2f0

// @f4 0x1414ce320
// hknpMotionWeldingModifier::operator delete   hknpweldingmodifier.h:56
namespace f4m_1414ce330 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpMotionWeldingModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce330

// @f4 0x1414ce360
// hknpNeighborWeldingModifier::operator delete   hknpweldingmodifier.h:38
namespace f4m_1414ce370 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpNeighborWeldingModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce370

// @f4 0x1414ce3a0
// hknpRestitutionModifier::operator delete   hknprestitutionmodifier.h:20
namespace f4m_1414ce3b0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpRestitutionModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce3b0

// @f4 0x1414ce3e0
// hknpSignedDistanceFieldCollisionDetector::operator delete   hknpsigneddistancefieldcollisiondetector.h:22
namespace f4m_1414ce3f0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSignedDistanceFieldCollisionDetector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414ce3f0

// @f4 0x1414ce420
// hknpSimulation::operator delete   hknpsimulation.h:35
namespace f4m_1414ce430 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSimulation_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce430

// @f4 0x1414ce460
// hknpSimulationContext::operator delete   hknpsimulationcontext.h:41
namespace f4m_1414ce470 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSimulationContext_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x2fb0);
    }
}
}   // namespace f4m_1414ce470

// @f4 0x1414ce4a0
// hknpSingleThreadedSimulation::operator delete   hknpsinglethreadedsimulation.h:20
namespace f4m_1414ce4b0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSingleThreadedSimulation_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce4b0

// @f4 0x1414ce4e0
// hknpSoftContactModifier::operator delete   hknpsoftcontactmodifier.h:22
namespace f4m_1414ce4f0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSoftContactModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce4f0

// @f4 0x1414ce520
// hknpTriangleWeldingModifier::operator delete   hknpweldingmodifier.h:21
namespace f4m_1414ce530 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpTriangleWeldingModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce530

// @f4 0x1414ce560
// hknpTriggerCollisionDetector::operator delete   hknptriggercollisiondetector.h:22
namespace f4m_1414ce570 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpTriggerCollisionDetector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414ce570

// @f4 0x1414ce5a0
// hknpTriggerModifier::operator delete   hknptriggermodifier.h:20
namespace f4m_1414ce5b0 {
// Releases an eight-byte block through the calling thread's small-block heap.
// src: reasoned name (thread-local heap read from the thread data, virtual free with the
// block size as its only extra argument).

class HeapVtbl
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Free(void* block, uint32_t size);
};

struct ThreadData
{
    int unk00[0x58 / 4];
    HeapVtbl* heap;
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpTriggerModifier_op_delete(void* block)
{
    if (!block)
    {
        return;
    }

    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->heap->Free(block, 8);
}
}   // namespace f4m_1414ce5b0

// @f4 0x1414ce5e0
// hknpWeldingModifier::operator delete   hknpmodifier.h:265
namespace f4m_1414ce5f0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpWeldingModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1414ce5f0

// @f4 0x1414ce620
// hknpWorld::operator delete   hknpworld.h:137
namespace f4m_1414ce630 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpWorld_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414ce630

// @f4 0x1414ce690
// hkRefPtr<hkBlockStreamAllocator>::operator=   hkrefptr.inl:109
namespace f4m_1414ce6a0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ce6a0

// @f4 0x1414ce720
// hkRefPtr<hkReferencedObject>::operator=   hkrefptr.inl:109
namespace f4m_1414ce730 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ce730

// @f4 0x1414ce7b0
// hkRefPtr<hkSecondaryCommandDispatcher>::operator=   hkrefptr.inl:109
namespace f4m_1414ce7c0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ce7c0

// @f4 0x1414ce840
// hkRefPtr<hkTask>::operator=   hkrefptr.inl:109
namespace f4m_1414ce850 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_4(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ce850

// @f4 0x1414ce8d0
// hkRefPtr<hknpBodyQualityLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414ce8e0 {
// hkRefPtr_op_assign_5: assigns one reference-counted object pointer to another: the new object gains a reference before
// the old one loses its own, so that assigning an object to itself is safe.
// Written after the Havok 2014.1.0 SDK headers (hkRefPtr, hkReferencedObject, hkBaseObject); private stand-ins until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) + 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);
        }
    }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    void hkRefPtr_op_assign_5(const hkRefPtr& rp);

    TYPE* m_pntr;
};

template <class TYPE>
void hkRefPtr<TYPE>::hkRefPtr_op_assign_5(const hkRefPtr& rp)
{
    if (rp.m_pntr)
        rp.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = rp.m_pntr;
}

template void hkRefPtr<hkReferencedObject>::hkRefPtr_op_assign_5(const hkRefPtr& rp);
}   // namespace f4m_1414ce8e0

// @f4 0x1414ce970
// hkRefPtr<hknpCollisionFilter>::operator=   hkrefptr.inl:109
namespace f4m_1414ce980 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_6(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ce980

// @f4 0x1414cea00
// hkRefPtr<hknpEventDispatcher>::operator=   hkrefptr.inl:109
namespace f4m_1414cea10 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_7(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414cea10

// @f4 0x1414cea90
// hkRefPtr<hknpInternalCommandProcessor>::operator=   hkrefptr.inl:109
namespace f4m_1414ceaa0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_8(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1414ceaa0

// @f4 0x1414ceb20
// hkRefPtr<hknpMaterialLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414ceb30 {
struct SharedObject;
struct SharedObjectDispatch
{
    void (*destroy)(SharedObject*);
    void (*dispose)(SharedObject*);
    void (*retire)(SharedObject*);
    void (*releaseLastReference)(SharedObject*);
};

union ReferenceState
{
    long combined;
    struct
    {
        uint16_t strongCount;
        uint16_t lifetimeTag;
    } counts;
};

struct SharedObject
{
    const SharedObjectDispatch* dispatch;
    ReferenceState references;

    void Retain()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long incremented = static_cast<unsigned long>(previous) + 1;
            desired = (previous & ~0xffff) | (incremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
    }

    bool DropReference()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long decremented = static_cast<unsigned long>(previous) - 1;
            desired = (previous & ~0xffff) | (decremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
        return !static_cast<uint16_t>(desired);
    }
};

struct SharedReference
{
    SharedObject* object;
};

void hkRefPtr_op_assign_9(SharedReference* destination, const SharedReference& source)
{
    SharedObject* replacement = source.object;
    if (replacement && replacement->references.counts.lifetimeTag)
    {
        replacement->Retain();
    }
    SharedObject* previous = destination->object;
    if (previous && previous->references.counts.lifetimeTag && previous->DropReference())
    {
        previous->dispatch->releaseLastReference(previous);
    }
    destination->object = source.object;
}
}   // namespace f4m_1414ceb30

// @f4 0x1414cebc0
// hkRefPtr<hknpMotionPropertiesLibrary>::operator=   hkrefptr.inl:73
namespace f4m_1414cebd0 {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1414cebd0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1414cebd0
{
    void hkRefPtr_op_assign_10(const hkRefPtr_1414cebd0& other);

    hkReferencedObject_1414cebd0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1414cebd0::hkRefPtr_op_assign_10(const hkRefPtr_1414cebd0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace f4m_1414cebd0

// @f4 0x1414cec60
// hkRefPtr<hknpShapeTagCodec>::operator=   hkrefptr.inl:73
namespace f4m_1414cec70 {
class Shared_1414cec70
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct SmartPtr_1414cec70
{
    Shared_1414cec70* ptr;
};

void hkRefPtr_op_assign_11(SmartPtr_1414cec70* self, SmartPtr_1414cec70* other)
{
    Shared_1414cec70* incoming = other->ptr;
    if (incoming)
        incoming->AddRef();
    Shared_1414cec70* old = self->ptr;
    if (old)
        old->Release();
    self->ptr = other->ptr;
}
}   // namespace f4m_1414cec70

// @f4 0x1414ced00
// hkRefPtr<hknpShapeTagCodec>::operator=   hkrefptr.inl:109
namespace f4m_1414ced10 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct HavokObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void AddReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            ++updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);
    }

    void RemoveReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    HavokObject* object;
    void hkRefPtr_op_assign_12(HavokObject* replacement);
};

void Reference::hkRefPtr_op_assign_12(HavokObject* replacement)
{
    if (replacement && replacement->state.parts.allocationSize)
        replacement->AddReference();

    HavokObject* previous = object;
    if (previous && previous->state.parts.allocationSize)
        previous->RemoveReference();

    object = replacement;
}
}   // namespace f4m_1414ced10

// @f4 0x1414cefc0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>::`scalar deleting destructor'
namespace f4m_1414cefd0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpWorldEx; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpWorldEx(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414cefd0

// @f4 0x1414cf000
// hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>::`scalar deleting destructor'
namespace f4m_1414cf010 {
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

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414cf010

// @f4 0x1414cf040
// hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>::`scalar deleting destructor'
namespace f4m_1414cf050 {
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

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_destructor_2(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1414cf050

// @f4 0x1414cf080
// hkSignal1<hknpBodyQualityId>::Slot::`scalar deleting destructor'
namespace f4m_1414cf090 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1HknpBodyQualityIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1HknpBodyQualityIdSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414cf090

// @f4 0x1414cf0c0
// hkSignal1<hknpMaterialId>::Slot::`scalar deleting destructor'
namespace f4m_1414cf0d0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1HknpMaterialIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1HknpMaterialIdSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1414cf0d0

// @f4 0x1414cf100
// hkTaskGraph::TaskInfo::`scalar deleting destructor'
namespace f4m_1414cf110 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Shared_1414cf110
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef_1414cf110
{
    ~SharedRef_1414cf110() throw()
    {
        Shared_1414cf110* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    Shared_1414cf110* shared;
};

// src: Havok SDK-style holder with a class allocator (frees through the thread's Havok heap).
class Holder_1414cf110
{
public:
    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hkTaskGraph_TaskInfo_scalar_deleting_destructor(uint32_t flags);

    SharedRef_1414cf110 shared;         // 0x00
    char pad08[8];
};

void* Holder_1414cf110::hkTaskGraph_TaskInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_1414cf110::~Holder_1414cf110();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1414cf110

// @f4 0x1414cf190
// hkDebugCommandProcessor::`scalar deleting destructor'
namespace f4m_1414cf1a0 {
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

hkObj* target_1414cf1a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf1a0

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

// @f4 0x1414cf240
// hkSecondaryCommandDispatcher::`scalar deleting destructor'
namespace f4m_1414cf250 {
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

hkObj* target_1414cf250(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf250

// @f4 0x1414cf2a0
// hkTask::`scalar deleting destructor'
namespace f4m_1414cf2b0 {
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

hkObj* target_1414cf2b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf2b0

// @f4 0x1414cf300
// hknpApiCommandProcessor::`scalar deleting destructor'
namespace f4m_1414cf310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkSecondaryCommandDispatcher : public hkReferencedObject {};
class hknpWorld;
class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    void* hknpApiCommandProcessor_scalar_deleting_destructor(unsigned flags);   // scalar deleting destructor
    hknpWorld* m_world;   // 10
};

// src: PC_PDB_2019 0x1414cf310
void* hknpApiCommandProcessor::hknpApiCommandProcessor_scalar_deleting_destructor(unsigned flags) {
    this->hknpApiCommandProcessor::~hknpApiCommandProcessor();
    if (flags & 1)
        hkReferencedObject::operator delete(this, sizeof(hknpApiCommandProcessor));
    return this;
}
}   // namespace f4m_1414cf310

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

// @f4 0x1414cf3b0
// hknpCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cf3c0 {
void op_delete(void *object);

extern void *DAT_142dbaa18;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hknpCollisionDetector_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142dbaa18;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1414cf3c0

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

// @f4 0x1414cf420
// hknpCompositeCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cf430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dbaa18[];
void op_delete(Object*, unsigned char);

void* hknpCompositeCollisionDetector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dbaa18;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1414cf430

// @f4 0x1414cf450
// hknpCompositeCompositeCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cf460 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbaa18[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompositeCompositeCollisionDetector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbaa18);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1414cf460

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

// @f4 0x1414cf5d0
// hknpConstraintForceEventCreator::`scalar deleting destructor'
namespace f4m_1414cf5e0 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpConstraintForceEventCreator_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf5e0

// @f4 0x1414cf610
// hknpConstraintForceExceededEventCreator::`scalar deleting destructor'
namespace f4m_1414cf620 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpConstraintForceExceededEventCreator_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf620

// @f4 0x1414cf650
// hknpConstraintSolver::`scalar deleting destructor'
namespace f4m_1414cf660 {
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

hkObj* target_1414cf660(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf660

// @f4 0x1414cf6b0
// hknpContactConstraintSolver::`scalar deleting destructor'
namespace f4m_1414cf6c0 {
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

hkObj* target_1414cf6c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf6c0

// @f4 0x1414cf710
// hknpContactImpulseClippedEventCreator::`scalar deleting destructor'
namespace f4m_1414cf720 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpContactImpulseClippedEventCreator_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf720

// @f4 0x1414cf750
// hknpContactImpulseEventCreator::`scalar deleting destructor'
namespace f4m_1414cf760 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpContactImpulseEventCreator_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf760

// @f4 0x1414cf790
// hknpConvexCompositeCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cf7a0 {
// hknpConvexConvexCollisionDetector::`scalar deleting destructor'  // src: PC_PDB_2019 0x1414cf7a0

extern const unsigned char DAT_142dbaa18[];  // hknpCollisionDetector::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpConvexConvexCollisionDetector (size 16, base hknpCollisionDetector offset 0)
struct hknpConvexConvexCollisionDetector
{
    const unsigned char* vftable;
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
hknpConvexConvexCollisionDetector* hknpConvexCompositeCollisionDetector_scalar_deleting_destructor(hknpConvexConvexCollisionDetector* self, char flags)
{
    self->vftable = DAT_142dbaa18;
    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 16);
    }
    return self;
}
}   // namespace f4m_1414cf7a0

// @f4 0x1414cf7d0
// hknpConvexConvexCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cf7e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbaa18[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpConvexConvexCollisionDetector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbaa18);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1414cf7e0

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

// @f4 0x1414cf860
// hknpDefaultModifierSet::`scalar deleting destructor'
namespace f4m_1414cf870 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class hknpModifier
{
public:
    virtual ~hknpModifier() throw() {}
};

class hknpWeldingModifier
{
public:
    virtual ~hknpWeldingModifier() throw() {}
};

class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector() throw() {}
    char pad08[8];
};

class hknpManifoldEventCreator : public hknpModifier {};
class hknpContactImpulseEventCreator : public hknpModifier {};
class hknpContactImpulseClippedEventCreator : public hknpModifier {};
class hknpConstraintForceEventCreator : public hknpModifier {};
class hknpConstraintForceExceededEventCreator : public hknpModifier {};
class hknpNeighborWeldingModifier : public hknpWeldingModifier {};
class hknpMotionWeldingModifier : public hknpWeldingModifier {};
class hknpTriangleWeldingModifier : public hknpWeldingModifier {};
class hknpRestitutionModifier : public hknpModifier {};
class hknpSoftContactModifier : public hknpModifier {};
class hknpTriggerModifier : public hknpModifier {};
class hknpSurfaceVelocityModifier : public hknpModifier {};
class hknpMassChangerModifier : public hknpModifier {};
class hknpShapeKeyArrayCacheCdDetector : public hknpCollisionDetector {};
class hknpSetShapeKeyACdDetector : public hknpCollisionDetector {};
class hknpConvexConvexCollisionDetector : public hknpCollisionDetector {};
class hknpConvexCompositeCollisionDetector : public hknpCollisionDetector {};
class hknpCompositeCompositeCollisionDetector : public hknpCollisionDetector {};
class hknpSignedDistanceFieldCollisionDetector : public hknpCollisionDetector {};
class hknpTriggerCollisionDetector : public hknpCollisionDetector {};

// src: PC_PDB_2019 0x1414cf870
class hknpDefaultModifierSet : public hkReferencedObject
{
public:
    virtual ~hknpDefaultModifierSet() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hknpDefaultModifierSet* object = static_cast<hknpDefaultModifierSet*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hknpDefaultModifierSet_scalar_deleting_destructor(uint32_t flags);

    hknpManifoldEventCreator m_manifoldEventCreator;
    hknpContactImpulseEventCreator m_contactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_clippedImpulseEventCreator;
    hknpConstraintForceEventCreator m_constraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_constraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_neighborWeldingModifier;
    hknpMotionWeldingModifier m_motionWeldingModifier;
    hknpTriangleWeldingModifier m_triangleWeldingModifier;
    hknpRestitutionModifier m_restitutionModifier;
    hknpSoftContactModifier m_softContactModifier;
    hknpTriggerModifier m_triggerModifier;
    hknpSurfaceVelocityModifier m_surfaceVelocityModifier;
    hknpMassChangerModifier m_massChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_shapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_setShakeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_cvxCvxCdDetector;
    hknpConvexCompositeCollisionDetector m_cvxCompositeCdDetector;
    hknpCompositeCompositeCollisionDetector m_compositeCompositeCdDetector;
    hknpSignedDistanceFieldCollisionDetector m_signedDistanceFieldCdDetector;
    hknpTriggerCollisionDetector m_triggerCdDetector;
};

void* hknpDefaultModifierSet::hknpDefaultModifierSet_scalar_deleting_destructor(uint32_t flags)
{
    this->hknpDefaultModifierSet::~hknpDefaultModifierSet();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1414cf870

// @f4 0x1414cf940
// hknpInternalCommandProcessor::`scalar deleting destructor'
namespace f4m_1414cf950 {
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

hkObj* target_1414cf950(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cf950

// @f4 0x1414cf9a0
// hknpManifoldEventCreator::`scalar deleting destructor'
namespace f4m_1414cf9b0 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpManifoldEventCreator_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf9b0

// @f4 0x1414cf9e0
// hknpMassChangerModifier::`scalar deleting destructor'
namespace f4m_1414cf9f0 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpMassChangerModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cf9f0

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

// @f4 0x1414cfa70
// hknpMotionWeldingModifier::`scalar deleting destructor'
namespace f4m_1414cfa80 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dba968[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpMotionWeldingModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dba968);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cfa80

// @f4 0x1414cfab0
// hknpMxContactSolver::`scalar deleting destructor'
namespace f4m_1414cfac0 {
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

hkObj* target_1414cfac0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cfac0

// @f4 0x1414cfb10
// hknpNeighborWeldingModifier::`scalar deleting destructor'
namespace f4m_1414cfb20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dba968[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpNeighborWeldingModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dba968);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cfb20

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

// @f4 0x1414cfc10
// hknpRestitutionModifier::`scalar deleting destructor'
namespace f4m_1414cfc20 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpRestitutionModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cfc20

// @f4 0x1414cfc50
// hknpSetShapeKeyACdDetector::`scalar deleting destructor'
namespace f4m_1414cfc60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dbaa18[];
void op_delete(Object*, unsigned char);

void* hknpSetShapeKeyACdDetector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dbaa18;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1414cfc60

// @f4 0x1414cfc80
// hknpShapeKeyArrayCacheCdDetector::`scalar deleting destructor'
namespace f4m_1414cfc90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dbaa18[];
void op_delete(Object*, unsigned char);

void* hknpShapeKeyArrayCacheCdDetector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142dbaa18;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1414cfc90

// @f4 0x1414cfcb0
// hknpSignedDistanceFieldCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cfcc0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbaa18[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSignedDistanceFieldCollisionDetector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbaa18);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1414cfcc0

// @f4 0x1414cfcf0
// hknpSimulation::`scalar deleting destructor'
namespace f4m_1414cfd00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbab48[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSimulation_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbab48);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cfd00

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

// @f4 0x1414cfd80
// hknpSingleThreadedSimulation::`scalar deleting destructor'
namespace f4m_1414cfd90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbab48[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSingleThreadedSimulation_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbab48);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cfd90

// @f4 0x1414cfdc0
// hknpSoftContactModifier::`scalar deleting destructor'
namespace f4m_1414cfdd0 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpSoftContactModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cfdd0

// @f4 0x1414cfe00
// hknpStreamContactSolver::`scalar deleting destructor'
namespace f4m_1414cfe10 {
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

hkObj* target_1414cfe10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cfe10

// @f4 0x1414cfe60
// hknpStreamContactSolverBase::`scalar deleting destructor'
namespace f4m_1414cfe70 {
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

hkObj* target_1414cfe70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414cfe70

// @f4 0x1414cfec0
// hknpTriangleWeldingModifier::`scalar deleting destructor'
namespace f4m_1414cfed0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dba968[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpTriangleWeldingModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dba968);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cfed0

// @f4 0x1414cff00
// hknpTriggerCollisionDetector::`scalar deleting destructor'
namespace f4m_1414cff10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbaa18[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpTriggerCollisionDetector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbaa18);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1414cff10

// @f4 0x1414cff40
// hknpTriggerModifier::`scalar deleting destructor'
namespace f4m_1414cff50 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpTriggerModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_1414cff50

// @f4 0x1414cff80
// hknpWeldingModifier::`scalar deleting destructor'
namespace f4m_1414cff90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dba968[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpWeldingModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dba968);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1414cff90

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

// @f4 0x1414d0380
// hkArrayBase<hkBlockStreamBase::Block *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0390 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct PointerArray
{
    void** data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void PointerArray::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0390

// @f4 0x1414d03e0
// hkArrayBase<hkTaskGraph::Dependency>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d03f0 {
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct FloatArray
{
    float* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void FloatArray::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d03f0

// @f4 0x1414d0440
// hkArrayBase<hkTaskGraph::TaskInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0450 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void ReleaseMemory();
    virtual void GetClass();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void Release()
    {
        if (state.ownership)
        {
            long expected;
            long desired;
            do
            {
                expected = state.word;
                desired = (expected & ~0xffffL) | ((expected - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);

            if (!static_cast<uint16_t>(desired))
                DeleteThis();
        }
    }
};

struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* storage, uint32_t bytes);
};

struct ObjectEntry
{
    ReferencedObject* object;
    uint64_t userData;
};

struct ObjectArray
{
    ObjectEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_3(Allocator* allocator);
};

void ObjectArray::hkArrayBase_clearAndDeallocate_3(Allocator* allocator)
{
    int64_t index = count - 1;
    if (index >= 0)
    {
        ObjectEntry* entry = entries + index;
        do
        {
            ReferencedObject* object = entry->object;
            if (object)
                object->Release();
            entry->object = 0;
            --entry;
        } while (--index >= 0);
    }
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffff) * sizeof(ObjectEntry));
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414d0450

// @f4 0x1414d0510
// hkArrayBase<hkMassElement>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0520 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_4(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1414d0520

// @f4 0x1414d0560
// hkArrayBase<hknpBodyIdPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0570 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0570

// @f4 0x1414d05c0
// hkArrayBase<hkBlockStreamBase::LinkedRange>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d05d0 {
// Empties an hkArray of 32-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Element32
{
    unsigned char unknown000[0x20];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_6(hkMemoryAllocator& allocator);

    Element32* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_6(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element32));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1414d05d0

// @f4 0x1414d0620
// hkArrayBase<hknpSolverSumVelocity>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0630 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_7(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_7(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0630

// @f4 0x1414d0680
// hkArrayBase<hknpSolverVelocity>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414d0690 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_8(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_8(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1414d0690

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

// @f4 0x1414d0ac0
// hkArrayBase<hknpBodyIdPair>::_expandBy   hkarray.inl:351
namespace f4m_1414d0ad0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1414d0ad0

// @f4 0x1414d0b30
// hkArrayBase<hkTaskGraph::TaskInfo>::_expandOne   hkarray.inl:361
namespace f4m_1414d0b40 {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1414d0b40

// @f4 0x1414d0b90
// hkArrayBase<hkMassElement>::_expandOne   hkarray.inl:361
namespace f4m_1414d0ba0 {
// Reference: saved FNV Havok inertia-tensor expandOne helper. Target 144-byte record and vector constants independently bound; field8 remains untouched.
extern const __m128 DAT_143828620,DAT_143828630,DAT_143828640;
struct Vector {__m128 value;Vector(){}Vector(__m128 v):value(v){}Vector& operator=(const Vector& other){value=other.value;return *this;}};
struct Matrix {Vector first,second,third,translation;void Reset(){first=Vector(DAT_143828620);second=Vector(DAT_143828630);third=Vector(DAT_143828640);translation=Vector(_mm_setzero_ps());}};
struct Entry {void* field0;void* field8;__m128 field10,field20,field30,field40;Matrix matrix;Entry(){memset(&field0,0,sizeof(field0));__m128 zero=_mm_setzero_ps();field10=zero;field20=zero;field30=zero;field40=zero;matrix.Reset();}};
struct Heap;struct Array;extern void hkArrayUtil_reserveMore(Heap*,Array*,int);
struct Array {Entry* data;int count,capacity;Entry& hkArrayBase_expandOne_2(Heap&);};
Entry& Array::hkArrayBase_expandOne_2(Heap& heap){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&heap,this,sizeof(Entry));Entry* p=data+count;::new(p)Entry;return data[count++];}
}   // namespace f4m_1414d0ba0

// @f4 0x1414d0c30
// hkSignal1<hknpWorld *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d0c40 {
struct VisitContext;
struct TaggedNode;

struct TaggedLink {
    union {
        uintptr_t bits;
        uint8_t flags;
    };

    TaggedNode* Node() const {
        return reinterpret_cast<TaggedNode*>(bits & ~uintptr_t(3));
    }

    bool IsRemoved() const {
        return (flags & 3) != 0;
    }

    void SetNode(TaggedNode* node) {
        bits = reinterpret_cast<uintptr_t>(node) | (static_cast<uint32_t>(bits) & 3);
    }

    void BeginVisit() {
        bits &= ~uintptr_t(2);
        bits |= 1;
    }

    void EndVisit() {
        bits &= ~uintptr_t(3);
    }
};

struct TaggedNode {
    virtual ~TaggedNode();
    virtual void Reset();
    virtual void Visit(VisitContext* context);
    TaggedLink next;
};

struct TaggedList {
    TaggedLink head;
    void hkSignal1_fire(VisitContext* context);
};

void TaggedList::hkSignal1_fire(VisitContext* context) {
    head.BeginVisit();
    TaggedLink* link = &head;
    TaggedNode* node = link->Node();
    while (node) {
        TaggedNode* next = node->next.Node();
        if (node->next.IsRemoved()) {
            delete node;
            link->SetNode(next);
        } else {
            node->Visit(context);
            if (node->next.IsRemoved()) {
                delete node;
                link->SetNode(next);
            } else {
                link = &node->next;
            }
        }
        node = next;
    }
    head.EndVisit();
}
}   // namespace f4m_1414d0c40

// @f4 0x1414d0d00
// hkSignal2<hknpWorld *,hknpStepInput const &>::_fire   hksignalslots.hxx:124
namespace f4m_1414d0d10 {
struct ListNode_1414d0d10;

struct ListNodeVtbl_1414d0d10 {
    void* (*unk00)(ListNode_1414d0d10* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0d10* self, void* a, void* b);
};

struct ListNode_1414d0d10 {
    ListNodeVtbl_1414d0d10* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_5(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0d10* node = (ListNode_1414d0d10*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0d10*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0d10

// @f4 0x1414d0dd0
// hkSignal2<hknpWorld *,hknpBodyManager *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d0de0 {
struct ListNode_1414d0de0;

struct ListNodeVtbl_1414d0de0 {
    void* (*unk00)(ListNode_1414d0de0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0de0* self, void* a, void* b);
};

struct ListNode_1414d0de0 {
    ListNodeVtbl_1414d0de0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_6(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0de0* node = (ListNode_1414d0de0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0de0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0de0

// @f4 0x1414d0ea0
// hkSignal2<hknpWorld *,hknpConstraintManager *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d0eb0 {
struct ListNode_1414d0eb0;

struct ListNodeVtbl_1414d0eb0 {
    void* (*unk00)(ListNode_1414d0eb0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0eb0* self, void* a, void* b);
};

struct ListNode_1414d0eb0 {
    ListNodeVtbl_1414d0eb0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_7(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0eb0* node = (ListNode_1414d0eb0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0eb0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0eb0

// @f4 0x1414d0f70
// hkSignal2<hknpWorld *,hknpMotionManager *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d0f80 {
struct ListNode_1414d0f80;

struct ListNodeVtbl_1414d0f80 {
    void* (*unk00)(ListNode_1414d0f80* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d0f80* self, void* a, void* b);
};

struct ListNode_1414d0f80 {
    ListNodeVtbl_1414d0f80* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_8(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d0f80* node = (ListNode_1414d0f80*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d0f80*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d0f80

// @f4 0x1414d1040
// hkSignal2<hknpWorld *,hknpSolverData *>::_fire   hksignalslots.hxx:124
namespace f4m_1414d1050 {
struct ListNode_1414d1050;

struct ListNodeVtbl_1414d1050 {
    void* (*unk00)(ListNode_1414d1050* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d1050* self, void* a, void* b);
};

struct ListNode_1414d1050 {
    ListNodeVtbl_1414d1050* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_9(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d1050* node = (ListNode_1414d1050*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d1050*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d1050

// @f4 0x1414d1110
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_fire   hksignalslots.hxx:124
namespace f4m_1414d1120 {
class hknpWorld;

struct ConstraintHandle
{
    uint32_t value;
};

// A connected receiver; the low two bits of next mark it for removal.
class SignalSlot
{
public:
    virtual ~SignalSlot();
    virtual void MatchesTarget();
    virtual void Call(hknpWorld* world, ConstraintHandle handle);

    bool IsRemoved() const { return (static_cast<uint8_t>(next) & 3) != 0; }

    uintptr_t next;  // 08
};

// The low bit of slots marks a signal that is firing, the second one a slot list changed while firing.
class ConstraintSignal
{
public:
    void hkSignal2_fire_10(hknpWorld* world, ConstraintHandle handle);

    uintptr_t slots;  // 00
};

void ConstraintSignal::hkSignal2_fire_10(hknpWorld* world, ConstraintHandle handle)
{
    slots &= ~uintptr_t(2);
    slots |= 1;
    uintptr_t* link = &slots;
    SignalSlot* slot = reinterpret_cast<SignalSlot*>(slots & ~uintptr_t(3));
    while (slot) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(slot->next & ~uintptr_t(3));
        if (slot->IsRemoved()) {
            delete slot;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->Call(world, handle);
            if (slot->IsRemoved()) {
                delete slot;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            } else {
                link = &slot->next;
            }
        }
        slot = next;
    }
    slots &= ~uintptr_t(3);
}
}   // namespace f4m_1414d1120

// @f4 0x1414d11f0
// hkSignal2<hknpWorld *,hknpMotionId>::_fire   hksignalslots.hxx:124
namespace f4m_1414d1200 {
// hkSignal2_fire_11: fires a Havok two-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the two arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// first argument is a world (RTTI name); the second is a 32-bit id passed by value as a small struct (an id handle in
// the SDK's style; which id it is cannot be told from this code), which is what keeps it in its stack slot.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void hkSignal2_fire_11(P0 p0, P1 p1) { _fire(p0, p1); }

    __forceinline void _fire(P0 p0, P1 p1)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};

// A 32-bit id passed by value (own stand-in).
struct ObjectId
{
    unsigned int m_value;
};

class hknpWorld;   // src: RTTI

template void hkSignal2<hknpWorld*, ObjectId>::hkSignal2_fire_11(hknpWorld* p0, ObjectId p1);
}   // namespace f4m_1414d1200

// @f4 0x1414d12d0
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::_fire   hksignalslots.hxx:124
namespace f4m_1414d12e0 {
class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d12e0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d12e0

// @f4 0x1414d13b0
// hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>::_fire   hksignalslots.hxx:124
namespace f4m_1414d13c0 {
class Observer;
struct TaggedLink
{
    uintptr_t value;

    Observer* Get() const { return reinterpret_cast<Observer*>(value & ~uintptr_t(3)); }
    bool IsMarked() const { return (*reinterpret_cast<const unsigned char*>(&value) & 3) != 0; }

    void Replace(Observer* observer)
    {
        value = (value & 3) | reinterpret_cast<uintptr_t>(observer);
    }
};

struct EventSender;
struct EventData;
struct EventReason { uint32_t code; };

class Observer
{
public:
    virtual ~Observer();
    virtual void Reset();
    virtual void Notify(EventSender* sender, EventData* event, EventReason reason);
    TaggedLink next;
};

struct ObserverList
{
    TaggedLink head;

    void hkSignal3_fire_2(EventSender* sender, EventData* event, EventReason reason);
};

void ObserverList::hkSignal3_fire_2(EventSender* sender, EventData* event, EventReason reason)
{
    head.value &= ~uintptr_t(2);
    head.value |= 1;

    TaggedLink* link = &head;
    Observer* observer = head.Get();
    while (observer)
    {
        Observer* next = observer->next.Get();
        if (observer->next.IsMarked())
        {
            delete observer;
            link->Replace(next);
        }
        else
        {
            const EventReason& eventReason = reason;
            observer->Notify(sender, event, eventReason);
            if (observer->next.IsMarked())
            {
                delete observer;
                link->Replace(next);
            }
            else
            {
                link = &observer->next;
            }
        }
        observer = next;
    }
    head.value &= ~uintptr_t(3);
}
}   // namespace f4m_1414d13c0

// @f4 0x1414d1490
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_fire   hksignalslots.hxx:124
namespace f4m_1414d14a0 {
// hkSignal3_fire_3: fires a Havok three-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the three arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// signal is taken as the three-argument one the RTTI names (a world, a constraint description and a constraint id
// handle, hkHandle.h); the id's by-value handle is what keeps the third argument in memory.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void hkSignal3_fire_3(P0 p0, P1 p1, P2 p2) { _fire(p0, p1, p2); }

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1, p2);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

template void hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId>::hkSignal3_fire_3(hknpWorld* p0, const hknpConstraintCinfo* p1, hknpConstraintId p2);
}   // namespace f4m_1414d14a0

// @f4 0x1414d1570
// hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>::_fire   hksignalslots.hxx:124
namespace f4m_1414d1580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1580(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1580
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1580(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d1580

// @f4 0x1414d1640
// hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>::_fire   hksignalslots.hxx:124
namespace f4m_1414d1650 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1650(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1650
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1650(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d1650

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

// @f4 0x1414d2200
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_1414d2210 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1414d2210

// @f4 0x1414d2340
// hkArrayBase<hknpDeactivationState>::_reserve   hkarray.inl:76
namespace f4m_1414d2350 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2350

// @f4 0x1414d2390
// hkArrayBase<hkBlockStreamBase::LinkedRange>::_reserve   hkarray.inl:76
namespace f4m_1414d23a0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d23a0

// @f4 0x1414d23e0
// hkArrayBase<hknpSolverSumVelocity>::_reserve   hkarray.inl:76
namespace f4m_1414d23f0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d23f0

// @f4 0x1414d2430
// hkArrayBase<hknpSolverVelocity>::_reserve   hkarray.inl:76
namespace f4m_1414d2440 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2440

// @f4 0x1414d2480
// hkArrayBase<hknpDeactivationState>::_setSize   hkarray.inl:310
namespace f4m_1414d2490 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d2490

// @f4 0x1414d24e0
// hkArrayBase<hkBlockStreamBase::LinkedRange>::_setSize   hkarray.inl:310
namespace f4m_1414d24f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1414d24f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArrayBase<hkBlockStreamBase::LinkedRange>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414d24f0

// @f4 0x1414d25b0
// hknpWorld::accessConstraint   hknpworld.inl:336
namespace f4m_1414d25c0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    char pad[0x38];
};

class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    char pad10[0x30 - 0x10];
};

class hknpWorld
{
public:
    hknpConstraint& accessConstraint(hknpConstraintId constraintId);

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d25c0
hknpConstraint& hknpWorld::accessConstraint(hknpConstraintId constraintId)
{
    WriteAccessGuard guard(m_threadSafetyCheck);
    {
        ReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_constraintManager.m_constraints[constraintId.m_value];
}
}   // namespace f4m_1414d25c0

// @f4 0x1414d2620
// hkTaskGraph::addTask   hktaskgraph.inl:10
namespace f4m_1414d2630 {
// src: PC_PDB_2019 0x1414d2630
// src: Havok Content Tools 2012.1.0

class hkMemoryAllocator {};
class hkTask;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore, bound in the shared symbol map)
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, int N, class D>
struct hkHandle {
    T m_value;
};

// src: Havok Content Tools 2012.1.0 (hkReferencedObject layout)
class hkTask {
public:
    void* m_vtable;                 // +0
    unsigned short m_refCount;      // +8
    unsigned short m_flags;         // +0xa

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::addReference)
    inline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        for (;;) {
            long old = *ref;
            long next = (((old + 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
    }

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::removeReference)
    inline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long next;
        for (;;) {
            long old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
        if ((unsigned short)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkTask*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

struct hkTaskInfo {
    hkTask* m_task;          // +0
    int m_multiplicity;      // +8
    int m_pad;               // +12
};

struct hkTaskGraph {
    struct TaskIdDiscriminant {};

    hkTaskInfo* m_tasks_data;        // +0
    int m_tasks_size;                // +8
    int m_tasks_capacityAndFlags;    // +12
    char m_dependencies[16];         // +16

    // src: PC_PDB_2019 0x1414d2630
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTask(hkTask* task, int multiplicity);
};

hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
hkTaskGraph::addTask(hkTask* task, int multiplicity)
{
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> handle;
    handle.m_value = (unsigned short)m_tasks_size;

    if (m_tasks_size == (m_tasks_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(hkTaskInfo));
    }

    hkTaskInfo* p = m_tasks_data + m_tasks_size;
    if (p) *(void**)p = 0;

    hkTaskInfo& info = m_tasks_data[m_tasks_size];
    ++m_tasks_size;

    if (task) task->addReference();

    hkTask* old = info.m_task;
    if (old) old->removeReference();

    info.m_task = task;
    info.m_multiplicity = multiplicity;

    return handle;
}
}   // namespace f4m_1414d2630

// @f4 0x1414d28d0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::assignAll   hkbitfield.inl:76
namespace f4m_1414d28e0 {
// src: reasoned layout: a counted array of 32-bit values
struct Array_1414d28e0 {
    unsigned int* data;  // 00
    int count;  // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void hkBitFieldBase_assignAll(Array_1414d28e0* array, unsigned int value)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - value;
    }
}
}   // namespace f4m_1414d28e0

// @f4 0x1414d2980
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>::call   hksignalslots.hxx:58
namespace f4m_1414d2990 {
struct Object_1414d2990
{
    void hkSignal2_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414d2990::hkSignal2_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_1414d2990

// @f4 0x1414d2990
// hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>::call   hksignalslots.hxx:58
namespace f4m_1414d29a0 {
struct hknpBodyQualityId
{
    uint32_t value;
};

class hknpWorldEx {};

struct BodyQualityMemberSlot
{
    const void* dispatch;
    BodyQualityMemberSlot* next;
    hknpWorldEx* world;
    void (hknpWorldEx::*callback)(hknpBodyQualityId);

    void hkSignal1_MemberSlot_call(hknpBodyQualityId quality);
};

void BodyQualityMemberSlot::hkSignal1_MemberSlot_call(hknpBodyQualityId quality)
{
    (world->*callback)(quality);
}
}   // namespace f4m_1414d29a0

// @f4 0x1414d29b0
// hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>::call   hksignalslots.hxx:58
namespace f4m_1414d29c0 {
// hkSignal1_MemberSlot_call_2: a Havok signal's member slot passes the fired argument on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal1_MemberSlot_call_2(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal); a private stand-in, its contents are not used here
struct hknpMaterialId
{
    uint32_t unknown000;
};

class __single_inheritance hknpWorldEx;  // src: RTTI

template void hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::hkSignal1_MemberSlot_call_2(hknpMaterialId p0);
}   // namespace f4m_1414d29c0

// @f4 0x1414d29d0
// hknpSimulation::checkConsistency   hknpsimulation.h:51
namespace f4m_1414d29e0 {
// src: PC_PDB_2019 0x1414d29e0
class hknpWorld;
class hknpSimulation
{
public:
	virtual void checkConsistency(hknpWorld* world, int checkFlags);
};

void hknpSimulation::checkConsistency(hknpWorld* world, int checkFlags)
{
}
}   // namespace f4m_1414d29e0

// @f4 0x1414d29e0
// hkArrayBase<hkBlockStreamBase::Block *>::clear   hkarray.inl:90
namespace f4m_1414d29f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d29f0

// @f4 0x1414d29f0
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::clear   hkarray.inl:90
namespace f4m_1414d2a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a00

// @f4 0x1414d2a00
// hkArrayBase<hkTaskGraph::Dependency>::clear   hkarray.inl:90
namespace f4m_1414d2a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_3(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a10

// @f4 0x1414d2a10
// hkArrayBase<hkTaskGraph::TaskInfo>::clear   hkarray.inl:90
namespace f4m_1414d2a20 {
// src: PC_PDB_2019 0x1414d2a20
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	~hkRefPtr()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
	}
};

namespace hkTaskGraph
{
	struct TaskInfo
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TaskInfo()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1414d2a20
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkTaskGraph::TaskInfo>;
}   // namespace f4m_1414d2a20

// @f4 0x1414d2b50
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2b60 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1414d2b60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1414d2b60 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1414d2b60 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate(PointerArray_1414d2b60* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1414d2b60* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414d2b60

// @f4 0x1414d2bb0
// hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2bc0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_clearAndDeallocate_2(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414d2bc0

// @f4 0x1414d2c10
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2c20 {
// A task held by a graph entry.  The fourth virtual function (vtable slot 3)
// runs when the last reference is released; the two 16-bit counters share one
// 32-bit word.
struct hkTask {
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void onReleased();

    void removeReference() {
        if (m_activeCount == 0) {
            return;
        }
        uint32_t* word = reinterpret_cast<uint32_t*>(&m_refCount);
        for (;;) {
            uint32_t oldWord = *word;
            uint32_t newWord = (oldWord & 0xFFFF0000u) | ((oldWord - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(word), (long)newWord, (long)oldWord) == (long)oldWord) {
                if (static_cast<uint16_t>(newWord) == 0) {
                    onReleased();
                }
                break;
            }
        }
    }

    uint16_t m_refCount;
    uint16_t m_activeCount;
};

struct hkTaskInfo {
    hkTask* m_task;
    void* m_owner;
};

// The heap allocator singleton the graph arrays are bound to.
class hkContainerHeapAllocator {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void fn3();
    virtual void deallocate(void* memory, int bytes);
    virtual void fn5();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray {
    hkTaskInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_3(hkArray* array) {
    hkTaskInfo* data = array->m_data;
    for (int i = array->m_size - 1; i >= 0; --i) {
        hkTaskInfo* info = &data[i];
        if (info->m_task != 0) {
            info->m_task->removeReference();
        }
        info->m_task = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.deallocate(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1414d2c20

// @f4 0x1414d2ce0
// hkArray<hkMassElement,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2cf0 {
// src: PC_PDB_2019 0x0x1414d2cf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2cf0
{
	char m_pad[144];
};

template <typename T, typename A>
class hkArray_1414d2cf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2cf0<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1414d2cf0<Elem_1414d2cf0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2cf0

// @f4 0x1414d2d40
// hkArray<hknpBodyId,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2d50 {
// src: PC_PDB_2019 0x0x1414d2d50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2d50
{
	char m_pad[4];
};

template <typename T, typename A>
class hkArray_1414d2d50
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2d50<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1414d2d50<Elem_1414d2d50, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2d50

// @f4 0x1414d2da0
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2db0 {
// src: PC_PDB_2019 0x1414d2db0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct BodyIdPair_1414d2db0
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<BodyIdPair_1414d2db0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2db0

// @f4 0x1414d2e00
// hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2e10 {
// src: PC_PDB_2019 0x1414d2e10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkBlockStreamBase
{
	class LinkedRange
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2e10

// @f4 0x1414d2e60
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2e70 {
// src: PC_PDB_2019 0x1414d2e70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hknpSolverSumVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2e70

// @f4 0x1414d2ec0
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414d2ed0 {
// src: PC_PDB_2019 0x1414d2ed0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hknpSolverVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2ed0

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

// @f4 0x1414d3110
// hknpBodyManager::destroyBody   hknpbodymanager.inl:78
namespace f4m_1414d3120 {
// src: PC_PDB_2019 0x1414d3120  hknpBodyManager::destroyBody (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpShape : public hkReferencedObject
{
};

extern hkBool hknpBody_s_isShapeReferenceCountingEnabled;   // shape reference counting enabled

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
    };

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_pad50[0x90 - 0x50];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
            DESTROY = 1 << 4,
        };
        void clear();

        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

    void destroyBody(hknpBodyId bodyId);

    __forceinline ScheduledBodyChange& getOrCreateScheduledBodyChange(hknpBodyId bodyId)
    {
        int& changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
        if (changeIndex != 0x7fffffff)
        {
            return m_scheduledBodyChanges[changeIndex];
        }
        changeIndex = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }


    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_pad20[0x5c - 0x20];
    hkUint32 m_numMarkedBodies;
    hkUint8 m_pad60[0x88 - 0x60];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
};

void hknpBodyManager::destroyBody(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    body.m_flags.clear(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED | hknpBody::IS_ACTIVE);
    if (body.m_shape && hknpBody_s_isShapeReferenceCountingEnabled)
    {
        body.m_shape->removeReference();
    }

    ScheduledBodyChange& change = getOrCreateScheduledBodyChange(bodyId);
    change.m_scheduledBodyFlags.orWith(ScheduledBodyChange::DESTROY);
    m_numMarkedBodies++;
}
}   // namespace f4m_1414d3120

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

// @f4 0x1414d33d0
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1414d33e0 {
// hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy
// src: PDB 1.10.155 0x1414d33e0

struct hknpBodyIdPair
{
    uint32_t bodyId;
    uint32_t pad;
};

class hkMemoryAllocator;

// Returned by value through a hidden pointer, as the original's call site shows.
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult&) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpBodyIdPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpBodyIdPair* hkArray_expandBy(hkArray* array, int n)
{
    int oldSize = array->m_size;
    int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & 0x3FFFFFFF) < newSize)
    {
        int grown = (array->m_capacityAndFlags & 0x3FFFFFFF) * 2;
        if (newSize < grown)
            newSize = grown;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, array, newSize, sizeof(hknpBodyIdPair));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace f4m_1414d33e0

// @f4 0x1414d3440
// hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414d3450 {
class Object_1414d2b60;

struct PairEntry_1414d3450
{
    void* unk00;
    uint64_t unk08;
};

struct PairEntryArray_1414d3450
{
    PairEntry_1414d3450* data;
    int32_t size;
    uint32_t flags;
};

extern Object_1414d2b60 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, PairEntryArray_1414d3450* array, uint32_t count);

PairEntry_1414d3450* hkArray_expandOne(PairEntryArray_1414d3450* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    PairEntry_1414d3450* entry = array->data + array->size;
    if (entry != 0)
        entry->unk00 = 0;

    return array->data + array->size++;
}
}   // namespace f4m_1414d3450

// @f4 0x1414d34a0
// hkArray<hkMassElement,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414d34b0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

class hkMatrix3f
{
public:
    void setZero()
    {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }

    void setIdentity()
    {
        m_col0.m_quad = DAT_143828620.m_quad;
        m_col1.m_quad = DAT_143828630.m_quad;
        m_col2.m_quad = DAT_143828640.m_quad;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }

    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d34b0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkMassElement& hkArray<hkMassElement, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1414d34b0

// @f4 0x1414d3540
// hkSignal1<hknpWorld *>::fire   hksignalslots.hxx:120
namespace f4m_1414d3550 {
// hkSignal1_fire_2: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_fire_2(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_fire_2(void* argument)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(argument);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace f4m_1414d3550

// @f4 0x1414d3610
// hkSignal2<hknpWorld *,hknpStepInput const &>::fire   hksignalslots.hxx:120
namespace f4m_1414d3620 {
struct ListNode_1414d3620;

struct ListNodeVtbl_1414d3620 {
    void* (*unk00)(ListNode_1414d3620* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3620* self, void* a, void* b);
};

struct ListNode_1414d3620 {
    ListNodeVtbl_1414d3620* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_12(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3620* node = (ListNode_1414d3620*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3620*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3620

// @f4 0x1414d36e0
// hkSignal2<hknpWorld *,hknpBodyManager *>::fire   hksignalslots.hxx:120
namespace f4m_1414d36f0 {
struct ListNode_1414d36f0;

struct ListNodeVtbl_1414d36f0 {
    void* (*unk00)(ListNode_1414d36f0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d36f0* self, void* a, void* b);
};

struct ListNode_1414d36f0 {
    ListNodeVtbl_1414d36f0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_3(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d36f0* node = (ListNode_1414d36f0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d36f0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d36f0

// @f4 0x1414d37b0
// hkSignal2<hknpWorld *,hknpConstraintManager *>::fire   hksignalslots.hxx:120
namespace f4m_1414d37c0 {
struct ListNode_1414d37c0;

struct ListNodeVtbl_1414d37c0 {
    void* (*unk00)(ListNode_1414d37c0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d37c0* self, void* a, void* b);
};

struct ListNode_1414d37c0 {
    ListNodeVtbl_1414d37c0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_4(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d37c0* node = (ListNode_1414d37c0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d37c0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d37c0

// @f4 0x1414d3880
// hkSignal2<hknpWorld *,hknpMotionManager *>::fire   hksignalslots.hxx:120
namespace f4m_1414d3890 {
struct ListNode_1414d3890;

struct ListNodeVtbl_1414d3890 {
    void* (*unk00)(ListNode_1414d3890* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3890* self, void* a, void* b);
};

struct ListNode_1414d3890 {
    ListNodeVtbl_1414d3890* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3890* node = (ListNode_1414d3890*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3890*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3890

// @f4 0x1414d3950
// hkSignal2<hknpWorld *,hknpSolverData *>::fire   hksignalslots.hxx:120
namespace f4m_1414d3960 {
struct ListNode_1414d3960;

struct ListNodeVtbl_1414d3960 {
    void* (*unk00)(ListNode_1414d3960* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d3960* self, void* a, void* b);
};

struct ListNode_1414d3960 {
    ListNodeVtbl_1414d3960* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_fire_13(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d3960* node = (ListNode_1414d3960*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d3960*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_1414d3960

// @f4 0x1414d3a20
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::fire   hksignalslots.hxx:120
namespace f4m_1414d3a30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire_1414d3a30(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414d3a30
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire_1414d3a30(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d3a30

// @f4 0x1414d3b00
// hkSignal2<hknpWorld *,hknpMotionId>::fire   hksignalslots.hxx:120
namespace f4m_1414d3b10 {
class hknpWorld;

struct hknpMotionId
{
    unsigned int value;
};

// src: reasoned (Havok signal slot layout)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    unsigned int hasNoSubscription() const { return (unsigned int)((uint64_t)m_next & (uint64_t)3); }
    hkSlot* getNext() const { return (hkSlot*)((uint64_t)m_next & ~(uint64_t)3); }

    hkSlot* m_next;
};

template <typename P0, typename P1>
struct hkSignal2Slot : hkSlot
{
    virtual void call(P0 p0, P1 p1) = 0;
};

template <typename P0, typename P1>
struct hkSignal2
{
    hkSlot* m_slots;
};

// hkSignal2<hknpWorld*, hknpMotionId>::fire  // src: PC_PDB_2019 0x1414d3b10
void hkSignal2_fire_14(hkSignal2<hknpWorld*, hknpMotionId>* self, hknpWorld* p0, hknpMotionId p1)
{
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)2);
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots | (uint64_t)1);

    hkSlot** prev = &self->m_slots;
    hkSlot* slot = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
    if (slot)
    {
        do
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
            }
            else
            {
                static_cast<hkSignal2Slot<hknpWorld*, hknpMotionId>*>(slot)->call(p0, p1);
                // The callback may have unsubscribed the slot, so check it again.
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        } while (slot);
    }
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
}
}   // namespace f4m_1414d3b10

// @f4 0x1414d3be0
// hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>::fire   hksignalslots.hxx:120
namespace f4m_1414d3bf0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3bf0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3bf0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3bf0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d3bf0

// @f4 0x1414d3cc0
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::fire   hksignalslots.hxx:120
namespace f4m_1414d3cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3cd0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3cd0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3cd0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace f4m_1414d3cd0

// @f4 0x1414d3da0
// hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>::fire   hksignalslots.hxx:120
namespace f4m_1414d3db0 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3db0
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d3db0

// @f4 0x1414d3e70
// hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>::fire   hksignalslots.hxx:120
namespace f4m_1414d3e80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d3e80(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d3e80(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3e80
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d3e80(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d3e80(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414d3e80

// @f4 0x1414d4070
// hknpConstraintManager::getConstraintIterator   hknpconstraintmanager.inl:80
namespace f4m_1414d4080 {
void hknpConstraintManager_Iterator_ctor(void*, void*);

void* hknpConstraintManager_getConstraintIterator(void* apArg1, void* apArg2)
{
    hknpConstraintManager_Iterator_ctor(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_1414d4080

// @f4 0x1414d4090
// hknpWorld::getConstraintIterator   hknpworld.inl:317
namespace f4m_1414d40a0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_pad0[2];
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager) throw();

        const void* m_constraints;
        const unsigned int m_numConstraints;
        unsigned int m_index;
    };

    unsigned char m_storage[0x30];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpConstraintManager::Iterator getConstraintIterator() const;

    unsigned char m_pad10[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

private:
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019 0x1414d40a0
hknpConstraintManager::Iterator hknpWorld::getConstraintIterator() const
{
    ScopedReadAccess access(m_threadSafetyCheck);
    hknpConstraintManager::Iterator iterator(m_constraintManager);
    return iterator;
}
}   // namespace f4m_1414d40a0

// @f4 0x1414d40e0
// hknpMxContactSolver::getContactSolverType   hknpmxcontactsolver.h:74
namespace f4m_1414d40f0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpMxContactSolver_getContactSolverType()
{
    return 1;
}
}   // namespace f4m_1414d40f0

// @f4 0x1414d40f0
// hknpStreamContactSolver::getContactSolverType   hknpstreamcontactsolver.h:95
namespace f4m_1414d4100 {
struct hknpContactSolverType
{
    enum Enum { kUnknown = 0 };
};

class hknpStreamContactSolver
{
public:
    virtual hknpContactSolverType::Enum getContactSolverType();
};

// src: PC_PDB_2019 0x1414d4100
hknpContactSolverType::Enum hknpStreamContactSolver::getContactSolverType()
{
    return hknpContactSolverType::kUnknown;
}
}   // namespace f4m_1414d4100

// @f4 0x1414d4100
// hknpConstraintForceEventCreator::getEnabledFunctions   hknpconstraintforceeventcreator.h:28
namespace f4m_1414d4110 {
// Returns the bitmask of enabled functions for the event creator.
int hknpConstraintForceEventCreator_getEnabledFunctions()
{
    return 0x40;
}
}   // namespace f4m_1414d4110

// @f4 0x1414d4110
// hknpConstraintForceExceededEventCreator::getEnabledFunctions   hknpconstraintforceexceededeventcreator.h:29
namespace f4m_1414d4120 {
// src: PC_PDB_2019 0x1414d4120
class hknpConstraintForceExceededEventCreator
{
public:
    virtual int getEnabledFunctions();
};

int hknpConstraintForceExceededEventCreator::getEnabledFunctions()
{
    return 0x40;
}
}   // namespace f4m_1414d4120

// @f4 0x1414d4120
// hknpContactImpulseClippedEventCreator::getEnabledFunctions   hknpcontactimpulseclippedeventcreator.h:28
namespace f4m_1414d4130 {
// Returns the bitmask of enabled event functions.
int hknpContactImpulseClippedEventCreator_getEnabledFunctions()
{
	return 33;
}
}   // namespace f4m_1414d4130

// @f4 0x1414d4130
// hknpContactImpulseEventCreator::getEnabledFunctions   hknpcontactimpulseeventcreator.h:27
namespace f4m_1414d4140 {
// Returns the bitmask of enabled functions for this event creator.
int hknpContactImpulseEventCreator_getEnabledFunctions()
{
    return 0x11;
}
}   // namespace f4m_1414d4140

// @f4 0x1414d4140
// hknpManifoldEventCreator::getEnabledFunctions   hknpmanifoldeventcreator.h:28
namespace f4m_1414d4150 {
// hknpModifier is the polymorphic base; its vtable pointer makes hknpRestitutionModifier 8 bytes.
class hknpModifier {
public:
    virtual int getModifierFlags() const;
};

class hknpRestitutionModifier : public hknpModifier {
public:
    // src: PC_PDB_2019 0x1414d4150
    virtual int getEnabledFunctions();
};

int hknpRestitutionModifier::getEnabledFunctions()
{
    return 11;
}
}   // namespace f4m_1414d4150

// @f4 0x1414d4150
// hknpMassChangerModifier::getEnabledFunctions   hknpmasschangermodifier.h:25
namespace f4m_1414d4160 {
// Base modifier type occupying vtable slot 0.
class hknpModifier {
public:
    virtual ~hknpModifier() {}
};

// Modifier whose enabled-function mask is reported to the world.
class hknpMassChangerModifier : public hknpModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4160
int hknpMassChangerModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_1414d4160

// @f4 0x1414d4160
// hknpRestitutionModifier::getEnabledFunctions   hknprestitutionmodifier.h:25
namespace f4m_1414d4170 {
class hknpModifier
{
public:
	virtual ~hknpModifier() {}
};

class hknpTriggerModifier : public hknpModifier
{
public:
	virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4170
int hknpTriggerModifier::getEnabledFunctions()
{
	return 5;
}
}   // namespace f4m_1414d4170

// @f4 0x1414d4170
// hknpSoftContactModifier::getEnabledFunctions   hknpsoftcontactmodifier.h:34
namespace f4m_1414d4180 {
// Returns the enabled modifier functions as a bitmask.
int hknpSoftContactModifier_getEnabledFunctions()
{
    return 15;
}
}   // namespace f4m_1414d4180

// @f4 0x1414d4180
// hknpTriggerModifier::getEnabledFunctions   hknptriggermodifier.h:27
namespace f4m_1414d4190 {
// hknpTriggerModifier virtual slot 1: returns the enabled-function bitmask.
int hknpTriggerModifier_getEnabledFunctions()
{
    return 0x17;
}
}   // namespace f4m_1414d4190

// @f4 0x1414d4190
// hknpWorld::getEventDispatcher   hknpworld.inl:179
namespace f4m_1414d41a0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpEventDispatcher;

class hknpWorld
{
public:
    hknpEventDispatcher* getEventDispatcher() const;

    char pad00[0x648];
    hknpEventDispatcher* m_eventDispatcher;     // 0x648
    char pad650[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d41a0
hknpEventDispatcher* hknpWorld::getEventDispatcher() const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    return m_eventDispatcher;
}
}   // namespace f4m_1414d41a0

// @f4 0x1414d42a0
// hkTask::getName   hktask.h:49
namespace f4m_1414d42b0 {
// The Havok string buffer.  src: PC_PDB_2019 (hkStringBuf), 144 bytes
class hkStringBuf {
public:
    hkStringBuf& operator=(const char* apString);

private:
    uint8_t m_string[144];      // +0x00
};

// The base every referenced Havok object derives from.  src: PC_PDB_2019
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint8_t m_pad008[8];        // +0x08
};

// src: PC_PDB_2019 (hkTask), 16 bytes
class hkTask : public hkReferencedObject {
public:
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;
};

// The empty string literal the node attribute buffer is set to.
// src: PC_PDB_2019 0x142c4bb83 (pooled "")
extern "C" const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x1414d42b0
//
// A task with no special name: the base name is "Unnamed" and, when the caller
// wants node attributes, they are cleared to the empty string.
void hkTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    nameOut = "Unnamed";
    if (nodeAttributesOut != NULL)
        *nodeAttributesOut = DAT_142c4bb83;
}
}   // namespace f4m_1414d42b0

// @f4 0x1414d42e0
// hknpPostCollideTask::getName   hknpworld.cpp:177
namespace f4m_1414d42f0 {
void hkStringBuf_op_assign(void*, const char*);

void hknpPostCollideTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Post Collide");
}
}   // namespace f4m_1414d42f0

// @f4 0x1414d42f0
// hknpPostSolveTask::getName   hknpworld.cpp:200
namespace f4m_1414d4300 {
void hkStringBuf_op_assign(void*, const char*);

void hknpPostSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Post Solve");
}
}   // namespace f4m_1414d4300

// @f4 0x1414d4300
// hknpSimulationContext::getNumCpuThreads   hknpsimulationcontext.inl:10
namespace f4m_1414d4310 {
// src: PC_PDB_2019 0x1414d4310  hkArrayBase<unsigned int>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace f4m_1414d4310

// @f4 0x1414d4310
// hknpSpaceSplitter::getNumLinks   hknpspacesplitter.inl:88
namespace f4m_1414d4320 {
// src: PC_PDB_2019 0x1414d4320  hknpSpaceSplitter::getNumLinks
struct hknpSpaceSplitter
{
    uint8_t pad0[0x20];      // 0x00
    int numLinks;             // 0x20
    int getNumLinks() const;
};

int hknpSpaceSplitter::getNumLinks() const
{
    return numLinks;
}
}   // namespace f4m_1414d4320

// @f4 0x1414d4320
// hkArrayBase<unsigned int>::getSize   hkarray.inl:41
namespace f4m_1414d4330 {
// src: PC_PDB_2019 0x1414d4330  hkArrayBase<hkTaskGraph::TaskInfo>::hkArrayBase_getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_1414d4330

// @f4 0x1414d4330
// hkArrayBase<hknpDeactivatedIsland *>::getSize   hkarray.inl:41
namespace f4m_1414d4340 {
// src: PC_PDB_2019 0x1414d4340  hkArrayBase<hknpDeactivatedIsland*>::hkArrayBase_getSize_2
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_1414d4340

// @f4 0x1414d4340
// hkArrayBase<hkTaskGraph::TaskInfo>::getSize   hkarray.inl:41
namespace f4m_1414d4350 {
// src: PC_PDB_2019 0x1414d4350  hkArrayBase<hknpDeactivationState>::hkArrayBase_getSize_3
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_3() const;
};

int hkArrayBase::hkArrayBase_getSize_3() const
{
    return size;
}
}   // namespace f4m_1414d4350

// @f4 0x1414d4350
// hkArrayBase<hknpSolverData::ThreadData>::getSize   hkarray.inl:41
namespace f4m_1414d4360 {
// src: PC_PDB_2019 0x1414d4360  int hkArrayBase<hknpSolverData::ThreadData>::hkArrayBase_getSize_4() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_4() const;
};

int hkArrayBase::hkArrayBase_getSize_4() const
{
    return size;
}
}   // namespace f4m_1414d4360

// @f4 0x1414d4360
// hkArrayBase<hknpDeactivationState>::getSize   hkarray.inl:41
namespace f4m_1414d4370 {
// src: PC_PDB_2019 0x1414d4370  int hkArrayBase<hkBlockStreamBase::Range>::hkArrayBase_getSize_5() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_5() const;
};

int hkArrayBase::hkArrayBase_getSize_5() const
{
    return size;
}
}   // namespace f4m_1414d4370

// @f4 0x1414d4370
// hkArrayBase<hkBlockStreamBase::LinkedRange>::getSize   hkarray.inl:41
namespace f4m_1414d4380 {
// src: PC_PDB_2019 0x1414d4380  int hkArrayBase<hkBlockStreamBase::LinkedRange>::hkArrayBase_getSize_6() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_6() const;
};

int hkArrayBase::hkArrayBase_getSize_6() const
{
    return size;
}
}   // namespace f4m_1414d4380

// @f4 0x1414d4380
// hkArrayBase<hkBlockStreamBase::Range>::getSize   hkarray.inl:41
namespace f4m_1414d4390 {
// src: PC_PDB_2019 0x1414d4390  
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_7() const;
};

int hkArrayBase::hkArrayBase_getSize_7() const
{
    return size;
}
}   // namespace f4m_1414d4390

// @f4 0x1414d4390
// hkArrayBase<hknpBody>::getSize   hkarray.inl:41
namespace f4m_1414d43a0 {
// src: PC_PDB_2019 0x1414d43a0  int hkArrayBase<hkBlockStreamBase::Range>::hkArrayBase_getSize_8() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_8() const;
};

int hkArrayBase::hkArrayBase_getSize_8() const
{
    return size;
}
}   // namespace f4m_1414d43a0

// @f4 0x1414d43a0
// hkTask::getSpuElf   hktask.h:41
namespace f4m_1414d43b0 {
class hkTask
{
public:
    virtual void* getSpuElf();
};

// src: PC_PDB_2019 0x1414d43b0
void* hkTask::getSpuElf()
{
    return NULL;
}
}   // namespace f4m_1414d43b0

// @f4 0x1414d43b0
// hkTaskGraph::getTasks   hktaskgraph.h:65
namespace f4m_1414d43c0 {
void* hkTaskGraph_getTasks(void* value)
{
    return value;
}
}   // namespace f4m_1414d43c0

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

// @f4 0x1414d43e0
// hkSignal::hasSubscriptions   hksignalslots.h:75
namespace f4m_1414d43f0 {
bool hkSignal_hasSubscriptions(const uint64_t* self)
{
    return (*self & 0xfffffffffffffffcULL) != 0;
}
}   // namespace f4m_1414d43f0

// @f4 0x1414d43f0
// hknpDeactivationManager::initDeactivationManager   hknpdeactivationmanager.inl:65
namespace f4m_1414d4400 {
void hknpDeactivationManager_initDeactivationManager(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace f4m_1414d4400

// @f4 0x1414d4400
// hknpConstraintManager::ConstraintOps::invalidate   hknpconstraintmanager.h:124
namespace f4m_1414d4410 {
// src: REASONED sets the result to the largest signed 32-bit value.
void SetSignedMaximum(int32_t* value) {
    *value = 2147483647;
}
}   // namespace f4m_1414d4410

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

// @f4 0x1414d4420
// hkArrayBase<hknpBodyManager::ScheduledBodyChange>::isEmpty   hkarray.inl:59
namespace f4m_1414d4430 {
// src: reasoned layout: a count at +8
struct Counted_1414d4430 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_isEmpty(const Counted_1414d4430* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414d4430

// @f4 0x1414d4430
// hkArrayBase<hkTaskGraph::TaskInfo>::isEmpty   hkarray.inl:59
namespace f4m_1414d4440 {
// src: reasoned layout: a count at +8
struct Counted_1414d4440 {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result (a second instantiation). Name unknown.
bool* hkArrayBase_isEmpty_2(const Counted_1414d4440* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace f4m_1414d4440

// @f4 0x1414d4440
// hkBlockStreamBase::Range::isEmpty   hkblockstreambaserange.inl:40
namespace f4m_1414d4450 {
// src: reasoned - negated dword field test at 0xc
bool hkBlockStreamBase_Range_isEmpty(void* self)
{
    return !(*(int*)((char*)self + 0xc));
}
}   // namespace f4m_1414d4450

// @f4 0x1414d4450
// hknpConstraint::isEnabled   hknpconstraint.h:85
namespace f4m_1414d4460 {
// src: reasoned layout: a flag in bit 2 of the byte at +0x16
struct Flags_1414d4460 {
    char unk00[0x16];
    unsigned char bit0 : 1;  // 16
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
};

// src: reasoned; true when bit 2 of the +0x16 byte is clear. Name unknown.
bool hknpConstraint_isEnabled(const Flags_1414d4460* flags)
{
    return !flags->bit2;
}
}   // namespace f4m_1414d4460

// @f4 0x1414d4460
// hknpBodyManager::isFull   hknpbodymanager.inl:73
namespace f4m_1414d4470 {
bool hknpBodyManager_isFull(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x24) == 0x7fffffff;
}
}   // namespace f4m_1414d4470

// @f4 0x1414d4470
// hknpConstraintManager::isFull   hknpconstraintmanager.inl:53
namespace f4m_1414d4480 {
bool hknpConstraintManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace f4m_1414d4480

// @f4 0x1414d4480
// hknpMotionManager::isFull   hknpmotionmanager.inl:53
namespace f4m_1414d4490 {
bool hknpMotionManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace f4m_1414d4490

// @f4 0x1414d4490
// hkSimdFloat32::isNotEqual   hkssesimdreal.inl:281
namespace f4m_1414d44a0 {
// Whether the first lanes of the two vectors differ.
int32_t hkSimdFloat32_isNotEqual(const __m128* vector, const __m128* other) {
    return _mm_ucomineq_ss(*vector, *other);
}
}   // namespace f4m_1414d44a0

// @f4 0x1414d44b0
// hknpMotion::isStatic   hknpmotion.inl:134
namespace f4m_1414d44c0 {
// src: reasoned - negated dword field test at 0x2c
bool hknpMotion_isStatic(void* self)
{
    return !(*(int*)((char*)self + 0x2c));
}
}   // namespace f4m_1414d44c0

// @f4 0x1414d44c0
// hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44d0 {
bool hkHandle_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44d0

// @f4 0x1414d44d0
// hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44e0 {
bool hkHandle_isValid_2(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44e0

// @f4 0x1414d44e0
// hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>::isValid   hkhandle.h:75
namespace f4m_1414d44f0 {
bool hkHandle_isValid_3(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d44f0

// @f4 0x1414d44f0
// hknpConstraintManager::Iterator::isValid   hknpconstraintmanager.inl:22
namespace f4m_1414d4500 {
bool hknpConstraintManager_Iterator_isValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0xc) != 0x7fffffffu;
}
}   // namespace f4m_1414d4500

// @f4 0x1414d4500
// hknpConstraint::isValid   hknpconstraint.inl:29
namespace f4m_1414d4510 {
bool hknpConstraint_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace f4m_1414d4510

// @f4 0x1414d4510
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpEventHandlerInput const &,hknpEvent const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d4520 {
int hkSignal2_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4520

// @f4 0x1414d4530
// hkSignal1<hknpBodyQualityId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpBodyQualityId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d4540 {
int hkSignal1_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4540

// @f4 0x1414d4550
// hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx,void (__cdecl hknpWorldEx::*)(hknpMaterialId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1414d4560 {
int hkSignal1_MemberSlot_matchMethod_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1414d4560

// @f4 0x1414d4570
// hknpConstraintManager::Iterator::next   hknpconstraintmanager.inl:10
namespace f4m_1414d4580 {
uint32_t hknpConstraintManager_Iterator_next(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
  if (value1 < ((uint32_t *)argument1)[2]) {
    do {
      if (*(int *)((uint64_t)value1 * 0x38 + *argument1) != 0x7fffffff) {
        return value1;
      }
      value1 = value1 + 1;
      *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
    } while (value1 < ((uint32_t *)argument1)[2]);
  }
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0x7fffffff;
  return value1;
}
}   // namespace f4m_1414d4580

// @f4 0x1414d45c0
// hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>::noneIsSet   hkbasetypes.h:807
namespace f4m_1414d45d0 {
// Whether none of the bits in a_mask are set in the flag byte, as a 32-bit 0 or 1.
int hkFlags_noneIsSet(const unsigned char* a_flags, unsigned char a_mask)
{
	return (*a_flags & a_mask) == 0;
}
}   // namespace f4m_1414d45d0

// @f4 0x1414d45d0
// hkFlags<enum hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short>::noneIsSet   hkbasetypes.h:807
namespace f4m_1414d45e0 {
// src: reasoned; 1 when none of the mask bits are set in the 16-bit value. Name unknown.
int hkFlags_noneIsSet_2(const unsigned short* value, unsigned short mask)
{
    return (*value & mask) == 0;
}
}   // namespace f4m_1414d45e0

// @f4 0x1414d45e0
// hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>::orWith   hkbasetypes.h:799
namespace f4m_1414d45f0 {
// src: reasoned; adds a set of bits to a flag byte.
void hkFlags_orWith(uint8_t* flags, uint8_t bits)
{
    *flags |= bits;
}
}   // namespace f4m_1414d45f0

// @f4 0x1414d45f0
// hknpMotionManager::overrideCellIndexInternal   hknpmotionmanager.inl:109
namespace f4m_1414d4600 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
};
void hknpMotionManager_overrideCellIndexInternal(UnknownRecord* record, unsigned char value)
{
    record->unk3e = value;
}
}   // namespace f4m_1414d4600

// @f4 0x1414d4600
// hkSecondaryCommandDispatcher::print   hkcommandstream.h:76
namespace f4m_1414d4610 {
class hkCommand;
class hkOstream;

class hkSecondaryCommandDispatcher
{
public:
    virtual void print(hkCommand const& command, hkOstream& stream) const;
};

// src: PC_PDB_2019 0x1414d4610
void hkSecondaryCommandDispatcher::print(hkCommand const& command, hkOstream& stream) const
{
}
}   // namespace f4m_1414d4610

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

// @f4 0x1414d4630
// hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414d4640 {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element { uint32_t value; };
struct ArrayStorage
{
    Element* data;
    int size;
    int capacityAndFlags;
};

void hkArray_pushBack(ArrayStorage& array, const Element& item)
{
    if (array.size == (array.capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &array, sizeof(Element));
    }
    std::copy_n(&item, 1, array.data + array.size);
    ++array.size;
}
}   // namespace f4m_1414d4640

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

// @f4 0x1414d4730
// hknpBodyManager::removeSingleBodyFromPendingAddLists   hknpbodymanager.inl:152
namespace f4m_1414d4740 {
// src: PC_PDB_2019 0x1414d4740  hknpBodyManager::removeSingleBodyFromPendingAddLists (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
        };
        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

protected:
    hkBool32 removeSingleBodyFromPendingAddLists(hknpBodyId bodyId);

public:

    hkUint8 m_pad0[0x88];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

hkBool32 hknpBodyManager::removeSingleBodyFromPendingAddLists(hknpBodyId bodyId)
{
    int changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
    if (changeIndex == 0x7fffffff)
    {
        return 0;
    }
    ScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
    if (!change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE))
    {
        return 0;
    }
    hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
    int last = list.getSize() - 1;
    int index = change.m_pendingAddIndex;
    if (index != last)
    {
        hknpBodyId movedId = list[last];
        m_scheduledBodyChanges[m_scheduledBodyChangeIndices[movedId.value()]].m_pendingAddIndex = index;
        list[index] = movedId;
    }
    list.popBack();
    change.m_pendingAddIndex = 0x7fffffff;
    change.m_scheduledBodyFlags.clear(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE);
    return 1;
}
}   // namespace f4m_1414d4740

// @f4 0x1414d47f0
// hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414d4800 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4800

// @f4 0x1414d4850
// hkArray<hknpSolverVelocity,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414d4860 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_2(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d4860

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

// @f4 0x1414d4950
// hkRefPtr<hknpBodyQualityLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d4960 {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. The object is an intrusively reference-counted node: a 16-bit count
// packed next to a 16-bit flag word, released through its vtable when the count drops to zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. A single-owner handle that releases the object it used to point at.
class RefCountedHandle {
public:
    void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject* object);

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_setAndDontIncrementRefCount(RefCountedObject* object)
{
    RefCountedObject* old = m_ptr;
    if (old && old != object && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = object;
}
}   // namespace f4m_1414d4960

// @f4 0x1414d49c0
// hkRefPtr<hknpMaterialLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d49d0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d49d0

// @f4 0x1414d4a30
// hkRefPtr<hknpMotionPropertiesLibrary>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1414d4a40 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1414d4a40

// @f4 0x1414d4ad0
// hkArray<hknpDeactivationState,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1414d4ae0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d4ae0

// @f4 0x1414d4b30
// hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1414d4b40 {
namespace hkBlockStreamBase {
class LinkedRange { public:
 unsigned __int64 field00; unsigned field08; unsigned m_numElements; void* m_next; unsigned __int64 field18;
 LinkedRange():m_numElements(0),m_next(0){}
};
}
// src: PC_PDB_2019 0x1414d4b40
void hkArray_setSize_2(hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>* self,int size){ self->setSize(size); }
}   // namespace f4m_1414d4b40

// @f4 0x1414d4bc0
// hknpGrid<hkBlockStreamBase::LinkedRange>::setSize   hknpgrid.inl:29
namespace f4m_1414d4bd0 {
class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline Range() { m_numElements = 0; }

        Block* m_startBlock;           // 00
        int m_startByteLocation;       // 08
        int m_numElements;             // 0C
    };

    __declspec(align(16)) class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() { m_next = nullptr; }

        __forceinline void clearRange()
        {
            m_startBlock = nullptr;
            m_numElements = 0;
            m_next = nullptr;
        }

        LinkedRange* m_next;           // 10
    };
};

template <typename T>
class hknpGrid
{
public:
    void setSize(int size);

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1414d4bd0
template <>
void hknpGrid<hkBlockStreamBase::LinkedRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        m_entries[i].clearRange();
    }
}
}   // namespace f4m_1414d4bd0
