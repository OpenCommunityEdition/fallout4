#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include "hknpSolverInfo.h"
#include <type_traits>
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1418d41d0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1418d41e0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1418d41e0

// @f4 0x1418d41f0
// hkbnpPhysicsInterface::hkbnpPhysicsInterface   hkbnpphysicsinterface.cpp:168
namespace f4m_1418d4200 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned int m38; // +0x38
    uint8_t pad3c[0x4];
    unsigned short m40; // +0x40
    uint8_t pad42[0xe];
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char DAT_142dd1928[];
extern unsigned char DAT_142dd1a38[];
void hkbnpPhysicsInterface_init(void*, void*, void*, void*, void*);

void* hkbnpPhysicsInterface_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dd1928;
    apArg1->m10 = DAT_142dd1a38;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m40)[0] = 0x8000;
    (&apArg1->m38)[0] = 0xfffffff1;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m7c)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    hkbnpPhysicsInterface_init(apArg1, apArg2, apArg3, apArg4, apArg5);
    return apArg1;
}
}   // namespace f4m_1418d4200

// @f4 0x1418d4890
// hkbnpPhysicsInterface::createHandle   hkbnpphysicsinterface.cpp:293
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418d48a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    int32_t m_serialAndIndex;

    hkBool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

struct hknpBody
{
    uint8_t pad00[0x40];
    uint8_t m_flags;
    uint8_t pad41[0x4f];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck* m_check;
    hknpReadAccessGuard(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    ~hknpReadAccessGuard() { m_check->releaseReadAccess(); }
};

class hknpWorld : public hkReferencedObject
{
public:
    hkBool32 isBodyValid(hknpBodyId bodyId)
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return (bodyId.isValid() &&
            static_cast<uint32_t>(bodyId.m_serialAndIndex) < static_cast<uint32_t>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0);
    }

    uint8_t pad10[0x10];
    hkArray<hknpBody> m_bodies;
    uint8_t pad30[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
struct hkbnpRefCountedId : public hkReferencedObject
{
    hkbnpRefCountedId(T id) : m_id(id) {}
    virtual ~hkbnpRefCountedId();

    T m_id;
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    uint8_t pad10[0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hkbnpRefCountedId<hknpBodyId>* createHandle(hknpBodyId bodyId) const;

    hkRefPtr<hknpWorld> m_world;
    uint8_t pad20[0x30];
    mutable hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
};

// src: PC_PDB_2019 0x1418d48a0
hkbnpRefCountedId<hknpBodyId>* hkbnpPhysicsInterface::createHandle(hknpBodyId bodyId) const
{
    hkReferencedObject::lockAll();
    hknpWorld* world = m_world.val();
    if (world && bodyId.isValid() && world->isBodyValid(bodyId))
    {
        hkbnpRefCountedId<hknpBodyId>* handle = new hkbnpRefCountedId<hknpBodyId>(bodyId);
        m_newRbHandles.pushBack(handle);
        hkReferencedObject::unlockAll();
        return handle;
    }
    hkReferencedObject::unlockAll();
    return 0;
}
}   // namespace f4m_1418d48a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418d4ab0
// hkbnpPhysicsInterface::onBodyDestroyedSignal   hkbnpphysicsinterface.cpp:339
namespace f4m_1418d4ac0 {
class hknpWorld;
struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_value == other.m_value; }

    unsigned int m_value;       // 0x7fffffff: no body
};
struct BodyUser
{
    uint64_t unk00, unk08;
    hknpBodyId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void hkbnpPhysicsInterface_onBodyDestroyedSignal(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68;
    BodyUser** m_users;           // 0x70
    int m_numUsers;
};

// Subscribed to the signal that a body is destroyed: entries that still use the body forget it.
void hkbnpPhysicsInterface::hkbnpPhysicsInterface_onBodyDestroyedSignal(hknpWorld*, hknpBodyId removedId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        BodyUser* user = m_users[i];
        if (user->m_id == removedId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace f4m_1418d4ac0

// @f4 0x1418d4af0
// hkbnpPhysicsInterface::onConstraintDestroyedSignal   hkbnpphysicsinterface.cpp:344
namespace f4m_1418d4b00 {
class hknpWorld;
struct hknpConstraintId
{
    bool operator==(const hknpConstraintId& other) const { return m_value == other.m_value; }

    unsigned int m_value;       // 0x7fffffff: no constraint
};
struct ConstraintUser
{
    uint64_t unk00, unk08;
    hknpConstraintId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void hkbnpPhysicsInterface_onConstraintDestroyedSignal(hknpWorld* world, hknpConstraintId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    ConstraintUser** m_users;           // 0x80
    int m_numUsers;
};

// Subscribed to the signal that a constraint is destroyed: entries that still use the constraint forget it.
void hkbnpPhysicsInterface::hkbnpPhysicsInterface_onConstraintDestroyedSignal(hknpWorld*, hknpConstraintId removedId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        ConstraintUser* user = m_users[i];
        if (user->m_id == removedId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace f4m_1418d4b00

// @f4 0x1418d4d70
// hkbnpPhysicsInterface::createRagdollInterface   hkbnpphysicsinterface.cpp:376
namespace f4m_1418d4d80 {
typedef uint64_t vfunc_t(...);

class hkClass;
class hkRootLevelContainer;
class hkbCharacterSetup;
class hkbRagdollInterface;
class hkbnpPhysicsInterface;
class hknpPhysicsSystemData;
namespace hknpRagdollUtils { void optimizeInertias(hknpPhysicsSystemData *, float); }
class hkClass {
public:
    char const * getName() const;
};
class hkRootLevelContainer {
public:
    void * findObjectByType(char const *, void const *) const;
};
class hkbnpPhysicsInterface {
public:
    virtual hkbRagdollInterface * createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hknpRagdollDataClass;

uint8_t hkError_messageWarning(uint64_t, uint8_t *, char *, uint64_t);
uint8_t hkErrStream_ctor(uint8_t *, uint8_t *, int);
void hkErrStream_dtor(uint8_t *);
uint64_t hkbnpRagdollInterface_ctor(uint8_t *, uint8_t *, uint8_t *);

uint8_t * hkOstream_op_shift_left(uint8_t *, char *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x1418d4d80
hkbRagdollInterface * hkbnpPhysicsInterface::createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)__formal;
    uint8_t * a2 = (uint8_t *)&rootContainer;
    char *v1;
    uint8_t *v2;
    uint8_t * v3;
    uint8_t *this_00;
    uint8_t *v4;

    v1 = ((char *)(((hkClass *)((uint8_t *)&hknpRagdollDataClass))->getName()));
    v2 = ((uint8_t *)(((hkRootLevelContainer *)(a2))->findObjectByType((char const *)(v1), (void const *)((uint8_t *)0x0))));
    if (v2 != (uint8_t *)0x0) {
        hknpRagdollUtils::optimizeInertias((hknpPhysicsSystemData *)(v2), 1.5f);
        v3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)((int64_t)v3 + 0x58) + 8)))(*(int64_t **)((int64_t)v3 + 0x58),0x60);
        if (this_00 != (uint8_t *)0x0) {
            v4 = (uint8_t *)hkbnpRagdollInterface_ctor(this_00,self,(uint8_t *)v2);
            return (hkbRagdollInterface *)(v4);
        }
    }
    else {
        uint8_t s228[32];
        uint8_t s208 [512];
        hkErrStream_ctor(s228,s208,0x200);
        hkOstream_op_shift_left((uint8_t *)s228,"Could not find ragdoll data in root level container.");
        hkError_messageWarning(0xabbae4d0,s208,"hkbnpPhysicsInterface.cpp",0x1a9);
        hkErrStream_dtor(s228);
    }
    return (hkbRagdollInterface *)((uint8_t *)0x0);
}
}   // namespace f4m_1418d4d80

// @f4 0x1418d5490
// hkbnpPhysicsInterface::createRagdollController   hkbnpphysicsinterface.cpp:565
namespace f4m_1418d54a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Provider_1418d54a0
{
    virtual void unk00() = 0;
    virtual void* unk08(uint32_t size) = 0;
};

struct ThreadData_1418d54a0
{
    uint8_t unk00[0x58]; 
    Provider_1418d54a0* unk58; 
};

struct Source_1418d54a0
{
    uint64_t unk00; 
    void* unk08; 
};

void* hkbnpRagdollPoweredConstraintController_ctor(void* target, void* item);
void* hkbnpRagdollRigidBodyController_ctor(void* target, void* item);

static inline void* Acquire_1418d54a0()
{
    return static_cast<ThreadData_1418d54a0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->unk58->unk08(0x18);
}

void* hkbnpPhysicsInterface_createRagdollController(void* owner, const int8_t* selector, Source_1418d54a0* source)
{
    int value = *selector;
    void* item = source->unk08;
    switch (value)
    {
    case 2:
    {
        void* target = Acquire_1418d54a0();
        if (target)
            return hkbnpRagdollRigidBodyController_ctor(target, item);
        break;
    }
    case 1:
    {
        void* target = Acquire_1418d54a0();
        if (target)
            return hkbnpRagdollPoweredConstraintController_ctor(target, item);
        break;
    }
    }
    return 0;
}
}   // namespace f4m_1418d54a0

// @f4 0x1418d5520
// hkbnpPhysicsInterface::castRay   hkbnpphysicsinterface.cpp:584
namespace f4m_1418d5530 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_1418d5530;

struct Object_1418d5530
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, int, void*, void*);
};


// src: PC_PDB_2019 names this hkbnpPhysicsInterface::castRay (the overload without a filter); that member name is
// already bound to another overload's address in the shared map, so the placeholder stays
void* hkbnpPhysicsInterface_castRay(Object_1418d5530* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    apArg1->vf1(apArg2, apArg3, apArg4, 0, apArg5, apArg6);
    return apArg2;
}
}   // namespace f4m_1418d5530

// @f4 0x1418d5560
// hkbnpPhysicsInterface::castRay   hkbnpphysicsinterface.cpp:590
namespace f4m_1418d5570 {
extern const float DAT_142cbf224;
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start,
                                const hkVector4f &end) {
  const __m128 zero = _mm_setzero_ps();
  hkVector4f delta;
  delta.setSub(end, start);
  hkVector4f &dir = delta;
  dir.setXYZ_W(delta, hkVector4f::getConstant<HK_QUADREAL_1>());
  dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(dir.m_quad, zero), dir.m_quad);
  ray.m_direction = dir;
  hkVector4f invDirection;
  const __m128 parallel = _mm_cmpeq_ps(dir.m_quad, zero);
  hkVector4f reciprocal;
  reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
  hkVector4f limit;
  limit.setAll(3.40282e+38f);
  limit.setFlipSign(limit, dir);
  invDirection.setSelect(hkVector4fComparison::convert(parallel), limit,
                         reciprocal);
  invDirection.setInt24W(
      int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_invDirection = invDirection;
  ray.m_origin = start;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery(const hkVector4f &from, const hkVector4f &to) : m_flags(0) {
    setEndPoints(m_ray, from, to);
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    hkUint64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  virtual void addHit(const hknpCollisionResult &);
  hknpClosestHitCollector() {
    m_hints = 0;
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = DAT_142cbf224;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
class hknpThreadSafetyCheck {
public:
  struct ReadGuard {
    hknpThreadSafetyCheck &check;
    ReadGuard(hknpThreadSafetyCheck &c) : check(c) {
      check.acquireReadAccess();
    }
    ~ReadGuard() { check.releaseReadAccess(); }
  };
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpModifierManager {
  char m_modifiers[1512];
  hknpCollisionFilter *m_collisionFilter;
};
class hknpWorld {
public:
  char m_managers[336];
  hknpModifierManager *m_modifierManager;
  char m_simulation[1336];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
  hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::ReadGuard guard(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
};
class hkbnpPhysicsInterface {
public:
  virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned,
                         float &, hkVector4f &);
  hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d5570
hkBool hkbnpPhysicsInterface::castRay(const hkVector4f &fromWS,
                                      const hkVector4f &toWS,
                                      unsigned collisionFilterInfo,
                                      float &hitFractionOut,
                                      hkVector4f &normalWSOut) {
  if (!m_world.val())
    return false;
  hkMonitorStream::getInstance().timer("TtcastRay");
  hknpRayCastQuery query(fromWS, toWS);
  query.m_filter = m_world->getCollisionFilter();
  query.m_filterData.m_collisionFilterInfo = collisionFilterInfo;
  hknpClosestHitCollector rayCollector;
  m_world->castRay(query, &rayCollector);
  bool hit = static_cast<bool>(rayCollector.m_hasHit);
  if (hit) {
    normalWSOut = rayCollector.m_hit.m_normal;
    hkSimdFloat32 hitFraction =
        hkSimdFloat32::fromFloat(rayCollector.m_hit.m_fraction);
    hkSimdFloat32 maxFraction = query.m_ray.m_direction.getComponent<3>();
    const __m128 zeroFraction = _mm_cmpeq_ps(
        query.m_ray.m_direction.getComponent<3>().m_real, _mm_setzero_ps());
    hkSimdFloat32 fraction;
    fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(hitFraction, maxFraction);
    hitFractionOut =
        _mm_cvtss_f32(_mm_andnot_ps(zeroFraction, fraction.m_real));
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
  return hit;
}
}   // namespace f4m_1418d5570

// @f4 0x1418d5c90
// hkbnpPhysicsInterface::isCollisionEnabled   hkbnpphysicsinterface.cpp:725
namespace f4m_1418d5ca0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x150];
    Object3* m150;
};

struct Object3
{
    uint8_t pad0[0x5e8];
    Object4* m5e8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned char vf5(int, int, void*, void*);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    unsigned char m0;
};

struct StackObj30
{
    unsigned short m0;
    uint8_t pad2[0x2];
    int m4;
    void* m8;
    uint8_t pad10[0x20];
    void* m30;
};

struct StackObj68
{
    unsigned short m0;
    uint8_t pad2[0x2];
    int m4;
    void* m8;
    uint8_t pad10[0x20];
    void* m30;
};

extern "C" Object5* hknpSphereShape_createSphereShape(void*, float, int, int);
extern "C" void hkString_memSet(void*, int, int);

extern float DAT_142c48d60;
extern __m128 DAT_143828470;

void* hkbnpPhysicsInterface_isCollisionEnabled(Object* apArg1, Object6* apArg2, int apArg3, int apArg4)
{
    StackObj68 tmp;
    StackObj30 tmp2;
    if (apArg1->m18 != 0 && apArg1->m18->m150->m5e8 != 0)
    {
        Object5* result = hknpSphereShape_createSphereShape(&DAT_143828470, DAT_142c48d60, apArg3, apArg4);
        tmp.m0 = 0xffff;
        tmp.m4 = 0;
        tmp.m8 = 0;
        hkString_memSet(&tmp, 0, 0x38);
        tmp.m30 = result;
        tmp.m4 = apArg3;
        tmp2.m0 = 0xffff;
        tmp2.m4 = 0;
        tmp2.m8 = 0;
        hkString_memSet(&tmp2, 0, 0x38);
        tmp2.m30 = result;
        tmp2.m4 = apArg4;
        unsigned char result4 = apArg1->m18->m150->m5e8->vf5(0, 0, &tmp, &tmp2);
        if (result != 0)
        {
            result->vf0(1);
        }
        apArg2->m0 = result4;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace f4m_1418d5ca0

// @f4 0x1418d5de0
// hkbnpPhysicsInterface::getGravity   hkbnpphysicsinterface.cpp:756
namespace f4m_1418d5df0 {
struct hknpThreadSafetyCheck { void acquireReadAccess(); void releaseReadAccess(); };
struct hknpWorld { char unk00[0x5b0]; __m128 m_gravity; char unk5c0[0xd0]; hknpThreadSafetyCheck m_check; };
struct hkVector4f { __m128 m_quad; };
class hkbnpPhysicsInterface
{
public:
    virtual void v0();
    char unk08[0x10];
    hknpWorld* m_world;
    virtual void hkbnpPhysicsInterface_getGravity(hkVector4f& gravityOut) const;
};
// src: PC_PDB_2019 0x1418d5df0
void hkbnpPhysicsInterface::hkbnpPhysicsInterface_getGravity(hkVector4f& gravityOut) const
{
    gravityOut.m_quad = _mm_setzero_ps();
    hknpWorld* w = m_world;
    if (w)
    {
        w->m_check.acquireReadAccess();
        w->m_check.releaseReadAccess();
        gravityOut.m_quad = w->m_gravity;
    }
}
}   // namespace f4m_1418d5df0

// @f4 0x1418d5e40
// hkbnpPhysicsInterface::step   hkbnpphysicsinterface.cpp:770
namespace f4m_1418d5e50 {
extern "C" void* imp_EnterCriticalSection;
extern "C" void* imp_LeaveCriticalSection;

struct Context_1418d5e50 {
    void* Section() { return reinterpret_cast<char*>(this) + 0x88; }
    uint8_t& Flag() { return *(reinterpret_cast<uint8_t*>(this) + 0xd9); }
};

struct Listener_1418d5e50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void prepare(Context_1418d5e50* context, int mode);
    virtual void unk30();
    virtual void release();
    virtual uint32_t getCount();
};

struct Self_1418d5e50 {
    void* Manager() { return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x18); }
    Context_1418d5e50* Context() { return *reinterpret_cast<Context_1418d5e50**>(reinterpret_cast<char*>(this) + 0x20); }
    Listener_1418d5e50* Listener() { return *reinterpret_cast<Listener_1418d5e50**>(reinterpret_cast<char*>(this) + 0x28); }
    void* Source() { return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x30); }
};

struct Params_1418d5e50 {
    float value;
    uint32_t unk04;
    void* source;
    union {
        uint64_t combined;
        struct { uint32_t count; uint32_t auxiliaryCount; };
        struct { volatile uint32_t vcount; volatile uint32_t vaux; };
    };
};

struct Result_1418d5e50 {
    uint64_t unk00;
};

void hknpWorld_stepCollide(void* manager, Params_1418d5e50* params, Context_1418d5e50* context, Result_1418d5e50* result);
void hknpWorld_stepSolve(void* manager, Result_1418d5e50* result, Context_1418d5e50* context);
void hkTaskQueue_close(Context_1418d5e50* context);

// src: PC_PDB_2019 0x1418d5e50
void hkbnpPhysicsInterface_step(Self_1418d5e50* self, float value)
{
    if (self->Manager() == 0)
        return;

    uint32_t cleanup;
    Context_1418d5e50* context = self->Context();
    if (context != 0 && self->Listener() != 0) {
        cleanup = 1;
        typedef void (__stdcall *LockFn)(void*);
        reinterpret_cast<LockFn>(imp_EnterCriticalSection)(context->Section());
        if (context->Flag() == 0)
            context->Flag() = static_cast<uint8_t>(cleanup);
        reinterpret_cast<LockFn>(imp_LeaveCriticalSection)(context->Section());
        self->Listener()->prepare(self->Context(), 2);
    } else {
        cleanup = 0;
    }

    Params_1418d5e50 params;
    params.value = value;
    params.combined = 0;
    params.source = self->Source();

    if (cleanup) {
        Listener_1418d5e50* listener = self->Listener();
        if (listener != 0) {
            uint32_t workers = listener->getCount();
            params.auxiliaryCount = 0;
            params.count = workers + 1;
        } else {
            params.vcount = 1;
            params.vaux = 0;
        }
    } else {
        params.count = 1;
    }

    Result_1418d5e50 result;
    hknpWorld_stepCollide(self->Manager(), &params, self->Context(), &result);
    hknpWorld_stepSolve(self->Manager(), &result, self->Context());

    if (cleanup) {
        hkTaskQueue_close(self->Context());
        self->Listener()->release();
    }
}
}   // namespace f4m_1418d5e50

// @f4 0x1418d5f80
// hkbnpPhysicsInterface::endFrame   hkbnpphysicsinterface.cpp:817
namespace f4m_1418d5f90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


extern int hkMonitorStream_m_instance;
void* hkbnpPhysicsInterface_cleanUpHandles(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbnpPhysicsInterface_endFrame(void* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtpEndFrame";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkbnpPhysicsInterface_cleanUpHandles(apArg1);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value4 = result->m8;
        result->m8->m0 = "Et";
        value4->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value4->m10;
    }
}
}   // namespace f4m_1418d5f90

// @f4 0x1418d6010
// hkbnpPhysicsInterface::getRigidBodyCenterOfMassImpl   hkbnpphysicsinterface.cpp:825
namespace f4m_1418d6020 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject {
    Id m_id;
};

class hknpBody {
public:
    enum Flag { IS_STATIC = 1, IS_DYNAMIC = 2 };

    void getCenterOfMassLocal(hkVector4f& centerOfMass) const
    {
        const hkSimdFloat32 x = m_transform.getColumn<0>().getComponent<3>();
        const hkSimdFloat32 y = m_transform.getColumn<1>().getComponent<3>();
        const hkSimdFloat32 z = m_transform.getColumn<2>().getComponent<3>();
        centerOfMass.set(x, y, z, z);
    }

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
               (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d6020
void hkbnpPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const
{
    comOut.setZero();
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && (!m_world || m_world->isBodyValid(bodyId)))
        m_world->getBody(bodyId).getCenterOfMassLocal(comOut);
}
}   // namespace f4m_1418d6020

// @f4 0x1418d6100
// hkbnpPhysicsInterface::setRigidBodyTransformImpl   hkbnpphysicsinterface.cpp:840
namespace f4m_1418d6110 {
namespace hknpActivationBehavior {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activationBehavior);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6110
void hkbnpPhysicsInterface::setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
        {
            hkTransformf t;
            transform.copyToTransformNoScale(t);
            m_world->setBodyTransform(bodyId, t, hknpActivationBehavior::ACTIVATE);
        }
    }
}
}   // namespace f4m_1418d6110

// @f4 0x1418d62e0
// hkbnpPhysicsInterface::getRigidBodyFutureTransformImpl   hkbnpphysicsinterface.cpp:882
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d62f0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

// src: PC_PDB_2019, body IDs and reference-counted handles
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject
{
    Id m_id; // src: reasoned name for the ID stored by the handle
};

// src: PC_PDB_2019, read-access methods
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned name for a scoped check of world read access
class hknpScopedReadAccess
{
public:
    explicit __forceinline hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    __forceinline ~hknpScopedReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019, body type used by the world
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    }; // src: reasoned names for the two motion types

    hkTransformf m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<0x4c, 4>::type m_remainingBodyState;
};

// src: PC_PDB_2019, body management and transform prediction
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        if (!bodyId.isValid())
            return false;

        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[static_cast<int>(bodyId.value())].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

    void predictBodyTransform(hknpBodyId bodyId, float timestep, hkTransformf& futureTransformOut) const;

    std::aligned_storage<0x10, 8>::type m_worldStateBeforeBodies;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 16>::type m_worldStateAfterBodies;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019, physics interface base
class hkbPhysicsInterface : public hkReferencedObject
{
protected:
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                 hkQsTransformf& futureTransformOut) const = 0;

    std::aligned_storage<8, 8>::type m_physicsInterfaceState;
};

// src: PC_PDB_2019 0x1418d62f0
class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
protected:
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                 hkQsTransformf& futureTransformOut) const;

    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d62f0
void hkbnpPhysicsInterface::getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                           hkQsTransformf& futureTransformOut) const
{
    futureTransformOut.setIdentity();

    hknpWorld* world = m_world;
    if (!world)
        return;

    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world->isBodyValid(bodyId))
    {
        hkTransformf futureTransform;
        m_world->predictBodyTransform(bodyId, timestep, futureTransform);
        futureTransformOut.setFromTransformNoScale(futureTransform);
    }
}
}   // namespace f4m_1418d62f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d63d0
// hkbnpPhysicsInterface::getRigidBodyLocalFrameImpl   hkbnpphysicsinterface.cpp:905
namespace f4m_1418d63e0 {
struct Object;
struct Object2;

struct Object
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object2* vf26(void*, void*, int);
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbnpPhysicsInterface_getRigidBodyLocalFrameImpl(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    return (apArg1->vf26(&tmp, apArg2, 0x1404))->m0;
}
}   // namespace f4m_1418d63e0

// @f4 0x1418d6400
// hkbnpPhysicsInterface::setRigidBodyAngularVelocityImpl   hkbnpphysicsinterface.cpp:910
namespace f4m_1418d6410 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6410
void hkbnpPhysicsInterface::setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyAngularVelocity(bodyId, angularVelocity);
    }
}
}   // namespace f4m_1418d6410

// @f4 0x1418d64b0
// hkbnpPhysicsInterface::getRigidBodyAngularVelocityImpl   hkbnpphysicsinterface.cpp:929
namespace f4m_1418d64c0 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocityOut) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d64c0
void hkbnpPhysicsInterface::getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const
{
    angularVelocityOut.setZero();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->getBodyAngularVelocity(bodyId, angularVelocityOut);
    }
}
}   // namespace f4m_1418d64c0

// @f4 0x1418d6560
// hkbnpPhysicsInterface::setRigidBodyLinearVelocityImpl   hkbnpphysicsinterface.cpp:950
namespace f4m_1418d6570 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6570
void hkbnpPhysicsInterface::setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyLinearVelocity(bodyId, linearVelocity);
    }
}
}   // namespace f4m_1418d6570

// @f4 0x1418d6610
// hkbnpPhysicsInterface::getRigidBodyLinearVelocityImpl   hkbnpphysicsinterface.cpp:970
namespace f4m_1418d6620 {
class hkReferencedObject;

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint64 unk00;
};

struct hknpBody_1418d6620 {
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint8 m_flags;
    hkUint8 unk41, unk42, unk43;
    hkUint32 unk44;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
};

class hknpWorld {
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    hkUint64 unk00, unk08, unk10, unk18;
    hknpBody_1418d6620* m_bodies;
    int m_bodiesSize;
    int m_bodiesCapacityAndFlags;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hkUint64 unk170;
    hkUint64 unk178;
    hkUint64 unk180;
    hkUint64 unk188;
    hkUint64 unk190;
    hkUint64 unk198;
    hkUint64 unk1a0;
    hkUint64 unk1a8;
    hkUint64 unk1b0;
    hkUint64 unk1b8;
    hkUint64 unk1c0;
    hkUint64 unk1c8;
    hkUint64 unk1d0;
    hkUint64 unk1d8;
    hkUint64 unk1e0;
    hkUint64 unk1e8;
    hkUint64 unk1f0;
    hkUint64 unk1f8;
    hkUint64 unk200;
    hkUint64 unk208;
    hkUint64 unk210;
    hkUint64 unk218;
    hkUint64 unk220;
    hkUint64 unk228;
    hkUint64 unk230;
    hkUint64 unk238;
    hkUint64 unk240;
    hkUint64 unk248;
    hkUint64 unk250;
    hkUint64 unk258;
    hkUint64 unk260;
    hkUint64 unk268;
    hkUint64 unk270;
    hkUint64 unk278;
    hkUint64 unk280;
    hkUint64 unk288;
    hkUint64 unk290;
    hkUint64 unk298;
    hkUint64 unk2a0;
    hkUint64 unk2a8;
    hkUint64 unk2b0;
    hkUint64 unk2b8;
    hkUint64 unk2c0;
    hkUint64 unk2c8;
    hkUint64 unk2d0;
    hkUint64 unk2d8;
    hkUint64 unk2e0;
    hkUint64 unk2e8;
    hkUint64 unk2f0;
    hkUint64 unk2f8;
    hkUint64 unk300;
    hkUint64 unk308;
    hkUint64 unk310;
    hkUint64 unk318;
    hkUint64 unk320;
    hkUint64 unk328;
    hkUint64 unk330;
    hkUint64 unk338;
    hkUint64 unk340;
    hkUint64 unk348;
    hkUint64 unk350;
    hkUint64 unk358;
    hkUint64 unk360;
    hkUint64 unk368;
    hkUint64 unk370;
    hkUint64 unk378;
    hkUint64 unk380;
    hkUint64 unk388;
    hkUint64 unk390;
    hkUint64 unk398;
    hkUint64 unk3a0;
    hkUint64 unk3a8;
    hkUint64 unk3b0;
    hkUint64 unk3b8;
    hkUint64 unk3c0;
    hkUint64 unk3c8;
    hkUint64 unk3d0;
    hkUint64 unk3d8;
    hkUint64 unk3e0;
    hkUint64 unk3e8;
    hkUint64 unk3f0;
    hkUint64 unk3f8;
    hkUint64 unk400;
    hkUint64 unk408;
    hkUint64 unk410;
    hkUint64 unk418;
    hkUint64 unk420;
    hkUint64 unk428;
    hkUint64 unk430;
    hkUint64 unk438;
    hkUint64 unk440;
    hkUint64 unk448;
    hkUint64 unk450;
    hkUint64 unk458;
    hkUint64 unk460;
    hkUint64 unk468;
    hkUint64 unk470;
    hkUint64 unk478;
    hkUint64 unk480;
    hkUint64 unk488;
    hkUint64 unk490;
    hkUint64 unk498;
    hkUint64 unk4a0;
    hkUint64 unk4a8;
    hkUint64 unk4b0;
    hkUint64 unk4b8;
    hkUint64 unk4c0;
    hkUint64 unk4c8;
    hkUint64 unk4d0;
    hkUint64 unk4d8;
    hkUint64 unk4e0;
    hkUint64 unk4e8;
    hkUint64 unk4f0;
    hkUint64 unk4f8;
    hkUint64 unk500;
    hkUint64 unk508;
    hkUint64 unk510;
    hkUint64 unk518;
    hkUint64 unk520;
    hkUint64 unk528;
    hkUint64 unk530;
    hkUint64 unk538;
    hkUint64 unk540;
    hkUint64 unk548;
    hkUint64 unk550;
    hkUint64 unk558;
    hkUint64 unk560;
    hkUint64 unk568;
    hkUint64 unk570;
    hkUint64 unk578;
    hkUint64 unk580;
    hkUint64 unk588;
    hkUint64 unk590;
    hkUint64 unk598;
    hkUint64 unk5a0;
    hkUint64 unk5a8;
    hkUint64 unk5b0;
    hkUint64 unk5b8;
    hkUint64 unk5c0;
    hkUint64 unk5c8;
    hkUint64 unk5d0;
    hkUint64 unk5d8;
    hkUint64 unk5e0;
    hkUint64 unk5e8;
    hkUint64 unk5f0;
    hkUint64 unk5f8;
    hkUint64 unk600;
    hkUint64 unk608;
    hkUint64 unk610;
    hkUint64 unk618;
    hkUint64 unk620;
    hkUint64 unk628;
    hkUint64 unk630;
    hkUint64 unk638;
    hkUint64 unk640;
    hkUint64 unk648;
    hkUint64 unk650;
    hkUint64 unk658;
    hkUint64 unk660;
    hkUint64 unk668;
    hkUint64 unk670;
    hkUint64 unk678;
    hkUint64 unk680;
    hkUint64 unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hkbnpRigidBodyHandle_1418d6620 {
    hkUint64 unk00, unk08;
    int m_bodyIndex;
};

class hkbnpPhysicsInterface {
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const;
    hkUint64 unk08, unk10;
    hknpWorld* m_world;
};

struct ReadLockRef_1418d6620 { hknpThreadSafetyCheck* p; };
// src: PC_PDB_2019 0x1418d6620
void hkbnpPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.setZero();
    hknpWorld* world = m_world;
    if (world) {
        hknpBodyId id = { (hkUint32)reinterpret_cast<hkbnpRigidBodyHandle_1418d6620*>(handle)->m_bodyIndex };
        int bodyIndex = (int)id.m_serialAndIndex;
        if (bodyIndex != 0x7fffffff) {
            ReadLockRef_1418d6620 lock = { &world->m_threadSafetyCheck };
            lock.p->acquireReadAccess();
            int valid;
            if ((hkUint32)bodyIndex < (hkUint32)(world->m_bodiesCapacityAndFlags & 0x3fffffff) && (world->m_bodies[bodyIndex].m_flags & 3))
                valid = 1;
            else
                valid = 0;
            lock.p->releaseReadAccess();
            if (valid) {
                linearVelocityOut = m_world->getBodyLinearVelocity(id);
            }
        }
    }
}
}   // namespace f4m_1418d6620

// @f4 0x1418d66d0
// hkbnpPhysicsInterface::getRigidBodyTypeImpl   hkbnpphysicsinterface.cpp:991
namespace f4m_1418d66e0 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};


namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}

class hkaRaycastInterface { public: virtual ~hkaRaycastInterface(); };
class hkbSpatialQueryInterface : public hkaRaycastInterface {};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

template <class ID>
struct hkbnpRefCountedId : public hkReferencedObject { ID m_id; };

extern "C" int hkString_memCmp(const void*, const void*, int);

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d66e0
hkbRigidBodySetup::Type hkbnpPhysicsInterface::getRigidBodyTypeImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && isBodyValid(bodyId)) {
        const hknpMotionId motionId = m_world->getBody(bodyId).m_motionId;
        if (motionId.m_value == 0)
            return hkbRigidBodySetup::FIXED;
        const hknpMotion& motion = m_world->getMotion(motionId);
        const hkUint16 zeroInertia[4] = { 0, 0, 0, 0 };
        return hkString_memCmp(motion.m_inverseInertia, zeroInertia, 8) != 0 ? hkbRigidBodySetup::DYNAMIC : hkbRigidBodySetup::KEYFRAMED;
    }
    return hkbRigidBodySetup::INVALID;
}
}   // namespace f4m_1418d66e0

// @f4 0x1418d6ce0
// hkbnpPhysicsInterface::getRigidBodyCollisionFilterInfoImpl   hkbnpphysicsinterface.cpp:1129
namespace f4m_1418d6cf0 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;          // 0x00
    hkUint32 m_flags;                  // 0x40
    hkUint32 m_collisionFilterInfo;    // 0x44
    hkUint8 m_rest[0x48];              // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual hkUint32 getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6cf0
hkUint32 hkbnpPhysicsInterface::getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
    if (bodyId.isValid() && isBodyValid(bodyId))
        return m_world->getBody(bodyId).m_collisionFilterInfo;
    return 0;
}
}   // namespace f4m_1418d6cf0

// @f4 0x1418d6da0
// hkbnpPhysicsInterface::setRigidBodyCollisionFilterInfoImpl   hkbnpphysicsinterface.cpp:1141
namespace f4m_1418d6db0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char data[8];
};

struct ReadAccess_1418d6db0
{
    ReadAccess_1418d6db0(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess_1418d6db0() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
    uint32_t pad0c;
    hknpBodyId m_id;            // 0x10
};

class hknpBody
{
public:
    char pad00[0x40];
    uint32_t m_flags;           // 0x40
    char pad44[0x90 - 0x44];
};

class hknpWorld
{
public:
    int isBodyValid(hknpBodyId id) const
    {
        return (uint32_t)id.m_serialAndIndex < (m_bodyCapacityAndFlags & 0x3FFFFFFF)
            && (m_bodies[id.m_serialAndIndex].m_flags & 3) != 0;
    }
    enum RebuildCachesMode { REBUILD_NARROW_PHASE, REBUILD_BROAD_PHASE };
    void setBodyCollisionFilterInfo(hknpBodyId id, uint32_t filterInfo, RebuildCachesMode rebuildMode);

    char pad00[0x20];
    hknpBody* m_bodies;                 // 0x20
    char pad28[4];
    uint32_t m_bodyCapacityAndFlags;    // 0x2c
    char pad30[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class hkRefPtr_hknpWorld
{
public:
    hknpWorld* m_pntr;
};

class hkbPhysicsInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();

protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const = 0;
    char pad08[0x18 - 0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hknpWorld* m_world;     // 0x18
protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const;
};

// src: PC_PDB_2019 0x1418d6db0
void hkbnpPhysicsInterface::setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const
{
    hknpWorld* world = m_world;
    if (world)
    {
        hknpBodyId id = handle->m_id;
        if (id.m_serialAndIndex != 0x7FFFFFFF)
        {
            int valid;
            {
                ReadAccess_1418d6db0 access(world->m_threadSafetyCheck);
                valid = world->isBodyValid(id);
            }
            if (valid)
                m_world->setBodyCollisionFilterInfo(id, info, hknpWorld::REBUILD_NARROW_PHASE);
        }
    }
}
}   // namespace f4m_1418d6db0

// @f4 0x1418d78c0
// hkbnpPhysicsInterface::removeConstraintImpl   hkbnpphysicsinterface.cpp:1389
namespace f4m_1418d78d0 {
struct Element_1418d78d0
{
    uint32_t index;   
    uint32_t unk04;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
};

struct Manager_1418d78d0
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
    Element_1418d78d0* elements; 
    uint32_t count;    
};

struct Request_1418d78d0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t index;   
};

struct Source_1418d78d0
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    Manager_1418d78d0* manager; 
};

void hknpWorld_destroyConstraints(Manager_1418d78d0* manager, uint32_t* index, int flag);

void hkbnpPhysicsInterface_removeConstraintImpl(Source_1418d78d0* source, const Request_1418d78d0* request)
{
    Manager_1418d78d0* manager = source->manager;
    if (manager == 0)
        return;

    uint32_t index = request->index;
    if (index == 0x7fffffff)
        return;

    if (index >= manager->count)
        return;

    if (manager->elements[index].index == 0x7fffffff)
        return;

    hknpWorld_destroyConstraints(manager, &index, 1);
}
}   // namespace f4m_1418d78d0

// @f4 0x1418d7920
// hkbnpPhysicsInterface::lock   hkbnpphysicsinterface.cpp:1448
namespace f4m_1418d7930 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbnpPhysicsInterface
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x28];
    CRITICAL_SECTION* m_criticalSection;
};

void hkbnpPhysicsInterface_lock(hkbnpPhysicsInterface* const object)
{
    if (object->unknown008 != 0)
        EnterCriticalSection(object->m_criticalSection);
}
}   // namespace f4m_1418d7930

// @f4 0x1418d7940
// hkbnpPhysicsInterface::unlock   hkbnpphysicsinterface.cpp:1457
namespace f4m_1418d7950 {
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkbnpPhysicsInterface_unlock(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 8) == 0) {
    return;
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x38)));
  return;
}
}   // namespace f4m_1418d7950

// @f4 0x1418d7960
// hkbnpPhysicsInterface::addEntity   hkbnpphysicsinterface.cpp:1470
namespace f4m_1418d7970 {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        START_DEACTIVATED = 0,
        ADD_ACTIVE = 1,
    };
    enum AdditionFlagsEnum {
        ADDITION_FLAGS_NONE = 0,
    };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* bodyIds, int numIds, AdditionMode additionMode, AdditionFlags additionFlags);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void addEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7970
void hkbnpPhysicsInterface::addEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->addBodies(&bodyId, 1, hknpWorld::ADD_ACTIVE, hknpWorld::AdditionFlags(hknpWorld::ADDITION_FLAGS_NONE));
    }
}
}   // namespace f4m_1418d7970

// @f4 0x1418d7a20
// hkbnpPhysicsInterface::removeEntity   hkbnpphysicsinterface.cpp:1489
namespace f4m_1418d7a30 {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void removeBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void removeEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7a30
void hkbnpPhysicsInterface::removeEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->removeBodies(&bodyId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace f4m_1418d7a30

// @f4 0x1418d7ae0
// hkbnpPhysicsInterface::destroyEntity   hkbnpphysicsinterface.cpp:1508
namespace f4m_1418d7af0 {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void destroyBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void destroyEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7af0
void hkbnpPhysicsInterface::destroyEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->destroyBodies(&bodyId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace f4m_1418d7af0

// @f4 0x1418d7f00
// hkbnpPhysicsInterface::cleanUpHandles   hkbnpphysicsinterface.cpp:366
namespace f4m_1418d7f10 {
class hknpBodyId;
class hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class T> class hkbnpRefCountedId : public hkReferencedObject {};

class hkbnpPhysicsInterface {
  char physicsState[0x50];
  typedef hkbnpRefCountedId<hknpBodyId> RbHandle;
  typedef hkbnpRefCountedId<hknpConstraintId> ConstraintHandle;
  hkArray<RbHandle *> m_newRbHandles;
  hkArray<ConstraintHandle *> m_newConstraintHandles;
  hkArray<RbHandle *> m_referencedRbHandles;
  hkArray<ConstraintHandle *> m_referencedConstraintHandles;

protected:
  void cleanUpHandles();
};

namespace {
template <class T>
__forceinline void cleanUpHandlesInternal(hkArray<T *> &referencedHandles,
                                          hkArray<T *> &newHandles) {
  for (int i = 0; i < newHandles.getSize(); ++i) {
    if (newHandles[i]->getReferenceCount() > 1) {
      newHandles[i]->addReference();
      referencedHandles.pushBack(newHandles[i]);
    }
  }
  hkReferencedObject::removeReferences(newHandles.begin(),
                                       newHandles.getSize());
  newHandles.clear();
  for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
    if (referencedHandles[i]->getReferenceCount() <= 1) {
      referencedHandles[i]->removeReference();
      referencedHandles.removeAt(i);
    }
  }
}
} // namespace

// src: PC_PDB_2019 0x1418d7f10
void hkbnpPhysicsInterface::cleanUpHandles() {
  hkReferencedObject::lockAll();
  cleanUpHandlesInternal(m_referencedRbHandles, m_newRbHandles);
  cleanUpHandlesInternal(m_referencedConstraintHandles, m_newConstraintHandles);
  hkReferencedObject::unlockAll();
}
}   // namespace f4m_1418d7f10

// @f4 0x1418d8180
// hkbnpPhysicsInterface::hkbnpPhysicsInterface   hkbnpphysicsinterface.cpp:197
namespace f4m_1418d8190 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hknpWorld;
class hkTaskQueue;
class hkThreadPool;
class hkBlockStreamAllocator;
class hkCriticalSection;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    hkRefPtr() : m_pntr(nullptr) {}
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkMultiThreadCheck {
    uint32_t m_threadId;
    int32_t m_stackTraceId;
    uint16_t m_markCount;
    uint16_t m_markBitStack;

    hkMultiThreadCheck() : m_threadId(0xFFFFFFF1u), m_markCount(0x8000u) {}
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;

    hkReferencedObject(hkFinishLoadedObjectFlag) {}
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    hkbPhysicsInterface(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<void*> m_newRbHandles;
    hkArray<void*> m_newConstraintHandles;
    hkArray<void*> m_referencedRbHandles;
    hkArray<void*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

    hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x1418d8190
hkbnpPhysicsInterface::hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag)
    : hkbPhysicsInterface(flag) {}
}   // namespace f4m_1418d8190

// @f4 0x1418d8220
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::Slot::Slot<hkbnpPhysicsInterface>   hksignalslots.hxx:23
namespace f4m_1418d8230 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dc48b8[];

Object* hkSignal2_Slot_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142dc48b8;
    return apArg1;
}
}   // namespace f4m_1418d8230

// @f4 0x1418d8260
// hkSignal2<hknpWorld *,hknpBodyId>::Slot::Slot<hkbnpPhysicsInterface>   hksignalslots.hxx:23
namespace f4m_1418d8270 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142cbe5e8[];

Object* hkSignal2_Slot_ctor_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142cbe5e8;
    return apArg1;
}
}   // namespace f4m_1418d8270

// @f4 0x1418d82a0
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::Slot::Slot<hkbnpPhysicsInterface>   hksignalslots.hxx:23
namespace f4m_1418d82b0 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1c80[];

Object* hkSignal3_Slot_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142dd1c80;
    return apArg1;
}
}   // namespace f4m_1418d82b0

// @f4 0x1418d82e0
// `anonymous namespace'::cleanUpHandlesInternal<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > >   hkbnpphysicsinterface.cpp:131
namespace f4m_1418d82f0 {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct HeapAllocator
{
    static hkMemoryAllocator& get(void*) { return hkContainerHeapAllocator_s_alloc; }
};

void cleanUpHandlesInternal_f(hkArray<Handle*, HeapAllocator>& referencedHandles, hkArray<Handle*, HeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace f4m_1418d82f0

// @f4 0x1418d8430
// `anonymous namespace'::cleanUpHandlesInternal<hkbnpRefCountedId<hknpBodyId> >   hkbnpphysicsinterface.cpp:131
namespace f4m_1418d8440 {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

// src: PC_PDB_2019 0x1418d8440
void cleanUpHandlesInternal_2(hkArray<Handle*, hkContainerHeapAllocator>& referencedHandles, hkArray<Handle*, hkContainerHeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace f4m_1418d8440

// @f4 0x1418d87e0
// hknpBodyManager::getProperty<hkLocalFrame *>   hknpbodymanager.inl:276
namespace f4m_1418d87f0 {
// src: PC_PDB_2019 0x1418d87f0
class hkLocalFrame;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkLocalFrame** hknpBodyManager_getProperty(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = hkMapBase_getWithDefault((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkLocalFrame**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace f4m_1418d87f0

// @f4 0x1418d8840
// hknpBodyManager::getProperty<hkSimplePropertyValue>   hknpbodymanager.inl:276
namespace f4m_1418d8850 {
// src: PC_PDB_2019 0x1418d8850
class hkSimplePropertyValue;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkSimplePropertyValue** hknpBodyManager_getProperty_2(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = hkMapBase_getWithDefault((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkSimplePropertyValue**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace f4m_1418d8850

// @f4 0x1418d88a0
// hknpBodyManager::getProperty<`anonymous namespace'::hkbnpStoredMotionInfo>   hknpbodymanager.inl:276
namespace f4m_1418d88b0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hkbnpStoredMotionInfo
{
    uint8_t data[12];
};

struct PropertyBuffer_1418d88b0
{
    uint8_t pad00[8];
    uint32_t* bits;
    uint8_t pad10[8];
    uint32_t count;
    uint8_t pad1c[4];
    hkbnpStoredMotionInfo* elements;
};

struct hkMapBase_1418d88b0;

extern "C" PropertyBuffer_1418d88b0* hkMapBase_getWithDefault(const hkMapBase_1418d88b0* map, uint16_t key, PropertyBuffer_1418d88b0* defaultValue);

class hknpBodyManager
{
public:
    template <typename T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;
};

// src: PC_PDB_2019 0x1418d88b0
template <typename T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropertyBuffer_1418d88b0* buffer = hkMapBase_getWithDefault((const hkMapBase_1418d88b0*)((uint8_t*)this + 0x48), key, 0);
    if (buffer != 0)
    {
        uint32_t index = bodyId.value;
        if (buffer->count > index)
        {
            uint32_t word = buffer->bits[(int64_t)(int32_t)index >> 5];
            if ((word >> (index & 31)) & 1)
                return &buffer->elements[index];
        }
    }
    return 0;
}

template hkbnpStoredMotionInfo* hknpBodyManager::getProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, unsigned short key) const;
}   // namespace f4m_1418d88b0

// @f4 0x1418d8900
// hknpWorldSignals::BodyCreatedSignal::implicitSubscribe<hkbnpPhysicsInterface>   hknpworldsignals.h:49
namespace f4m_1418d8910 {
struct Functor_1418d8910
{
    void (*unk00)();             
    uint32_t unk08;              
};

void hkbnpPhysicsInterface_onBodyCreatedSignal();
void hkSignal3_subscribe(void* arg1, void* arg2, Functor_1418d8910 functor, void* arg3);

void hknpWorldSignals_BodyCreatedSignal_implicitSubscribe(void* arg1, void* arg2, void* arg3)
{
    Functor_1418d8910 functor;
    functor.unk08 = 0;
    functor.unk00 = hkbnpPhysicsInterface_onBodyCreatedSignal;
    hkSignal3_subscribe(arg1, arg2, functor, arg3);
}
}   // namespace f4m_1418d8910

// @f4 0x1418d8940
// hknpWorldSignals::BodyDestroyedSignal::implicitSubscribe<hkbnpPhysicsInterface>   hknpworldsignals.h:61
namespace f4m_1418d8950 {
extern uint8_t hkbnpPhysicsInterface_onBodyDestroyedSignal_2;

struct Context_1418d8950 {
    void* data;          
    uint32_t count;      
};

void hkSignal2_subscribe(void* arg1, void* arg2, Context_1418d8950 context, void* arg3);

void hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe(void* arg1, void* arg2, void* arg3)
{
    Context_1418d8950 context;
    context.count = 0;
    context.data = &hkbnpPhysicsInterface_onBodyDestroyedSignal_2;
    hkSignal2_subscribe(arg1, arg2, context, arg3);
}
}   // namespace f4m_1418d8950

// @f4 0x1418d8980
// hknpWorldSignals::ConstraintDestroyedSignal::implicitSubscribe<hkbnpPhysicsInterface>   hknpworldsignals.h:121
namespace f4m_1418d8990 {
struct ArgStruct_1418d8990 {
    void* unk00;       
    uint32_t unk08;    
    uint32_t unk0c;    
};

extern uint8_t hkbnpPhysicsInterface_onConstraintDestroyedSignal_2;

extern void hkSignal2_subscribe_2(void* first, void* second, ArgStruct_1418d8990 third, void* fourth);

void hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe(void* first, void* second, void* third)
{
    ArgStruct_1418d8990 arg;
    arg.unk08 = 0;
    arg.unk00 = &hkbnpPhysicsInterface_onConstraintDestroyedSignal_2;
    hkSignal2_subscribe_2(first, second, arg, third);
}
}   // namespace f4m_1418d8990

// @f4 0x1418d89c0
// hkSerializeUtil::loadObject<hkLocalFrame>   hkserializeutil.inl:11
namespace f4m_1418d89d0 {
struct StreamReader_1418d89d0;
struct ErrorDetails_1418d89d0;
struct Class_1418d89d0;
struct LocalFrame_1418d89d0;

struct LoadOptions_1418d89d0 {
    uint32_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
};

struct ObjectResource_1418d89d0;

struct ResourceVTable_1418d89d0 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    void (*unk18)(ObjectResource_1418d89d0* resource); 
    void* unk20;                
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    LocalFrame_1418d89d0* (*unk48)(ObjectResource_1418d89d0* resource, const char* name, void* context); 
};

struct RefCount_1418d89d0 {
    uint16_t count;             
    uint16_t flags;             
};

struct ObjectResource_1418d89d0 {
    ResourceVTable_1418d89d0* vtable; 
    RefCount_1418d89d0 refCount;      
};

struct GlobalObject_1418d89d0;

struct GlobalVTable_1418d89d0 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    void* unk18;                
    void* (*unk20)(GlobalObject_1418d89d0* global); 
};

struct GlobalObject_1418d89d0 {
    GlobalVTable_1418d89d0* vtable; 
};

extern GlobalObject_1418d89d0* hkSingleton_s_instance;

ObjectResource_1418d89d0* hkSerializeUtil_loadOnHeap(StreamReader_1418d89d0* reader, ErrorDetails_1418d89d0* errorOut, LoadOptions_1418d89d0 options);
Class_1418d89d0 const& hkLocalFrame_staticClass();
char const* hkClass_getName(Class_1418d89d0 const* cls);

// src: PC_PDB_2019 0x1418d89d0
LocalFrame_1418d89d0* hkSerializeUtil_loadObject(StreamReader_1418d89d0* reader, ErrorDetails_1418d89d0* errorOut)
{
    LocalFrame_1418d89d0* object = 0;
    LoadOptions_1418d89d0 options;
    options.unk00 = 0;
    options.unk08 = 0;
    options.unk10 = 0;

    ObjectResource_1418d89d0* resource = hkSerializeUtil_loadOnHeap(reader, errorOut, options);
    if (resource != 0) {
        GlobalObject_1418d89d0* global = hkSingleton_s_instance;
        void* context = global->vtable->unk20(global);
        ResourceVTable_1418d89d0* vtable = resource->vtable;
        char const* name = hkClass_getName(&hkLocalFrame_staticClass());
        object = vtable->unk48(resource, name, context);

        if (resource->refCount.flags != 0) {
            uint32_t oldCount;
            uint32_t newCount;
            do {
                oldCount = *(uint32_t*)&resource->refCount;
                newCount = (oldCount & 0xffff0000u) | ((oldCount - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange((long*)&resource->refCount, (long)newCount, (long)oldCount) != (long)oldCount);

            if ((uint16_t)newCount == 0)
                resource->vtable->unk18(resource);
        }
    }
    return object;
}
}   // namespace f4m_1418d89d0

// @f4 0x1418d8b10
// hknpWorld::setBodyProperty<hkSimplePropertyValue>   hknpworld.inl:431
namespace f4m_1418d8b20 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_1418d8b20

// @f4 0x1418d8b80
// hknpWorld::setBodyProperty<`anonymous namespace'::hkbnpStoredMotionInfo>   hknpworld.inl:431
namespace f4m_1418d8b90 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty_2(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty_2(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty_2(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty_2(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_1418d8b90

// @f4 0x1418d8bf0
// hknpBodyManager::setProperty<hkLocalFrame *>   hknpbodymanager.inl:244
namespace f4m_1418d8c00 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8c00
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkLocalFrame*>(hknpBodyId id, hkUint16 key, hkLocalFrame* const& value);
}   // namespace f4m_1418d8c00

// @f4 0x1418d8cd0
// hknpBodyManager::setProperty<hkSimplePropertyValue>   hknpbodymanager.inl:244
namespace f4m_1418d8ce0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8ce0
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkSimplePropertyValue>(hknpBodyId id, hkUint16 key, const hkSimplePropertyValue& value);
}   // namespace f4m_1418d8ce0

// @f4 0x1418d8db0
// hknpBodyManager::setProperty<`anonymous namespace'::hkbnpStoredMotionInfo>   hknpbodymanager.inl:244
namespace f4m_1418d8dc0 {
// src: PC_PDB_2019 0x1418d8dc0
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hknpBodyManager;
#pragma pack(push, 2)
struct hkbnpStoredMotionInfo {
    unsigned char a;
    unsigned char pad;
    unsigned short b, c, d, e, f;
};
#pragma pack(pop)
template<class K> struct hkMapOperations {};
template<class K, class V, class Ops> class hkMapBase {
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& a, K key, V v);
};

struct hknpBodyId { unsigned int m_value; };
class hknpBodyManager {
public:
    struct PropertyBuffer {
        static PropertyBuffer* construct(int elemSize, int capacity, const PropertyBuffer* old);
        static void destruct(PropertyBuffer* p);
        char pad0[8];
        unsigned int* bitmap;
        char pad1[8];
        unsigned int count;
        char pad2[4];
        hkbnpStoredMotionInfo* data;
    };
    char pad0[0x1c];
    unsigned int bodiesCap;
    char pad1[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;
};
typedef hknpBodyManager::PropertyBuffer PropertyBuffer;

void hknpBodyManager_setProperty_2(hknpBodyManager* self, hknpBodyId bodyId, unsigned short key, const hkbnpStoredMotionInfo* value)
{
    PropertyBuffer* pb = self->propertyMap.getWithDefault(key, 0);
    if (!pb) {
        pb = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, 0);
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    } else if (bodyId.m_value >= pb->count) {
        PropertyBuffer* n = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, pb);
        PropertyBuffer::destruct(pb);
        pb = n;
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    }
    int id = (int)bodyId.m_value;
    pb->bitmap[id >> 5] |= 1u << (id & 31);
    hkbnpStoredMotionInfo* dst = &pb->data[bodyId.m_value];
    dst->a = value->a;
    dst->b = value->b;
    dst->c = value->c;
    dst->d = value->d;
    dst->e = value->e;
    dst->f = value->f;
}
}   // namespace f4m_1418d8dc0

// @f4 0x1418d8ec0
// hkObjectResource::stealContents<hkLocalFrame>   hkobjectresource.h:43
namespace f4m_1418d8ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

extern Object* hkSingleton_s_instance;
void* hkClass_getName(void*);
void* hkLocalFrame_staticClass();

void hkObjectResource_stealContents(Object2* apArg1)
{
    void* result = hkSingleton_s_instance->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = hkLocalFrame_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m48)(apArg1, result3, result);
}
}   // namespace f4m_1418d8ed0

// @f4 0x1418d8f20
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::subscribe<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_1418d8f30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1ce0[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal3_subscribe(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142dd1ce0);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1418d8f30

// @f4 0x1418d8fb0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,214748   hksignalslots.hxx:97
namespace f4m_1418d8fc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1cc0[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_2(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142dd1cc0);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1418d8fc0

// @f4 0x1418d9040
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_1418d9050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1ca0[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142dd1ca0);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1418d9050

// @f4 0x1418d92d0
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >   hknpgroupcollisionfilter.inl:13
namespace f4m_1418d92e0 {
extern uint8_t DAT_142dd1a78;

uint8_t * hknpGroupCollisionFilterBase_ctor(uint8_t *self)
{
    int64_t v1;
    uint8_t *v2;

    *(uint32_t *)(self + 8) = 0xffff0001;
    self[0x10] = (uint8_t)0x0;
    *(uint32_t *)(self + 0x20) = 0;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142dd1a78);
    v2 = self + 0x24;
    for (v1 = 0x20; v1 != 0; v1 = v1 + -1) {
        *(uint32_t *)v2 = 0xffffffff;
        v2 = v2 + 4;
    }
    return self;
}
}   // namespace f4m_1418d92e0

// @f4 0x1418d93a0
// hknpCharacterProxyCinfo::hknpCharacterProxyCinfo
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418d93b0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
class hknpWorld;

// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// The settings a character proxy is made from.  src: PC_PDB_2019 (class name, field names and types of 0x1418d93b0)
class hknpCharacterProxyCinfo : public hkReferencedObject {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x1418d93b0
    hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo& other);

    hkVector4f m_position;                    // +10
    hkQuaternionf m_orientation;              // +20
    hkVector4f m_velocity;                    // +30
    float m_dynamicFriction;                  // +40
    float m_staticFriction;                   // +44
    float m_keepContactTolerance;             // +48
    hkVector4f m_up;                          // +50
    const hknpShape* m_shape;                 // +60
    unsigned __int64 m_userData;              // +68
    hknpWorld* m_world;                       // +70
    unsigned int m_collisionFilterInfo;       // +78
    float m_keepDistance;                     // +7C
    float m_contactAngleSensitivity;          // +80
    unsigned int m_userPlanes;                // +84
    float m_maxCharacterSpeedForSolver;       // +88
    float m_characterStrength;                // +8C
    float m_characterMass;                    // +90
    float m_maxSlope;                         // +94
    float m_penetrationRecoverySpeed;         // +98
    int m_maxCastIterations;                  // +9C
    hkBool m_refreshManifoldInCheckSupport;   // +A0
    hkBool m_presenceInWorld;                 // +A1
};

// src: PC_PDB_2019 0x1418d93b0
hknpCharacterProxyCinfo::hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo& other) :
    hkReferencedObject(other), m_position(other.m_position), m_orientation(other.m_orientation),
    m_velocity(other.m_velocity), m_dynamicFriction(other.m_dynamicFriction), m_staticFriction(other.m_staticFriction),
    m_keepContactTolerance(other.m_keepContactTolerance), m_up(other.m_up), m_shape(other.m_shape),
    m_userData(other.m_userData), m_world(other.m_world), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_keepDistance(other.m_keepDistance), m_contactAngleSensitivity(other.m_contactAngleSensitivity),
    m_userPlanes(other.m_userPlanes), m_maxCharacterSpeedForSolver(other.m_maxCharacterSpeedForSolver),
    m_characterStrength(other.m_characterStrength), m_characterMass(other.m_characterMass), m_maxSlope(other.m_maxSlope),
    m_penetrationRecoverySpeed(other.m_penetrationRecoverySpeed), m_maxCastIterations(other.m_maxCastIterations),
    m_refreshManifoldInCheckSupport(other.m_refreshManifoldInCheckSupport), m_presenceInWorld(other.m_presenceInWorld)
{
}
}   // namespace f4m_1418d93b0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418d9490
// hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo
namespace f4m_1418d94a0 {
struct Cinfo_1418d94a0 {
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    uint32_t unk10;            
    uint32_t unk14;            
    uint64_t unk18;            
    uint64_t unk20;            
    uint64_t unk28;            
    uint8_t unk30[0x10];       
    uint8_t unk40[0x10];       
    uint32_t unk50;            
    uint32_t unk54;            
    uint32_t unk58;            
    uint32_t unk5c;            
    uint32_t unk60;            
    uint8_t unk64;             
    uint8_t unk65;             
    uint8_t unk66[0xa];        
    uint8_t unk70[0x10];       
    uint32_t unk80;            
    uint32_t unk84;            
    uint32_t unk88;            
    uint32_t unk8c;            
    uint32_t unk90;            
};

extern void* DAT_142dd1b40;

Cinfo_1418d94a0* hknpCharacterRigidBodyCinfo_ctor(Cinfo_1418d94a0* self, const Cinfo_1418d94a0* src)
{
    self->unk08 = 0xffff0001;
    self->vtable = &DAT_142dd1b40;
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    __m128 v0 = _mm_load_ps((const float*)&src->unk30[0]);
    _mm_storeu_ps((float*)&self->unk30[0], v0);
    __m128 v1 = _mm_load_ps((const float*)&src->unk40[0]);
    _mm_storeu_ps((float*)&self->unk40[0], v1);
    self->unk50 = src->unk50;
    self->unk54 = src->unk54;
    self->unk58 = src->unk58;
    self->unk5c = src->unk5c;
    self->unk60 = src->unk60;
    self->unk64 = src->unk64;
    self->unk65 = src->unk65;
    __m128 v2 = _mm_load_ps((const float*)&src->unk70[0]);
    _mm_storeu_ps((float*)&self->unk70[0], v2);
    self->unk80 = src->unk80;
    self->unk84 = src->unk84;
    self->unk88 = src->unk88;
    self->unk8c = src->unk8c;
    self->unk90 = src->unk90;
    return self;
}
}   // namespace f4m_1418d94a0

// @f4 0x1418d9540
// hknpGroupCollisionFilter::hknpGroupCollisionFilter   hknpgroupcollisionfilter.h:165
namespace f4m_1418d9550 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dd1ac8[];
void hknpGroupCollisionFilterBase_ctor(void*);

void* hknpGroupCollisionFilter_ctor(Object* apArg1)
{
    hknpGroupCollisionFilterBase_ctor(apArg1);
    apArg1->m0 = DAT_142dd1ac8;
    apArg1->m10 = 2;
    return apArg1;
}
}   // namespace f4m_1418d9550

// @f4 0x1418d95c0
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDisc   hkarray.inl:533
namespace f4m_1418d95d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d95d0)

struct hkMemoryAllocator_1418d95d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418d95d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418d95d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418d95d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418d95d0<Elem_1418d95d0>;
}   // namespace f4m_1418d95d0

// @f4 0x1418d9620
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::~hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418d9630 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d9630)

struct hkMemoryAllocator_1418d9630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418d9630 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418d9630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418d9630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418d9630<Elem_1418d9630>;
}   // namespace f4m_1418d9630

// @f4 0x1418d96a0
// hkRefPtr<hkTaskQueue>::~hkRefPtr<hkTaskQueue>   hkrefptr.inl:61
namespace f4m_1418d96b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418d96b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418d96b0();
};

hkRefPtr_1418d96b0::~hkRefPtr_1418d96b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418d96b0

// @f4 0x1418d9700
// hkRefPtr<hkThreadPool>::~hkRefPtr<hkThreadPool>   hkrefptr.inl:61
namespace f4m_1418d9710 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418d9710 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418d9710();
};

hkRefPtr_1418d9710::~hkRefPtr_1418d9710() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418d9710

// @f4 0x1418d9760
// hkRefPtr<hknpGroupCollisionFilter>::~hkRefPtr<hknpGroupCollisionFilter>   hkrefptr.inl:61
namespace f4m_1418d9770 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418d9770 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418d9770();
};

hkRefPtr_1418d9770::~hkRefPtr_1418d9770() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418d9770

// @f4 0x1418d9870
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_1418d9880 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal3_MemberSlot_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1418d9880

// @f4 0x1418d98a0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,21474   hksignalslots.hxx:51
namespace f4m_1418d98b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal2_MemberSlot_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1418d98b0

// @f4 0x1418d98d0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_1418d98e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal2_MemberSlot_op_new_2(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1418d98e0

// @f4 0x1418d9900
// hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::operator new   hkbnpphysicsinterface.h:29
namespace f4m_1418d9910 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRefCountedId_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9910

// @f4 0x1418d9930
// hkbnpRefCountedId<hknpBodyId>::operator new   hkbnpphysicsinterface.h:29
namespace f4m_1418d9940 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRefCountedId_op_new_2(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9940

// @f4 0x1418d9960
// hkFixedBlockStreamAllocator::operator new   hkfixedblockstreamallocator.h:21
namespace f4m_1418d9970 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkFixedBlockStreamAllocator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9970

// @f4 0x1418d9990
// hkbnpCharacterProxyController::operator new   hkbnpcharacterproxycontroller.h:20
namespace f4m_1418d99a0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpCharacterProxyController_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d99a0

// @f4 0x1418d99c0
// hkbnpCharacterRigidBodyController::operator new   hkbnpcharacterrigidbodycontroller.h:20
namespace f4m_1418d99d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpCharacterRigidBodyController_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d99d0

// @f4 0x1418d99f0
// hkbnpRagdollPoweredConstraintController::operator new   hkbnpragdollpoweredconstraintcontroller.h:25
namespace f4m_1418d9a00 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRagdollPoweredConstraintController_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9a00

// @f4 0x1418d9a20
// hkbnpRagdollRigidBodyController::operator new   hkbnpragdollrigidbodycontroller.h:23
namespace f4m_1418d9a30 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRagdollRigidBodyController_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9a30

// @f4 0x1418d9a50
// hknpGroupCollisionFilter::operator new   hknpgroupcollisionfilter.h:162
namespace f4m_1418d9a60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpGroupCollisionFilter_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9a60

// @f4 0x1418d9a80
// hknpWorld::operator new   hknpworld.h:137
namespace f4m_1418d9a90 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpWorld_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418d9a90

// @f4 0x1418d9ab0
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_1418d9ac0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1418d9ac0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1418d9ac0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkSignal3_MemberSlot_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1418d9ac0* threadData = (ThreadData_1418d9ac0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1418d9ac0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1418d9ac0

// @f4 0x1418d9af0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,21474   hksignalslots.hxx:51
namespace f4m_1418d9b00 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1418d9b00
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1418d9b00
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkSignal2_MemberSlot_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1418d9b00* threadData = (ThreadData_1418d9b00*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1418d9b00*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1418d9b00

// @f4 0x1418d9b30
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_1418d9b40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1418d9b40
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1418d9b40
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkSignal2_MemberSlot_op_delete_2(void* object)
{
    if (object != 0)
    {
        ThreadData_1418d9b40* threadData = (ThreadData_1418d9b40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1418d9b40*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1418d9b40

// @f4 0x1418d9b70
// hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::operator delete   hkbnpphysicsinterface.h:29
namespace f4m_1418d9b80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbnpRefCountedId_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9b80

// @f4 0x1418d9bc0
// hkbnpRefCountedId<hknpBodyId>::operator delete   hkbnpphysicsinterface.h:29
namespace f4m_1418d9bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbnpRefCountedId_op_delete_2(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9bd0

// @f4 0x1418d9c10
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::operator delete   hknpgroupcollisionfilter.h:87
namespace f4m_1418d9c20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpGroupCollisionFilterBase_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9c20

// @f4 0x1418d9c60
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1418d9c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
};

void hkSignal3_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1418d9c70

// @f4 0x1418d9ca0
// hkbPhysicsInterface::operator delete   hkbphysicsinterface.h:33
namespace f4m_1418d9cb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbPhysicsInterface_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9cb0

// @f4 0x1418d9cf0
// hkbnpPhysicsInterface::operator delete   hkbnpphysicsinterface.h:54
namespace f4m_1418d9d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbnpPhysicsInterface_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9d00

// @f4 0x1418d9d40
// hknpCharacterProxyCinfo::operator delete   hknpcharacterproxycinfo.h:26
namespace f4m_1418d9d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpCharacterProxyCinfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9d50

// @f4 0x1418d9d90
// hknpCharacterRigidBodyCinfo::operator delete   hknpcharacterrigidbodycinfo.h:24
namespace f4m_1418d9da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpCharacterRigidBodyCinfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9da0

// @f4 0x1418d9de0
// hknpGroupCollisionFilter::operator delete   hknpgroupcollisionfilter.h:162
namespace f4m_1418d9df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpGroupCollisionFilter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418d9df0

// @f4 0x1418d9e30
// hkRefPtr<hkTaskQueue>::operator=   hkrefptr.inl:109
namespace f4m_1418d9e40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418d9e40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9e40
template <>
void hkRefPtr<Obj_1418d9e40>::operator=(Obj_1418d9e40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418d9e40

// @f4 0x1418d9ec0
// hkRefPtr<hkThreadPool>::operator=   hkrefptr.inl:109
namespace f4m_1418d9ed0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418d9ed0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9ed0
template <>
void hkRefPtr<Obj_1418d9ed0>::operator=(Obj_1418d9ed0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418d9ed0

// @f4 0x1418d9f50
// hkRefPtr<hknpWorld>::operator=   hkrefptr.inl:109
namespace f4m_1418d9f60 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418d9f60 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9f60
template <>
void hkRefPtr<Obj_1418d9f60>::operator=(Obj_1418d9f60* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418d9f60

// @f4 0x1418da110
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>::`scalar deleting destr
namespace f4m_1418da120 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhkbnpPhysicsInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhkbnpPhysicsInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1418da120

// @f4 0x1418da150
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,21474
namespace f4m_1418da160 {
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
void* hkSignal2_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1418da160

// @f4 0x1418da190
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_1418da1a0 {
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
void* hkSignal2_MemberSlot_scalar_deleting_destructor_2(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1418da1a0

// @f4 0x1418da1d0
// hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::`scalar deleting destructor'
namespace f4m_1418da1e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator_1418da1e0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_1418da1e0
{
    char pad00[0x58];
    hkMemoryAllocator_1418da1e0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_1418da1e0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_1418da1e0* object = static_cast<hkReferencedObject_1418da1e0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_1418da1e0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class RefCountedId_1418da1e0 : public hkReferencedObject_1418da1e0
{
public:
    ~RefCountedId_1418da1e0() { uint32_t* p = &id; *p = 0x7fffffff; }
    void* hkbnpRefCountedId_scalar_deleting_destructor(uint32_t flags);
    uint32_t id;            // 0x10
};

void* RefCountedId_1418da1e0::hkbnpRefCountedId_scalar_deleting_destructor(uint32_t flags)
{
    this->RefCountedId_1418da1e0::~RefCountedId_1418da1e0();
    if (flags & 1)
        operator delete(this, sizeof(RefCountedId_1418da1e0));
    return this;
}
}   // namespace f4m_1418da1e0

// @f4 0x1418da240
// hkbnpRefCountedId<hknpBodyId>::`scalar deleting destructor'
namespace f4m_1418da250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, unsigned char);

Object* hkbnpRefCountedId_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = 0x7fffffff;
    (&apArg1->m0)[0] = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        ((TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2))->m58)->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_1418da250

// @f4 0x1418da2b0
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::`scalar deleting destructor'
namespace f4m_1418da2c0 {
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

hkObj* target_1418da2c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da2c0

// @f4 0x1418da310
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::Slot::`scalar deleting destructor'
namespace f4m_1418da320 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot(void* object, uint32_t flags) {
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
}   // namespace f4m_1418da320

// @f4 0x1418da350
// hkbPhysicsInterface::`scalar deleting destructor'
namespace f4m_1418da360 {
extern void* DAT_142d056f8;
extern void* DAT_142c4a7c0;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(DWORD);

struct Object2_1418da360
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_1418da360
{
    char pad00[0x58];
    Object2_1418da360* allocator58;
};

struct Object_1418da360
{
    void* vtable00;      
    uint16_t unk08;
    uint16_t size0a;     
    uint32_t unk0c;
    void* vtable10;      
};

Object_1418da360* hkbPhysicsInterface_scalar_deleting_destructor(Object_1418da360* object, uint8_t shouldFree)
{
    object->vtable10 = &DAT_142d056f8;
    object->vtable00 = &DAT_142c4a7c0;

    if (shouldFree & 1)
    {
        uint32_t size = 0x18;
        if (object->size0a != 0xffff)
            size = object->size0a;

        TlsData_1418da360* tls = (TlsData_1418da360*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator58->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1418da360

// @f4 0x1418da3c0
// hkbnpPhysicsInterface::`scalar deleting destructor'
namespace f4m_1418da3d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpPhysicsInterface_dtor(void* self);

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

hkObj* target_1418da3d0(hkObj* self, uint32_t flags) {
    hkbnpPhysicsInterface_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da3d0

// @f4 0x1418da420
// hknpCharacterProxyCinfo::`scalar deleting destructor'
namespace f4m_1418da430 {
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

hkObj* target_1418da430(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da430

// @f4 0x1418da480
// hknpCharacterRigidBodyCinfo::`scalar deleting destructor'
namespace f4m_1418da490 {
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

hkObj* target_1418da490(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da490

// @f4 0x1418da4e0
// hknpGroupCollisionFilter::`scalar deleting destructor'
namespace f4m_1418da4f0 {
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

hkObj* target_1418da4f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da4f0

// @f4 0x1418da540
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418da550 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* buffer, int size);
    virtual void BlockFree(void* block, int size);
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(HavokAllocator& allocator);
};

void HavokPointerArray::hkArrayBase_clearAndDeallocate(HavokAllocator& allocator)
{
    const int32_t flags = capacityAndFlags;
    size = 0;
    if (flags >= 0)
        allocator.BlockFree(data, (flags & 0x3fffffff) * sizeof(*data));

    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418da550

// @f4 0x1418da5a0
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418da5b0 {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// Havok array of pointers (hkArray<T*>).
struct hkPointerArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void** m_data;
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator);
};

// Empties the array and returns its buffer to the allocator unless the buffer is not owned.
void hkPointerArray::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418da5b0

// @f4 0x1418da660
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::_pushBack   hkarray.inl:274
namespace f4m_1418da670 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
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
}   // namespace f4m_1418da670

// @f4 0x1418da6b0
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::_pushBack   hkarray.inl:274
namespace f4m_1418da6c0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418da6c0

// @f4 0x1418da720
// hknpStepInput::calcNumberOfThreads   hknpstepinput.inl:19
namespace f4m_1418da730 {
class DispatchInterface1418da730_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

void hknpStepInput_calcNumberOfThreads(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1418da730_14*>(arg2)->Invoke();
        *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (static_cast<uint32_t>(callResult1) + 1);
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 1;
    return;
}
}   // namespace f4m_1418da730

// @f4 0x1418da760
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_1418da770 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the three argument signal carrying a world pointer, a body
// construction info pointer and a body identifier, so this is what a listener's
// slot does when the physics interface reports a body.
//
// What the 23 bytes of this function evidence about the slot:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows.
//
// The callable's later arguments, and so this function's own, are entered in the
// registers they arrived in - nothing here reads or writes them - so their types
// come from the signal the owner string names, and the bytes pin only that each is
// passed in a register and unread here. They are spelled as that string spells them,
// a class for the world and a struct for the body identifier and the construction
// info, which is a claim about the signature rather than about the code: the two
// spellings compile alike here.
//
// Nothing about hkbnpPhysicsInterface enters this function: the bound object is
// reached through the slot and never cast, and the payload is only forwarded. A slot
// bound to any other class, fired with the same payload, is the same function.

class hknpWorld;
struct hknpBodyCinfo;

// The body identifier the signal carries. Register sized and passed by value, and
// not read here, so nothing about its layout is evidenced beyond that.
struct hknpBodyId
{
    unsigned int value;
};

// A three argument signal slot. The bound object's address is held as bytes because
// the value above the callable is a signed byte adjustment applied to it.
struct hkSignalMemberSlot3
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, const hknpBodyCinfo* cinfo,
                                   hknpBodyId bodyId);

    void hkSignal3_MemberSlot_call(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkSignalMemberSlot3::hkSignal3_MemberSlot_call(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId)
{
    m_function(m_object + m_offset, world, cinfo, bodyId);
}
}   // namespace f4m_1418da770

// @f4 0x1418da780
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,21474   hksignalslots.hxx:58
namespace f4m_1418da790 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a constraint
// identifier, so this is what a listener's slot does when the physics interface
// reports a constraint.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct template over a single unsigned integer and a
// constraint identifier discriminant; only "a struct of register size, passed by
// value, unread here" is evidenced, and the frame is where even that shows.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast - which is what lets one shape of code serve
// slots bound to different classes. The world pointer is spelled a class and the
// handle a struct because that is how the owner string encodes them, which is a
// claim about the signature rather than about the code: the two spellings compile
// alike here.

class hknpWorld;

// The constraint identifier the signal carries: one unsigned integer, named for the
// discriminant the handle in the owner string is specialised on.
struct hknpConstraintId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsConstraintSlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpConstraintId constraintId);

    void hkSignal2_MemberSlot_call(hknpWorld* world, hknpConstraintId constraintId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsConstraintSlot2::hkSignal2_MemberSlot_call(hknpWorld* world, hknpConstraintId constraintId)
{
    m_function(m_object + m_offset, world, constraintId);
}
}   // namespace f4m_1418da790

// @f4 0x1418da7a0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_1418da7b0 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a body
// identifier, so this is what a listener's slot does when the physics interface
// reports a body.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows;
// nothing here reads it, so its layout is not evidenced beyond being a struct of
// register size passed by value.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast, and the payload is only forwarded - so the
// code a slot bound to a physics interface emits is the code a slot bound to any
// other class emits with the same payload. The world pointer is spelled a class and
// the body identifier a struct because that is how the owner string encodes them,
// which is a claim about the signature rather than about the code: the two spellings
// compile alike here.

class hknpWorld;

// The body identifier the signal carries.
struct hknpBodyId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsBodySlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpBodyId bodyId);

    void hkSignal2_MemberSlot_call_2(hknpWorld* world, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsBodySlot2::hkSignal2_MemberSlot_call_2(hknpWorld* world, hknpBodyId bodyId)
{
    m_function(m_object + m_offset, world, bodyId);
}
}   // namespace f4m_1418da7b0

// @f4 0x1418da7e0
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418da7f0 {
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
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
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
}   // namespace f4m_1418da7f0

// @f4 0x1418da840
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418da850 {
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
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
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
}   // namespace f4m_1418da850

// @f4 0x1418da900
// hkbPhysicsInterface::endFrame   hkbphysicsinterface.h:86
namespace f4m_1418da910 {
// src: PC_PDB_2019 (hkbPhysicsInterface), 24 bytes
class hkbPhysicsInterface {
public:
    virtual void endFrame();
};

// The base physics interface has nothing to finish.
// src: PC_PDB_2019 0x1418da910
void hkbPhysicsInterface::endFrame()
{
}
}   // namespace f4m_1418da910

// @f4 0x1418da910
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::filterBodyPairs   hknpgroupcollisionfilter.inl:32
namespace f4m_1418da920 {
namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }

struct hknpQueryFilterData {
    unsigned int m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;   // 0x44
    hkUint8 m_rest[0x48];                 // to 0x90
};

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hknpBodyIdPair {
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager {
public:
    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

    // Same system group (and not group 0): decide by sub-system ids; otherwise by layers.
    __forceinline hkBool32 _isCollisionEnabled(hkUint32 infoA, hkUint32 infoB) const
    {
        const hkUint32 zeroIfSameSystemGroup = (infoA ^ infoB) & 0x7fff8000;
        if (zeroIfSameSystemGroup == 0) {
            if ((infoA & 0x7fff8000) != 0) {
                const int idA = (infoA >> 5) & 0x1f;
                const int dontCollideB = (infoB >> 10) & 0x1f;
                if (idA == dontCollideB)
                    return false;
                const int idB = (infoB >> 5) & 0x1f;
                const int dontCollideA = (infoA >> 10) & 0x1f;
                return idB - dontCollideA;
            }
        }
        const hkUint32 f = 0x1f & infoA;
        const hkUint32 g = 0x1f & infoB;
        return m_collisionLookupTable[f] & (1 << g);
    }

    int m_nextFreeSystemGroup;
    hkUint32 m_collisionLookupTable[32];   // 0x24
};

// src: PC_PDB_2019 0x1418da920
template <>
int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::filterBodyPairs(
    const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* dst = pairs;
    const hknpBodyIdPair* src = pairs;
    for (int i = 0; i < numPairs; i++, src++) {
        const hknpBody& bodyA = world.getBody(src->m_bodyA);
        const hknpBody& bodyB = world.getBody(src->m_bodyB);
        if (_isCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo)) {
            dst->m_bodyA = src->m_bodyA;
            dst->m_bodyB = src->m_bodyB;
            dst++;
        }
    }
    return int(dst - pairs);
}
}   // namespace f4m_1418da920

// @f4 0x1418daaf0
// hkbPhysicsInterface::getRigidBodyFutureTransformImpl   hkbphysicsinterface.h:237
namespace f4m_1418dab00 {
struct Object;

struct Object
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};


void hkbPhysicsInterface_getRigidBodyFutureTransformImpl(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->vf14(apArg2, apArg4, apArg4);
}
}   // namespace f4m_1418dab00

// @f4 0x1418dab00
// hkbPhysicsInterface::getRigidBodyLocalFrameImpl   hkbphysicsinterface.h:239
namespace f4m_1418dab10 {
class hkReferencedObject;
class hkLocalFrame;

// src: PC_PDB_2019 (hkbPhysicsInterface), 24 bytes
class hkbPhysicsInterface {
protected:
    virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkReferencedObject* rigidBody) const;
};

// The base physics interface has no local frame for a rigid body.
// src: PC_PDB_2019 0x1418dab10
const hkLocalFrame* hkbPhysicsInterface::getRigidBodyLocalFrameImpl(hkReferencedObject* rigidBody) const
{
    return NULL;
}
}   // namespace f4m_1418dab10

// @f4 0x1418dab10
// hkArrayBase<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *>::getSize   hkarray.inl:41
namespace f4m_1418dab20 {
// src: PC_PDB_2019 0x1418dab20  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::hkArrayBase_getSize() const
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
}   // namespace f4m_1418dab20

// @f4 0x1418dab20
// hkArrayBase<hkbnpRefCountedId<hknpBodyId> *>::getSize   hkarray.inl:41
namespace f4m_1418dab30 {
// src: PC_PDB_2019 0x1418dab30  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::hkArrayBase_getSize_2() const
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
}   // namespace f4m_1418dab30

// @f4 0x1418dab30
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::getSystemGroupFromFilterInfo   hknpgroupcollisionfilter.inl:135
namespace f4m_1418dab40 {
namespace hknpGroupCollisionFilterTypes { template<int A,int B,int C,int D> class Config; }
template<class Config> class hknpGroupCollisionFilterBase { public: static int getSystemGroupFromFilterInfo(unsigned int filterInfo); };
// src: PC_PDB_2019 0x1418dab40
template<> int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::getSystemGroupFromFilterInfo(unsigned int filterInfo) { return static_cast<unsigned short>(filterInfo >> 15); }
}   // namespace f4m_1418dab40

// @f4 0x1418dac40
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::isCollisionEnabled   hknpgroupcollisionfilter.inl:79
namespace f4m_1418dac50 {
namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }

struct hknpQueryFilterData {
    unsigned int m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;   // 0x44
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;

    // Same system group (and not group 0): decide by sub-system ids; otherwise by layers.
    __forceinline hkBool32 _isCollisionEnabled(hkUint32 infoA, hkUint32 infoB) const
    {
        const hkUint32 zeroIfSameSystemGroup = (infoA ^ infoB) & 0x7fff8000;
        if (zeroIfSameSystemGroup == 0) {
            if ((infoA & 0x7fff8000) != 0) {
                const int idA = (infoA >> 5) & 0x1f;
                const int dontCollideB = (infoB >> 10) & 0x1f;
                if (idA == dontCollideB)
                    return false;
                const int idB = (infoB >> 5) & 0x1f;
                const int dontCollideA = (infoA >> 10) & 0x1f;
                return idB - dontCollideA;
            }
        }
        const hkUint32 f = 0x1f & infoA;
        const hkUint32 g = 0x1f & infoB;
        return m_collisionLookupTable[f] & (1 << g);
    }

    int m_nextFreeSystemGroup;
    hkUint32 m_collisionLookupTable[32];   // 0x24
};

// src: PC_PDB_2019 0x1418dac50
template <>
bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::isCollisionEnabled(
    hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const
{
    return _isCollisionEnabled(queryFilterData.m_collisionFilterInfo, body.m_collisionFilterInfo) ? true : false;
}
}   // namespace f4m_1418dac50

// @f4 0x1418dacb0
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::isCollisionEnabled   hknpgroupcollisionfilter.inl:59
namespace f4m_1418dacc0 {
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacc0
extern "C" bool hknpGroupCollisionFilterBase_isCollisionEnabled()
{
    return true;
}
}   // namespace f4m_1418dacc0

// @f4 0x1418dacc0
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::isCollisionEnabled   hknpgroupcollisionfilter.inl:69
namespace f4m_1418dacd0 {
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacd0
extern "C" bool hknpGroupCollisionFilterBase_isCollisionEnabled_2()
{
    return true;
}
}   // namespace f4m_1418dacd0

// @f4 0x1418dacd0
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::isCollisionEnabled   hknpgroupcollisionfilter.inl:90
namespace f4m_1418dace0 {
namespace hknpCollisionQueryType { enum Enum { QUERY_UNKNOWN = 0 }; }
namespace hknpGroupCollisionFilterTypes { template <int L, int S, int D, int G> struct Config {}; }

struct hknpQueryFilterData {
    unsigned int m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

class hknpBody {
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;   // 0x44
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        unsigned int m_materialId;
        unsigned int m_collisionFilterInfo;   // 0x04
    };

    unsigned __int64 m_type;
    unsigned __int64 m_reserved18;
};

template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;

    // Same system group (and not group 0): decide by sub-system ids; otherwise by layers.
    __forceinline hkBool32 _isCollisionEnabled(hkUint32 infoA, hkUint32 infoB) const
    {
        const hkUint32 zeroIfSameSystemGroup = (infoA ^ infoB) & 0x7fff8000;
        if (zeroIfSameSystemGroup == 0) {
            if ((infoA & 0x7fff8000) != 0) {
                const int idA = (infoA >> 5) & 0x1f;
                const int dontCollideB = (infoB >> 10) & 0x1f;
                if (idA == dontCollideB)
                    return false;
                const int idB = (infoB >> 5) & 0x1f;
                const int dontCollideA = (infoA >> 10) & 0x1f;
                return idB - dontCollideA;
            }
        }
        const hkUint32 f = 0x1f & infoA;
        const hkUint32 g = 0x1f & infoB;
        return m_collisionLookupTable[f] & (1 << g);
    }

    int m_nextFreeSystemGroup;
    hkUint32 m_collisionLookupTable[32];   // 0x24
};

// src: PC_PDB_2019 0x1418dace0
template <>
bool hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >::isCollisionEnabled(
    hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const
{
    return _isCollisionEnabled(shapeInputA.m_collisionFilterInfo, shapeInputB.m_collisionFilterInfo) ? true : false;
}
}   // namespace f4m_1418dace0

// @f4 0x1418dad40
// hknpMotionManager::isMotionValid   hknpmotionmanager.inl:73
namespace f4m_1418dad50 {
struct hknpMotionId {
    uint32_t m_value;

    uint32_t value() const { return m_value; }
};

struct hknpMotion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t m_isAllocated;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    const T& operator[](int32_t index) const { return m_data[index]; }
};

class hknpMotionManager {
public:
    void* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    uint8_t m_motionBufferIsUserOwned;
    uint8_t pad19;
    uint16_t pad1A;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    uint32_t m_numAllocatedMotions;
    uint32_t m_numMarkedMotions;
    uint32_t m_peakMotionIndex;

    unsigned int isMotionValid(hknpMotionId id) const;
};

// src: PC_PDB_2019 0x1418dad50
unsigned int hknpMotionManager::isMotionValid(hknpMotionId id) const {
    if (id.value() <= m_peakMotionIndex) {
        if (m_motions[static_cast<int32_t>(id.value())].m_isAllocated != 0) {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1418dad50

// @f4 0x1418dad70
// hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyCinfo const *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1418dad80 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal3_MemberSlot_matchMethod(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dad80

// @f4 0x1418dadb0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hkHandle<unsigned int,21474   hksignalslots.hxx:61
namespace f4m_1418dadc0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dadc0

// @f4 0x1418dadf0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hkbnpPhysicsInterface,void (__cdecl hkbnpPhysicsInterface::*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1418dae00 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_2(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dae00

// @f4 0x1418dae30
// hkTaskQueue::open   hktaskqueue.inl:83
namespace f4m_1418dae40 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct Cls_1418dae40 {
    uint8_t unk00[0x88];
    uint8_t critSection[0x50];
    uint8_t unkD8;
    uint8_t flagD9;
};

extern "C" bool hkTaskQueue_open(Cls_1418dae40* self)
{
    EnterCriticalSection(&self->critSection);
    uint8_t v = self->flagD9;
    bool result = (v == 0);
    if (v == 0) {
        self->flagD9 = 1;
    }
    LeaveCriticalSection(&self->critSection);
    return result;
}
}   // namespace f4m_1418dae40

// @f4 0x1418dae90
// hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418daea0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1418daea0

// @f4 0x1418daef0
// hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418daf00 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1418daf00

// @f4 0x1418dafb0
// hkRefPtr<hknpShape const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418dafc0 {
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

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace f4m_1418dafc0

// @f4 0x1418db020
// hkRefPtr<hkBlockStreamAllocator>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418db030 {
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
}   // namespace f4m_1418db030

// @f4 0x1418db090
// hkRefPtr<hknpGroupCollisionFilter>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418db0a0 {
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
}   // namespace f4m_1418db0a0
