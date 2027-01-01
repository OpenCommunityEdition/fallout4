#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "NiTransform.h"

// @f4 0x141d6d320
// hknpBSWorld::activateBody   bhkworld.cpp:3355
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d6d330 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpBroadPhaseIdDiscriminant;
typedef hkHandle<hkUint32, 0xffffffff, hknpBroadPhaseIdDiscriminant> hknpBroadPhaseId;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char m_data[0x10];
};

struct hknpBody
{
    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x6c - 0x44];
    hknpBroadPhaseId m_broadPhaseId;
    char m_pad70[0x90 - 0x70];

    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId.value() + 1 != 0; }
};

struct ReadAccessGuard
{
    __forceinline ReadAccessGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadAccessGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return bodyId.value() != 0x7fffffff && bodyId.value() < (hkUint32)m_bodies.getCapacity() &&
            m_bodies[bodyId.value()].isValid();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId)
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return isBodyValid(bodyId) && m_bodies[bodyId.value()].isAddedToWorld();
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    char m_pad6a0[0x6d0 - 0x6a0];
};

class hknpBSWorld : public hknpWorld
{
public:
    void activateBody(hknpBodyId aBodyId);
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x141d6d330
void hknpBSWorld::activateBody(hknpBodyId aBodyId)
{
    hkBool32 bAdded = isBodyAdded(aBodyId);
    if (bAdded)
        hknpWorld::activateBody(aBodyId);
    else
        deferActivationForPendingBody(aBodyId);
}
}   // namespace f4m_141d6d330
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d70630
// bhkWorld::PickObject   bhkworld.cpp:1668
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d70640 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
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
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_position.setZero();
    m_normal.setZero();
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector()
      : m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  virtual unsigned getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() : m_hasHit(false) {}
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter() {
    m_type = 4;
    CollideAgainstLayers = 0;
    CustomFilter = 0;
    IgnoreNoCollisionFlag = false;
  }
};

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct hkMonitorStream {
  void *start;
  TimerRecord *end;
  void *capacity;
  TimerRecord *limit;
  void timer(const char *name) {
    TimerRecord *command = end;
    if (command < limit) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = command + 1;
    }
  }
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  template <int Mode> class Accessor;
};
template <int Mode> class hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;

public:
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    if (Mode)
      m_owner.acquireWriteAccess();
    else
      m_owner.acquireReadAccess();
  }
  ~Accessor() {
    if (Mode)
      m_owner.releaseWriteAccess();
    else
      m_owner.releaseReadAccess();
  }
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void UnlockWrite();
};
class hknpWorld : public hkReferencedObject {
public:
  char worldState[0x150 - 0x10];
  struct hknpModifierManager {
    char modifierState[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
  } *m_modifierManager;
  char managers[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hknpCollisionFilter *const collisionFilter =
        m_modifierManager->m_collisionFilter;
    return collisionFilter;
  }
  void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldData[0x6d8 - 0x698];
  BSReadWriteLock WorldLock;
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpCollisionResult npResult;
  hkRefPtr<hknpBSWorld> spCastWorld;
  hkUlong CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  void Reset();
};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
  bool PickObject(bhkPickData &arPickData);
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct bhkWorldReadLock {
  hknpBSWorld *world;
  enum LockMode { Read, Write, Disabled };
  LockMode mode;
  __forceinline bhkWorldReadLock(bhkWorld *apWorld) : mode(Read) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = apWorld->spWorldNP;
      if (world)
        world->WorldLock.LockForRead();
    } else {
      world = 0;
      mode = Disabled;
    }
  }
  __forceinline ~bhkWorldReadLock() {
    if (world) {
      if (mode == Read)
        world->WorldLock.UnlockRead();
      else
        world->WorldLock.UnlockWrite();
    }
  }
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void sortHits();
};
extern bool bhkWorld_bPickCountOverride, bhkWorld_bVatsReplay;
extern float bhkWorld_fCurrentPickTime, bhkWorld_fMaxPickTimeVATS, bhkWorld_fMaxPickTime;
extern const unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;

// src: PC_PDB_2019 0x141d70640
bool bhkWorld::PickObject(bhkPickData &arPickData) {
  bool hit = false;
  arPickData.Reset();
  if (arPickData.AllowFailedPicks && !bhkWorld_bPickCountOverride &&
      bhkWorld_fCurrentPickTime > (bhkWorld_bVatsReplay ? bhkWorld_fMaxPickTimeVATS : bhkWorld_fMaxPickTime)) {
    arPickData.bPickFailed = true;
  } else {
    static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance))
        ->timer("TtPickObject");
    hknpBSWorld *world = spWorldNP;
    if (world) {
      bhkWorldReadLock lock(this);
      arPickData.spCastWorld = world;
      hknpClosestHitCollector closest;
      hknpCollisionQueryCollector *collector =
          arPickData.pnpCollector ? arPickData.pnpCollector : &closest;
      collector->reset();
      hknpBSCustomCollisionFilter customFilter;
      customFilter.CollideAgainstLayers = arPickData.CustomCollideLayers;
      if (!arPickData.CustomCollideLayers) {
        arPickData.npCastQuery.m_filter = world->getCollisionFilter();
      } else {
        customFilter.CustomFilter =
            arPickData.npCastQuery.m_filterData.m_collisionFilterInfo;
        arPickData.npCastQuery.m_filterData.m_collisionFilterInfo =
            hknpBSCustomCollisionFilter_QueryFilterValueSC;
        arPickData.npCastQuery.m_filter = &customFilter;
      }
      world->castRay(arPickData.npCastQuery, collector);
      if (collector->hasHit()) {
        hit = true;
        if (!arPickData.eCollectorType && arPickData.pnpCollector)
          static_cast<hknpAllHitsCollector *>(collector)->sortHits();
        arPickData.npResult = *collector->getHits();
      }
    }
    static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance))
        ->timer(DAT_142c630d0);
  }
  return hit;
}
}   // namespace f4m_141d70640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d73bb0
// <lambda_298d2b16212f3a00bb23f42e4b0a6c5f>::operator()   bhkworld.cpp:1776
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d73bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX


static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

// Q14: Construct the inverse directly in the temporary used by the transform product.
struct InverseTransform : NiTransform {
    explicit InverseTransform(const NiTransform& source) {
        // The inverse starts with unit scale before the packed translation replaces it.
        m_fScale = 1.0f;
        __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
        __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
        __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
        __m128 w = DirectX::g_XMIdentityR3.v;
        const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
        const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
        __m128 translation = _mm_load_ps(&source.m_Translate.x);
        x = _mm_shuffle_ps(xy, zw, 0x88);
        y = _mm_shuffle_ps(xy, zw, 0xdd);
        const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
        z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
        translation = _mm_sub_ps(_mm_setzero_ps(), translation);
        __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
        // Store the reciprocal scale in the W component.
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        inv = _mm_move_ss(inv, scale);
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, x);
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, y);
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, z);
        _mm_store_ps(&m_Translate.x, inv);
    }
};

struct hknpBodyId {
  unsigned int m_serialAndIndex;
  hknpBodyId() {}
};

namespace hknpActivationBehavior {
enum Enum { KEEP, ACTIVATE };
}

class hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld : public hknpWorld {};

class hknpApiCommand {
public:
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits;
  unsigned char m_primaryType;
  unsigned short m_secondaryType;

  __forceinline hknpApiCommand(unsigned short secondaryType,
                               unsigned short size)
      : m_sizePaddedTo16(size), m_filterBits(0), m_primaryType(1),
        m_secondaryType(secondaryType) {}
};

struct hknpSetBodyTransformCommand : hknpApiCommand {
  hknpBodyId m_bodyId;
  hknpActivationBehavior::Enum m_activationBehavior;
  hkTransformf m_transform;

  __forceinline hknpSetBodyTransformCommand(
      hknpBodyId bodyId, const hkTransformf &transform,
      hknpActivationBehavior::Enum activationBehavior)
      : hknpApiCommand(6, sizeof(hknpSetBodyTransformCommand)),
        m_bodyId(bodyId), m_activationBehavior(activationBehavior),
        m_transform(transform) {}
};

extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

namespace DeferredPhysicsWorld {
void AddCommand(const hknpApiCommand &arNPCommand, hknpBSWorld *apPhysicsWorld);

static __forceinline void
SetBodyTransform(hknpBSWorld *apWorld, hknpBodyId aBodyId,
                 const hkTransformf &arTransform,
                 hknpActivationBehavior::Enum aeBehavior) {
  if (!hknpBSWorld_ShouldDeferCmds)
    apWorld->setBodyTransform(aBodyId, arTransform, aeBehavior);
  else
    AddCommand(hknpSetBodyTransformCommand(aBodyId, arTransform, aeBehavior),
               apWorld);
}
} // namespace DeferredPhysicsWorld

class NiCollisionObject;

class NiAVObject {
public:
  unsigned char pad_0000[0x70];
  NiTransform m_kWorld;
  unsigned char pad_00b0[0x50];
  NiCollisionObject *m_spCollisionObject;
  unsigned __int64 m_uFlags;

  void SetCollisionObject(NiCollisionObject *pkCollisionObject);

  __forceinline void SetBit(bool bValue, unsigned __int64 uMask) {
    m_uFlags = bValue ? (m_uFlags | uMask) : (m_uFlags & ~uMask);
  }
  void SetSelectiveUpdate(bool bValue) { SetBit(bValue, 0x2); }
  void SetSelectiveUpdateTransforms(bool bValue) { SetBit(bValue, 0x4); }
  void SetSelectiveUpdateRigid(bool bValue) { SetBit(bValue, 0x10); }
};

class NiCollisionObject : public NiObject {
public:
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  NiAVObject *m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  virtual void vf44();
  unsigned short m_uFlags;
};

class CFilter {
public:
  unsigned int uiFilter;
  CFilter() {}
  unsigned int GetSystemGroup() const { return uiFilter >> 16; }
  unsigned int GetCollisionLayer() const { return uiFilter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) {
    uiFilter = (auiGroup << 16) | static_cast<unsigned short>(uiFilter);
  }
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC, KEYFRAMED };
}

class hknpBody {
public:
  unsigned char pad_0000[0x40];
  unsigned int m_flags;
};

class bhkWorld {
public:
  unsigned char pad_0000[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
  unsigned char pad_0020[0x10];

  hknpBodyId GetBodyId() const;
  hknpBody *AccessBody();
  void SetMotionType(hknpMotionPropertiesId::Preset aeType) const;
  CFilter GetCollisionFilterInfo() const;
  bool IsBodyStaticOrKeyframed() const;
  bool IsBodyConstrainedToWorld() const;
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionProxyObject(bhkNPCollisionObject &arColObj,
                            const NiTransform &arOffset);
  unsigned char pad_0020[0x50];
};

class bhkCollisionFilter {
public:
  unsigned char pad_0000[0x1c];
  unsigned int uiNextFreeSystemGroup;
  unsigned char pad_0020[0x80];
  unsigned int uiLayerSystemGroup[128];

  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (!uiNextFreeSystemGroup)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};

extern bhkCollisionFilter *DAT_1458e0ad8;
extern bool bhkWorld_bInitGroupDuringAdd;
extern const __m128 vBS2HkScaleSC;

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int N> class BSTObjectArena {
private:
  void *Reserve();

public:
  __forceinline void push_back(const T &arValue) {
    void *pSlot = Reserve();
    if (pSlot)
      new (pSlot) T(arValue);
  }
};

struct Closure {
  BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
      &arColObjs;
  bhkWorld *pWorld;
  unsigned int &uiSystemGroup;
  bool &bRootColObj;
  NiAVObject *&pRoot;
};

// The anonymous call operator receives its captures before the collision object.
// src: PC_PDB_2019 0x141d73bc0
int lambda_298d2b16_op_call(Closure *self, bhkNPCollisionObject *apColObj) {
  self->arColObjs.push_back(apColObj);

  NiAVObject *pObject = apColObj->m_pkSceneObject;
  pObject->SetSelectiveUpdateRigid(false);
  pObject->SetSelectiveUpdate(true);
  pObject->SetSelectiveUpdateTransforms(true);
  apColObj->CreateInstance(*self->pWorld);

  hkTransformf worldTransfHk;
  worldTransfHk.getRotation().getColumn(0).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[0].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(1).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[1].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(2).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[2].m_pt),
      DirectX::g_XMMask3);
  __m128i kTranslation = _mm_or_si128(
      _mm_castps_si128(_mm_mul_ps(
          _mm_load_ps(&pObject->m_kWorld.m_Translate.x), vBS2HkScaleSC)),
      _mm_castps_si128(DirectX::g_XMIdentityR3));
  worldTransfHk.getTranslation().m_quad =
      *reinterpret_cast<__m128 *>(&kTranslation);

  hknpBSWorld *pPhysicsWorld = self->pWorld->spWorldNP;
  DeferredPhysicsWorld::SetBodyTransform(
      pPhysicsWorld, apColObj->GetBodyId(), worldTransfHk,
      hknpActivationBehavior::ACTIVATE);

  hknpBody *pBody = apColObj->AccessBody();
  if (pBody && (pBody->m_flags & 0x10000)) {
    apColObj->SetMotionType(hknpMotionPropertiesId::KEYFRAMED);
    pBody->m_flags &= ~0x10000;
  }

  if (bhkWorld_bInitGroupDuringAdd) {
    CFilter colObjFilter = apColObj->GetCollisionFilterInfo();
    unsigned int uiGroup = colObjFilter.GetSystemGroup();
    if (!self->uiSystemGroup) {
      if (!uiGroup) {
        uiGroup = DAT_1458e0ad8
                      ->uiLayerSystemGroup[colObjFilter.GetCollisionLayer()];
        if (!uiGroup)
          uiGroup = DAT_1458e0ad8->GetNewSystemGroup();
        self->uiSystemGroup = uiGroup;
      } else {
        self->uiSystemGroup = uiGroup;
      }
    }
    colObjFilter.SetSystemGroup(self->uiSystemGroup);
    apColObj->SetCollisionFilterInfo(colObjFilter);
  }

  if (self->bRootColObj) {
    if (!apColObj->IsBodyStaticOrKeyframed() &&
        !apColObj->IsBodyConstrainedToWorld()) {
      if (self->pRoot->m_spCollisionObject != apColObj) {
        const NiTransform& world = apColObj->m_pkSceneObject->m_kWorld;
        NiTransform rootColOffset = InverseTransform(world) * self->pRoot->m_kWorld;
        bhkNPCollisionProxyObject *pProxy =
            new bhkNPCollisionProxyObject(*apColObj, rootColOffset);
        self->pRoot->SetCollisionObject(pProxy);
        pProxy->m_uFlags |= 0xc;
      } else {
        apColObj->m_uFlags |= 0xc;
      }
    }
    self->bRootColObj = false;
  }
  return 0;
}
}   // namespace f4m_141d73bc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
