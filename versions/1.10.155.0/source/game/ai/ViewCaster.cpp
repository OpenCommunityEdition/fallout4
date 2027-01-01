#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <cstdint>
#include "NiPoint3.h"
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <type_traits>

// @f4 0x1409ddad0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409ddae0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ddae0

// @f4 0x1409ddb20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409ddb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409ddb30

// @f4 0x1409ddc00
// ViewCasterUpdateData::ViewCasterUpdateData   viewcaster.cpp:113
namespace f4m_1409ddc10 {
class NiAVObject;
class HandleManager;

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0
};

class Actor
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>((uiFlags >> 17) & 0xF); }

    uint8_t unk000[0x130];
    uint32_t uiFlags;
};

class PlayerCharacter
{
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iHandle(arRhs.iHandle) {}

    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            Value = arValue;
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct ViewCasterData
{
    BSPointerHandle<TESObjectREFR> hActivatePickRef;
    BSPointerHandle<TESObjectREFR> hMagnetismRef;
    BSPointerHandle<TESObjectREFR> hTelekinesisPickRef;
    BSPointerHandle<TESObjectREFR> hDialoguePickRef;
    NiAVObject* pAVObject;
    NiAVObject* pShapeCastAVObject;
    uint32_t uiCollisionGroup;
};

struct ViewCasterUpdateData
{
    ViewCasterUpdateData(const ViewCasterData& arVCData);

    ViewCasterData CurrentVCData;
    bool PlayerShouldActivate;
    BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

extern PlayerCharacter* pPlayer_f;
Actor* GetAsActor(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x1409ddc10
ViewCasterUpdateData::ViewCasterUpdateData(const ViewCasterData& arVCData)
    : CurrentVCData(arVCData), PlayerShouldActivate(false)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrentVCData.hActivatePickRef, spRef);
    NiPointer<TESObjectREFR> spHeld = spRef;
    if (spHeld.m_pObject)
    {
        PlayerShouldActivate = pPlayer_f->CloseEnoughForPlayerToActivate(spHeld.m_pObject);
        Actor* pActor = GetAsActor(spHeld.m_pObject);
        if (pActor)
            eActorLifeState = pActor->GetLifeState();
        spHeld.m_pObject->DecRefCount();
    }
}
}   // namespace f4m_1409ddc10

// @f4 0x1409ddd40
// ViewCasterBase::ViewCasterBase   viewcaster.cpp:142
namespace f4m_1409ddd50 {
// The event source being constructed.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x5c];
    uint8_t    field5c;   // +0x5c
    uint8_t    pad05d[3];
    BSSpinLock field60;   // +0x60
};

// Initialises the event-source base.  src: reasoned name
extern "C" void BSTValueEventSource_ctor(Object* self);
// Initialises the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* lock);

// Constructs the event source and its lock.  src: reasoned name
Object* ViewCasterBase_ctor(Object* self)
{
    BSTValueEventSource_ctor(self);
    self->field5c = 0;
    *BSReadWriteLock_ctor(&self->field60);
    return self;
}
}   // namespace f4m_1409ddd50

// @f4 0x1409ddd70
// ViewCasterBase::~ViewCasterBase   viewcaster.cpp:147
namespace f4m_1409ddd80 {
extern const unsigned char DAT_142d115a8[];
extern const unsigned char DAT_142d115c0[];
extern unsigned __int64 DAT_145a5f750;

extern void BSTValueEventSource_ClearValue(void* a1);
extern void BSTEventSource_UnregisterSink(void* a1, void* a2);

// ViewCasterBase // src: PDB 1.10.155
struct ViewCasterBase
{
  const void* vftable;                 // +0x00  ViewCasterEvent.__vftable
  char gap0[0x30];                     // +0x08
  unsigned char optionalData;          // +0x38  OptionalValue.AlignedBuffer byte
  char gap1[0x07];                     // +0x39
  bool optionalHasValue;               // +0x40  OptionalValue.hasValue
  char gap2[0x1b];                     // +0x41
  bool pickContactPointHasValue;       // +0x5c  PickContactPoint.hasValue
  char gap3[0x20];                     // +0x5d
};

// ViewCasterBase::~ViewCasterBase // src: PDB 1.10.155
void ViewCasterBase_dtor(ViewCasterBase* this_ptr)
{
  if (this_ptr->pickContactPointHasValue)
    this_ptr->pickContactPointHasValue = false;

  this_ptr->vftable = DAT_142d115c0;

  if (DAT_145a5f750 != 0)
    BSTEventSource_UnregisterSink((void*)(DAT_145a5f750 + 0x10), this_ptr);

  BSTValueEventSource_ClearValue(this_ptr);

  if (this_ptr->optionalHasValue)
  {
    if (this_ptr->optionalData != 0)
      this_ptr->optionalData = 0;
    this_ptr->optionalHasValue = false;
  }

  this_ptr->vftable = DAT_142d115a8;
}
}   // namespace f4m_1409ddd80

// @f4 0x1409ddde0
// ViewCasterBase::QActivatePickRef   viewcaster.cpp:192
namespace f4m_1409dddf0 {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" uint32_t* ViewCasterBase_GetViewCasterDataRef(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x60];
    uint8_t m_kLock[8];  // 0x60
};

// src: reasoned name — a scoped lock.
struct Guard
{
    void* m_pLock;

    Guard(void* lock) : m_pLock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~Guard()
    {
        if (m_pLock)
            BSReadWriteLock_UnlockRead(m_pLock);
    }
};

// src: reasoned name — reads the current value under the lock.
uint32_t* ViewCasterBase_QActivatePickRef(Self* self, uint32_t* out)
{
    Guard guard(self->m_kLock);

    uint32_t* value = ViewCasterBase_GetViewCasterDataRef(self);
    *out = *value;

    return out;
}
}   // namespace f4m_1409dddf0

// @f4 0x1409dde40
// ViewCasterBase::QMagnetismRef   viewcaster.cpp:198
namespace f4m_1409dde50 {
// The value the inner lookup returns; the dword of interest is at +0x04.
// src: reasoned name
struct Result {
    uint32_t pad00;
    uint32_t field04;   // +0x04
};

// The object owning the spin lock at +0x60.  src: reasoned name
struct Object {
    uint8_t    pad000[0x60];
    BSSpinLock lock;    // +0x60
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" Result* ViewCasterBase_GetViewCasterDataRef(Object* self);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Reads the inner value under the object's lock.  src: reasoned name
uint32_t* ViewCasterBase_QMagnetismRef(Object* self, uint32_t* out)
{
    LockGuard guard(self->lock);

    Result* result = ViewCasterBase_GetViewCasterDataRef(self);
    uint32_t& value = result->field04;
    *out = value;

    return out;
}
}   // namespace f4m_1409dde50

// @f4 0x1409ddea0
// ViewCasterBase::QTelekinesisPickRef   viewcaster.cpp:204
namespace f4m_1409ddeb0 {
struct BSReadWriteLock_1409ddeb0
{
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1409ddeb0
{
    explicit BSAutoWriteLock_1409ddeb0(BSReadWriteLock_1409ddeb0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_1409ddeb0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_1409ddeb0* lock;
};

struct Entry_1409ddeb0
{
    char pad00[8];
    uint32_t value;
};

struct Owner_1409ddeb0
{
    char pad00[0x60];
    BSReadWriteLock_1409ddeb0 lock;

    Entry_1409ddeb0* ViewCasterBase_GetViewCasterDataRef() throw();
    uint32_t* ViewCasterBase_QTelekinesisPickRef(uint32_t* out);
};

uint32_t* Owner_1409ddeb0::ViewCasterBase_QTelekinesisPickRef(uint32_t* out)
{
    BSAutoWriteLock_1409ddeb0 guard(&lock);
    uint32_t* value = &ViewCasterBase_GetViewCasterDataRef()->value;
    *out = *value;
    return out;
}
}   // namespace f4m_1409ddeb0

// @f4 0x1409ddf00
// ViewCasterBase::ResetViewCaster   viewcaster.cpp:159
namespace f4m_1409ddf10 {
void BSSpinLock_Lock(BSSpinLock*, unsigned int) throw();
struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSReadWriteLock {
    unsigned int owner; unsigned int count;
    void BSReadWriteLock_LockForWrite() throw();
    void UnlockWrite() throw();
};
struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~WriteGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};
struct Mgr {
    char pad[0x40]; bool pending; char pad2[7]; BSSpinLock spin; char pad3[0xc]; bool active; char pad4[3]; BSReadWriteLock rw;
    void BSTValueEventSource_ClearValue() throw();
    void ViewCasterBase_ResetViewCaster();
};
void Mgr::ViewCasterBase_ResetViewCaster() {
    WriteGuard w(&rw);
    bool p;
    {
        ScopedSpinLock s(&spin);
        p = pending;
    }
    if (p) BSTValueEventSource_ClearValue();
    if (active) active = false;
}
}   // namespace f4m_1409ddf10

// @f4 0x1409de130
// ViewCasterBase::GetViewCasterDataRef   viewcaster.cpp:169
namespace f4m_1409de140 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);

extern uint64_t DAT_145a5f730;
extern uint64_t DAT_145a5f738;
extern uint32_t DAT_145a5f740;
extern uint32_t DAT_145a5f748;
extern uint32_t emptyDataSC;
extern uint32_t DAT_145a5f724;
extern uint32_t DAT_145a5f728;
extern uint32_t DAT_145a5f72c;
extern uint32_t BSUntypedPointerHandle_hNull;

struct Object_1409de140
{
    uint8_t unk00[0x08];       
    uint8_t unk08[0x38];       
    uint8_t flag40;            
    uint8_t unk41[0x07];       
    BSSpinLock lock;           
};

void* ViewCasterBase_GetViewCasterDataRef(Object_1409de140* object)
{
    if ((DAT_145a5f748 & 1) == 0)
    {
        DAT_145a5f748 |= 1;
        DAT_145a5f730 = 0;
        DAT_145a5f738 = 0;
        DAT_145a5f740 = 0;
        uint32_t value = BSUntypedPointerHandle_hNull;
        emptyDataSC = value;
        DAT_145a5f724 = value;
        DAT_145a5f728 = value;
        DAT_145a5f72c = value;
    }

    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);

    uint8_t flag = object->flag40;

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    void* result;
    if (flag != 0)
        result = object->unk08;
    else
        result = &emptyDataSC;

    return result;
}
}   // namespace f4m_1409de140

// @f4 0x1409e0390
// ViewCaster::IsCameraLookingAtTeammate   viewcaster.cpp:1007
namespace f4m_1409e03a0 {
template<class T>
class NiPointer {
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class TESObjectREFR {
public:
    uint8_t pad00[0xD0];
    NiPoint3 location;
};

class NiAVObject {
public:
    uint8_t pad00[0xA0];
    NiPoint3 worldTranslate;
};

extern "C" NiAVObject* AIProcess_GetHeadNode(AIProcess*);
extern "C" NiAVObject* AIProcess_GetTorsoNode(AIProcess*);

class Actor : public TESObjectREFR {
public:
    uint8_t padDC[0x300 - 0xDC];
    AIProcess* pCurrentProcess;

    bool GetCanDoFavor(bool abCheck) const;
    float GetHeight() const;
};

class PlayerCamera {
public:
    bool GetCameraPosition(NiPoint3& arPos, bool abUnk);
};

class PlayerCharacter : public Actor {
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

namespace ActorUtils {
    bool IsRobot(const TESObjectREFR& arRef);
}

extern PlayerCamera* DAT_1458ceb28;
extern NiPointer<PlayerCharacter> pPlayer;

class ViewCaster {
private:
    bool TargetPositionIsWithinCommandCone(const NiPoint3& arCamPos, const NiPoint3& arTargetPos) const;
    bool CheckConeWithZOffset(const NiPoint3& arCamPos, NiPoint3 aTargetPos, float afDeltaZ) const {
        aTargetPos.z += afDeltaZ;
        return TargetPositionIsWithinCommandCone(arCamPos, aTargetPos);
    }
    bool IsCameraLookingAtTeammate(const Actor* apTeammate) const;
};

// src: PC_PDB_2019 0x1409e03a0
bool ViewCaster::IsCameraLookingAtTeammate(const Actor* apTeammate) const {
    bool bResult = true;
    if (apTeammate && apTeammate->pCurrentProcess && apTeammate->GetCanDoFavor(true)) {
        NiPoint3 cameraPos;
        DAT_1458ceb28->GetCameraPosition(cameraPos, true);

        NiAVObject* p1 = AIProcess_GetHeadNode(apTeammate->pCurrentProcess);
        if (p1) {
            bResult = TargetPositionIsWithinCommandCone(cameraPos, p1->worldTranslate);
        }

        NiAVObject* p2 = AIProcess_GetTorsoNode(apTeammate->pCurrentProcess);
        bool bCheck2 = p2 &&
            ActorUtils::IsRobot(*apTeammate) &&
            (!p1 || pPlayer->CloseEnoughForPlayerToActivate(apTeammate));

        if (!bResult && bCheck2) {
            bResult = TargetPositionIsWithinCommandCone(cameraPos, p2->worldTranslate);
        }

        if (!p1 && !bCheck2) {
            bResult = CheckConeWithZOffset(cameraPos, apTeammate->location, apTeammate->GetHeight() * 0.75f);
        }
    }

    return bResult;
}
}   // namespace f4m_1409e03a0

// @f4 0x1409e0650
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1409e0660 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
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
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140060f60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1409e0660
void convexVsConvex_1409e0660(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140060f60
}   // namespace f4m_1409e0660

// @f4 0x1409e10b0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1409e10c0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1409e10c0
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
struct ChildCollection_1409e10c0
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
struct Shape_1409e10c0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1409e10c0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1409e10c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1409e10c0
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
struct Context_1409e10c0
{
    Context_1409e10c0(const Context_1409e10c0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1409e10c0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1409e10c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1409e10c0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1409e10c0* shape,
                         unsigned int key, ChildShape_1409e10c0* child, void** queryData);
};

struct Walker_1409e10c0
{
    void* dispatcher;                       // 0x00
    ChildListener_1409e10c0* listener;      // 0x08
    ChildShape_1409e10c0* childShape;       // 0x10
};

struct ChildData_1409e10c0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1409e10c0
{
    ChildData_1409e10c0 lower;
    ChildData_1409e10c0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1409e10c0* child, ChildData_1409e10c0* data, ChildData_1409e10c0* out0,
                   ChildData_1409e10c0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1409e10c0* walker, Query_1409e10c0* query, Context_1409e10c0* context,
                   const Filter_1409e10c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1409e10c0* walker, const Query_1409e10c0* query, const Context_1409e10c0* context,
                   const Filter_1409e10c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1409e10c0* shape = (Shape_1409e10c0*)query->shape;
    ChildCollection_1409e10c0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1409e10c0 data;
        children->GetChild(i, &data);
        ChildShape_1409e10c0* child = walker->childShape;
        ChildBounds_1409e10c0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1409e10c0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1409e10c0 childQuery = *query;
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
}   // namespace f4m_1409e10c0

// @f4 0x1409e12f0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1409e1300 {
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
        const int newSize = m_size + numBits;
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

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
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
}   // namespace f4m_1409e1300

// @f4 0x1409e1630
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1409e1640 {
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
}   // namespace f4m_1409e1640

// @f4 0x1409e2280
// <lambda_799fa35f214138dfc9c183d65c7169ee>::operator()   aiprocess.h:1380
namespace f4m_1409e2290 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_799fa35f_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_1409e2290

// @f4 0x1409e22b0
// <lambda_f4ea12b084305d2f9e5177efc228c823>::operator()   aiprocess.h:1395
namespace f4m_1409e22c0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_f4ea12b0_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_1409e22c0

// @f4 0x1409e2320
// `anonymous namespace'::IsPreferrablePickTarget   viewcaster.cpp:231
namespace f4m_1409e2330 {
bool TESContainer_ContainerCanHoldForm(void* object);  // the test

// src: reasoned name. True when the first object passes 0x14014f2a0 and the second does not.
bool IsPreferrablePickTarget_f(void* first, void* second)
{
    if (TESContainer_ContainerCanHoldForm(first) && !TESContainer_ContainerCanHoldForm(second)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1409e2330

// @f4 0x1409e2370
// <lambda_49e2f1dbbcdf7e5499af25fc9d483a96>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409e2380 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_49e2f1db_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e2380

// @f4 0x1409e23f0
// <lambda_eb40c8840bb5ea05d6cae06c9a05ffb9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409e2400 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_eb40c884_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e2400

// @f4 0x1409e2470
// <lambda_c2f13101f5d10ee76e8b789113c48de7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409e2480 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c2f13101_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e2480

// @f4 0x1409e2500
// <lambda_4d2f84cfbd2567b595964ef6663e766b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409e2510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2f84cf_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409e2510

// @f4 0x1409e2550
// <lambda_4d2f84cfbd2567b595964ef6663e766b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409e2560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2f84cf(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409e2560

// @f4 0x1409e25d0
// <lambda_add2af96ed75527ff94d3cd76353bf51>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409e25e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_add2af96_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409e25e0

// @f4 0x1409e25f0
// <lambda_add2af96ed75527ff94d3cd76353bf51>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409e2600 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_add2af96(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409e2600

// @f4 0x1409e2660
// <lambda_afd38710e60dc6f657ea84b838e87fe6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409e2670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afd38710_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409e2670

// @f4 0x1409e26b0
// <lambda_afd38710e60dc6f657ea84b838e87fe6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409e26c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afd38710(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409e26c0

// @f4 0x1409e2750
// <lambda_fa8759286bf5275db830eecd3b309493>::operator()   aiprocess.h:1441
namespace f4m_1409e2760 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fa875928_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409e2760

// @f4 0x1409e2790
// <lambda_4cb1c43f3668713d1de795996e5fecb0>::operator()   aiprocess.h:1453
namespace f4m_1409e27a0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_4cb1c43f_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_1409e27a0

// @f4 0x1409e27d0
// <lambda_6ef69c79c83e13ff30c5b0fa3854875e>::operator()   aiprocess.h:1441
namespace f4m_1409e27e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6ef69c79_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409e27e0

// @f4 0x1409e2800
// ConditionalClearValue<BSTValueEventSource<ViewCasterUpdateEvent> >   bstoptional.h:106
namespace f4m_1409e2810 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x40 under its spin lock at +0x48.
struct LockedReadyOwner_48_40 {
    char unk000[0x40];
    bool ready;  // 40
    char unk041[0x7];
    BSSpinLock lock;  // 48
};

void BSTValueEventSource_ClearValue(LockedReadyOwner_48_40* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool ConditionalClearValue_f(LockedReadyOwner_48_40* owner, int32_t check)
{
    if (check) {
        bool ready;
        {
            BSAutoSpinLock locker(&owner->lock);
            ready = owner->ready;
        }
        if (!ready) {
            return false;
        }
    }
    BSTValueEventSource_ClearValue(owner);
    return true;
}
}   // namespace f4m_1409e2810

// @f4 0x1409e28f0
// Find<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent   bstarrayalg.h:197
namespace f4m_1409e2900 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e2900

// @f4 0x1409e2940
// Find<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *>   bstarrayalg.h:220
namespace f4m_1409e2950 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e2950

// @f4 0x1409e2990
// Find<BSTEventSink<ViewCasterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *,BSTEventSink<ViewCasterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ViewCasterUpdateEvent> *>   bstarrayalg.h:197
namespace f4m_1409e29a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e29a0

// @f4 0x1409e29e0
// Find<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ViewCasterUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_1409e29f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409e29f0

// @f4 0x1409e2a30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1409e2a40 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a5f760;   // the static object
extern LazyResult* DAT_145a5f750;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a5f750) {
        DAT_145a5f750 = BSTGlobalEvent_EventSource_ctor(&DAT_145a5f760, argument);
    }
}
}   // namespace f4m_1409e2a40

// @f4 0x1409e2a60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_1409e2a70 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a5f7d0;   // the static object
extern LazyResult* DAT_145a5f758;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a5f758) {
        DAT_145a5f758 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a5f7d0, argument);
    }
}
}   // namespace f4m_1409e2a70

// @f4 0x1409e2a90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpda   bstsingleton.h:111
namespace f4m_1409e2aa0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a5f760;   // the static object
extern LazyResult* DAT_145a5f750;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a5f750) {
        DAT_145a5f750 = BSTGlobalEvent_EventSource_ctor(&DAT_145a5f760, argument);
    }
}
}   // namespace f4m_1409e2aa0

// @f4 0x1409e2ac0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> > > >::InitSDM<BSTGlobalEvent::Kill   bstsingleton.h:111
namespace f4m_1409e2ad0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a5f7d0;   // the static object
extern LazyResult* DAT_145a5f758;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a5f758) {
        DAT_145a5f758 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a5f7d0, argument);
    }
}
}   // namespace f4m_1409e2ad0

// @f4 0x1409e2af0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTEventSink<BSTValueRequestEvent<ViewCasterUpdate   bstarrayalg.h:305
namespace f4m_1409e2b00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e2b00

// @f4 0x1409e2b50
// IsInArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *>   bstarrayalg.h:310
namespace f4m_1409e2b60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e2b60

// @f4 0x1409e2bb0
// IsInArray<BSTEventSink<ViewCasterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *,BSTEventSink<ViewCasterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ViewCasterUpdateEvent>   bstarrayalg.h:305
namespace f4m_1409e2bc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e2bc0

// @f4 0x1409e2c10
// IsInArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ViewCasterUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_1409e2c20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1409e2c20

// @f4 0x1409e2c70
// BSTGlobalEvent::Notify<ViewCasterUpdateEvent>   bstglobalevent.h:86
namespace f4m_1409e2c80 {
// BSTGlobalEvent_Notify: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a5f758;
extern "C" char DAT_145a5f7d0;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a5f758;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a5f7d0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a5f758 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_1409e2c80

// @f4 0x1409e2cc0
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ViewCasterUpdateEvent> >   bstglobalevent.h:58
namespace f4m_1409e2cd0 {
// BSTGlobalEvent_RegisterSink: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a5f750;
extern "C" char DAT_145a5f760;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void*, void*);
extern "C" void BSTEventSource_RegisterSink(void*, void*);

void BSTGlobalEvent_RegisterSink(void* self) {
    void* p = DAT_145a5f750;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor(&DAT_145a5f760, (char*)DAT_1458cec18 + 0x10);
        DAT_145a5f750 = p;
    }
    BSTEventSource_RegisterSink((char*)p + 0x10, self);
}
}   // namespace f4m_1409e2cd0

// @f4 0x1409e2d30
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1409e2d40 {
struct hkVector4_1409e2d40
{
    __m128 m_quad;
};

struct hkTransform_1409e2d40
{
    hkVector4_1409e2d40 m_col0;
    hkVector4_1409e2d40 m_col1;
    hkVector4_1409e2d40 m_col2;
    hkVector4_1409e2d40 m_translation;
};

struct QueryFilterData_1409e2d40
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1409e2d40 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1409e2d40 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1409e2d40 m_earlyOutHitFraction;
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
                   const QueryFilterData_1409e2d40* queryFilterData, void* targetShape, hkTransform_1409e2d40* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1409e2d40* targetFilterData, void* queryInfo, const hkTransform_1409e2d40* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1409e2d40 targetToQuery;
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
}   // namespace f4m_1409e2d40

// @f4 0x1409e2ec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1409e2ed0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1409e2ed0

// @f4 0x1409e2ee0
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1409e2ef0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1409e2ef0

// @f4 0x1409e2f30
// BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >   bstevent.h:126
namespace f4m_1409e2f40 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1409e2f40 {
public:
    BSTEventSource_1409e2f40();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1409e2f40::BSTEventSource_1409e2f40() : notifying(false)
{
}
}   // namespace f4m_1409e2f40

// @f4 0x1409e2fa0
// BSTEventSource<ViewCasterUpdateEvent>::BSTEventSource<ViewCasterUpdateEvent>   bstevent.h:126
namespace f4m_1409e2fb0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1409e2fb0 {
public:
    BSTEventSource_1409e2fb0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1409e2fb0::BSTEventSource_1409e2fb0() : notifying(false)
{
}
}   // namespace f4m_1409e2fb0

// @f4 0x1409e3290
// BSTValueEventSource<ViewCasterUpdateEvent>::BSTValueEventSource<ViewCasterUpdateEvent>   bstvalueevent.h:323
namespace f4m_1409e32a0 {
extern "C" void* DAT_142d115c0[];
extern "C" uint8_t* DAT_145a5f750;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a5f760[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_1409e32a0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_1409e32a0() : owningThread(0), lockCount(0) {}
};

struct PadBase_1409e32a0 {
    uint8_t pad00[0x38];
    uint8_t flag;
    PadBase_1409e32a0() { flag = 0; }
};

struct EventSink_1409e32a0 {
    void* vtbl;
    EventSink_1409e32a0() { vtbl = DAT_142d115c0; }
};

struct EventSource_1409e32a0 : EventSink_1409e32a0, PadBase_1409e32a0 {
    uint8_t pad_mid[0x7];
    LockFields_1409e32a0 lock;
    EventSource_1409e32a0();
};

// Constructs the 7_BSTValueEventSource_VViewCasterUpdateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_1409e32a0::EventSource_1409e32a0()
{
    if (!DAT_145a5f750) {
        DAT_145a5f750 = BSTGlobalEvent_EventSource_ctor(DAT_145a5f760, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink(DAT_145a5f750 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_1409e32a0

// @f4 0x1409e3570
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409e3580 {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409e3580

// @f4 0x1409e35b0
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409e35c0 {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkViewCasterUpdateEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409e35c0

// @f4 0x1409e3620
// BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::~BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >
namespace f4m_1409e3630 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1409e3630

// @f4 0x1409e36c0
// BSTEventSource<ViewCasterUpdateEvent>::~BSTEventSource<ViewCasterUpdateEvent>
namespace f4m_1409e36d0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1409e36d0

// @f4 0x1409e3850
// BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource<ViewCasterUpdateEvent>   bstvalueevent.h:343
namespace f4m_1409e3860 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned char u38;
	char pad39[0x7];
	unsigned char u40;
};

extern unsigned __int64 DAT_145a5f750;
extern void* DAT_142d115c0[];
extern void* DAT_142d115a8[];
void BSTEventSource_UnregisterSink(unsigned __int64, Object*);
void BSTValueEventSource_ClearValue(Object*);

void BSTValueEventSource_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d115c0;
	unsigned __int64 v0 = DAT_145a5f750;
	if (v0)
	{
	BSTEventSource_UnregisterSink(v0 + 0x10, apThis);
	}
	BSTValueEventSource_ClearValue(apThis);
	if (apThis->u40)
	{
	if (apThis->u38)
	{
	apThis->u38 = 0;
	}
	apThis->u40 = 0;
	}
	apThis->pVtable = DAT_142d115a8;
}
}   // namespace f4m_1409e3860

// @f4 0x1409e38b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::~EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >
namespace f4m_1409e38c0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a5f750;

struct EventSource1409e38c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38c0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a5f750 = NULL;
}
}   // namespace f4m_1409e38c0

// @f4 0x1409e38e0
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::~EventSource<ViewCasterUpdateEvent>
namespace f4m_1409e38f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a5f758;

struct EventSource1409e38f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38f0::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a5f758 = NULL;
}
}   // namespace f4m_1409e38f0

// @f4 0x1409e3970
// hkRefPtr<hknpSphereShape>::operator=   hkrefptr.inl:109
namespace f4m_1409e3980 {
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
}   // namespace f4m_1409e3980

// @f4 0x1409e3a30
// ViewCasterUpdateData::operator=
namespace f4m_1409e3a40 {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    void Reset()
    {
        if (engaged)
            engaged = false;
    }

    Optional& operator=(const Optional& other)
    {
        if (&other != this)
        {
            if (other.engaged)
            {
                if (engaged)
                {
                    value = other.value;
                }
                else
                {
                    value = other.value;
                    engaged = true;
                }
            }
            else
            {
                Reset();
            }
        }
        return *this;
    }
};

struct SnapshotData
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
    Optional<uint32_t> unk2C;

    SnapshotData& ViewCasterUpdateData_op_assign(const SnapshotData& other);
};

SnapshotData& SnapshotData::ViewCasterUpdateData_op_assign(const SnapshotData& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk28 = other.unk28;
    unk2C = other.unk2C;
    return *this;
}
}   // namespace f4m_1409e3a40

// @f4 0x1409e3aa0
// BSTArrayConstIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator!=   bstarray.inl:1595
namespace f4m_1409e3ab0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1409e3ab0

// @f4 0x1409e3ab0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_1409e3ac0 {
// BSTArray_op_at: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1409e3ac0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at(uint32_t a_index);
};

uint64_t* Object_1409e3ac0::BSTArray_op_at(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1409e3ac0

// @f4 0x1409e3ac0
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_1409e3ad0 {
// BSTArray_op_at_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1409e3ad0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_2(uint32_t a_index);
};

uint64_t* Object_1409e3ad0::BSTArray_op_at_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1409e3ad0

// @f4 0x1409e3ad0
// BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator*   bstarray.inl:1707
namespace f4m_1409e3ae0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArrayIterator_op_times(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1409e3ae0

// @f4 0x1409e3ae0
// BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator++   bstarray.inl:1729
namespace f4m_1409e3af0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1409e3af0

// @f4 0x1409e3af0
// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *>::operator()   bstarrayalg.h:184
namespace f4m_1409e3b00 {
bool ArrayEqualFunctor_op_call(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1409e3b00

// @f4 0x1409e3b00
// ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *,BSTEventSink<ViewCasterUpdateEvent> *>::operator()   bstarrayalg.h:184
namespace f4m_1409e3b10 {
bool ArrayEqualFunctor_op_call_2(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1409e3b10

// @f4 0x1409e3b10
// BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> >::`scalar deleting destructor'
namespace f4m_1409e3b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d115a8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d115a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409e3b20

// @f4 0x1409e3b60
// BSTValueEventSource<ViewCasterUpdateEvent>::`scalar deleting destructor'
namespace f4m_1409e3b70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

class ViewCasterUpdateEvent;

struct EventSourceOwner
{
    uint8_t unk00[0x10];
    uint64_t sinkList;
};
extern EventSourceOwner* DAT_145a5f750;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSTEventSource_UnregisterSink(void* sinkList, void* sink) throw();

template <class T>
class BSTValueRequestEvent
{
public:
    T* value;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& event) = 0;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    bool hasPending;
    uint8_t unk39[7];
    bool hasValue;

    virtual ~BSTValueEventSource();
    virtual void ProcessEvent(const BSTValueRequestEvent<T>& event) {}
};

void BSTValueEventSource_ClearValue(void* source) throw();

template <class T>
BSTValueEventSource<T>::~BSTValueEventSource()
{
    if (DAT_145a5f750)
    {
        BSTEventSource_UnregisterSink(&DAT_145a5f750->sinkList, this);
    }
    BSTValueEventSource_ClearValue(this);
    if (hasValue)
    {
        if (hasPending)
        {
            hasPending = false;
        }
        hasValue = false;
    }
}

BSTValueEventSource<ViewCasterUpdateEvent>* BSTValueEventSource_scalar_deleting_destructor(BSTValueEventSource<ViewCasterUpdateEvent>* source, unsigned int flags)
{
    source->BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, source, false);
    }
    return source;
}
}   // namespace f4m_1409e3b70

// @f4 0x1409e3c00
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::`scalar deleting destructor'
namespace f4m_1409e3c10 {
extern void* DAT_145a5f750;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a5f750 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409e3c10

// @f4 0x1409e3c70
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::`scalar deleting destructor'
namespace f4m_1409e3c80 {
extern void* DAT_145a5f758;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a5f758 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409e3c80

// @f4 0x1409e3ce0
// ViewCasterUpdateData::`scalar deleting destructor'
namespace f4m_1409e3cf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x30.
struct OptionalHolderF30 {
    char unk00[0x30];
    bool present;  // 30
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF30* ViewCasterUpdateData_scalar_deleting_destructor(OptionalHolderF30* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409e3cf0

// @f4 0x1409e3d30
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409e3d40 {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the pointer at item to the end of the array and returns its index, or 0xFFFFFFFF when it could not grow.
uint32_t BSTArray_Add_3(PointerArray* array, void* const* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_1409e3d40

// @f4 0x1409e3d90
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409e3da0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1409e3da0

// @f4 0x1409e3df0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409e3e00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409e3e00

// @f4 0x1409e3e30
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409e3e40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409e3e40

// @f4 0x1409e3fb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409e3fc0 {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409e3fc0

// @f4 0x1409e3fe0
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409e3ff0 {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409e3ff0

// @f4 0x1409e4050
// BSTValueEventSource<ViewCasterUpdateEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_1409e4060 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent(void* object);

struct StateHolder_1409e4060 {
    uint8_t unk000[0x38];
    uint8_t innerFlag;
    uint8_t unk039[0x07];
    uint8_t outerFlag;
    uint8_t unk041[0x07];
    BSSpinLock lock;
};

void BSTValueEventSource_ClearValue(StateHolder_1409e4060* holder)
{
    BSSpinLock* lock = &holder->lock;
    BSSpinLock_Lock(lock, 0);

    if (holder->outerFlag != 0)
    {
        if (holder->innerFlag != 0)
            holder->innerFlag = 0;
        holder->outerFlag = 0;
    }

    BSTValueEventSource_BroadcastEvent(holder);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1409e4060

// @f4 0x1409e4250
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1409e4260 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* g_145a5f750;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton::KillSDM()
{
    if (g_145a5f750) {
        g_145a5f750->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        g_145a5f750 = nullptr;
    }
}
}   // namespace f4m_1409e4260

// @f4 0x1409e4280
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1409e4290 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* g_145a5f758;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton::KillSDM()
{
    if (g_145a5f758) {
        g_145a5f758->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        g_145a5f758 = nullptr;
    }
}
}   // namespace f4m_1409e4290

// @f4 0x1409e42b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpda   bstsingleton.h:128
namespace f4m_1409e42c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* g_145a5f750;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase::KillSDM()
{
    if (g_145a5f750) {
        g_145a5f750->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        g_145a5f750 = nullptr;
    }
}
}   // namespace f4m_1409e42c0

// @f4 0x1409e42e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1409e42f0 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* g_145a5f758;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase::KillSDM()
{
    if (g_145a5f758) {
        g_145a5f758->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        g_145a5f758 = nullptr;
    }
}
}   // namespace f4m_1409e42f0

// @f4 0x1409e4310
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409e4320 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409e4320

// @f4 0x1409e4340
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409e4350 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409e4350

// @f4 0x1409e4370
// BSTEventSource<ViewCasterUpdateEvent>::Notify   bstevent.h:207
namespace f4m_1409e4380 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409e4380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1409e4380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1409e4380;
class Unknown1409e4380;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1409e4380 {
public:
    virtual ~UnknownSink1409e4380();
    virtual int ProcessEvent(const UnknownEvent1409e4380* event, Unknown1409e4380* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1409e4380 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1409e4380*> sinks;
    BSTArray<UnknownSink1409e4380*> pendingRegisters;
    BSTArray<UnknownSink1409e4380*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1409e4380* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1409e4380::BSTEventSource_Notify(const UnknownEvent1409e4380* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1409e4380

// @f4 0x1409e46d0
// BSTValueEventSource<ViewCasterUpdateEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_1409e46e0 {
struct SpinLock
{
    long owner;
    volatile long count;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    SpinLock* lock;

    void Enter(SpinLock* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct StoredRequest
{
    uint32_t sourceId;
    uint32_t targetId;
    uint32_t type;
    uint32_t flags;
    const void* source;
    const void* target;
    uint32_t priority;
    __declspec(align(8)) bool queued;
    uint32_t overridePriority;
    bool hasOverride;

    StoredRequest() {}

    explicit StoredRequest(const StoredRequest& request)
        : sourceId(request.sourceId), targetId(request.targetId),
          type(request.type), flags(request.flags), source(request.source),
          target(request.target), priority(request.priority), queued(request.queued),
          hasOverride(false)
    {
        if (request.hasOverride)
        {
            overridePriority = request.overridePriority;
            hasOverride = true;
        }
    }
};

struct RequestSnapshot
{
    StoredRequest request;
    bool active;

    RequestSnapshot() : active(false) {}

    explicit RequestSnapshot(const StoredRequest& source)
        : request(source), active(true) {}
};
struct RequestSink;
struct SinkDispatch
{
    void (*destroy)(RequestSink*);
    void (*receive)(RequestSink*, const RequestSnapshot*, uint32_t);
};
struct RequestSink
{
    const SinkDispatch* dispatch;
};

struct RequestState
{
    void* dispatch;
    StoredRequest request;
    bool active;
    __declspec(align(8)) SpinLock lock;

    uint32_t BSTValueEventSource_ProcessEvent(RequestSink* const& output);
};

uint32_t RequestState::BSTValueEventSource_ProcessEvent(RequestSink* const& output)
{
    ScopedLock guard;
    guard.Enter(&lock);
    RequestSink* sink = output;
    if (active)
    {
        RequestSnapshot snapshot(request);
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    else
    {
        RequestSnapshot snapshot;
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    guard.Leave();
    return 0;
}
}   // namespace f4m_1409e46e0

// @f4 0x1409e47b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_1409e47c0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
struct BSTValueRequestEvent;
struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* g_145a5f750;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a5f750) {
        g_145a5f750->~EventSource();
        g_145a5f750 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1409e47c0

// @f4 0x1409e47f0
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_1409e4800 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >* g_145a5f758;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a5f758) {
        g_145a5f758->~EventSource();
        g_145a5f758 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1409e4800

// @f4 0x1409e4920
// BSTValueEventSource<ViewCasterUpdateEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_1409e4930 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x40 guarded by the lock at +0x48.
struct LockedFlagF40L48 {
    char unk00[0x40];
    bool flag;            // 40
    char pad[0x7];
    BSSpinLock lock;      // 48
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagF40L48* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_1409e4930

// @f4 0x1409e4aa0
// BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::RegisterSink   bstevent.h:131
namespace f4m_1409e4ab0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_1409e4ab0

// @f4 0x1409e4c50
// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1409e4c60 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1409e4c60

// @f4 0x1409e4cb0
// BSTArray<BSTEventSink<ViewCasterUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1409e4cc0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1409e4cc0

// @f4 0x1409e4d10
// BSTOptional<ViewCasterUpdateData>::SetValue   bstoptional.h:242
namespace f4m_1409e4d20 {
struct OptInt1409e4d20 {
    int32_t value;   // 00
    bool engaged;    // 04
    OptInt1409e4d20(const OptInt1409e4d20& o) : engaged(false)
    {
        if (o.engaged) {
            new (&value) int32_t(o.value);
            engaged = true;
        }
    }
};

struct Data1409e4d20 {
    uint32_t a, b, c, d;  // 00
    uint64_t e;           // 10
    uint64_t f;           // 18
    uint32_t g;           // 20
    uint32_t pad24;
    uint8_t h;            // 28
    OptInt1409e4d20 opt;  // 2c
    Data1409e4d20(const Data1409e4d20& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), opt(o.opt) {}
};

struct Optional1409e4d20 {
    Data1409e4d20 data;   // 00
    bool engaged;         // 38
    void BSTOptional_SetValue(const Data1409e4d20& value);
};

void ViewCasterUpdateData_op_assign(Optional1409e4d20* self, const Data1409e4d20& value);

void Optional1409e4d20::BSTOptional_SetValue(const Data1409e4d20& value)
{
    if (engaged) {
        ViewCasterUpdateData_op_assign(this, value);
        return;
    }
    new (&data) Data1409e4d20(value);
    engaged = true;
}
}   // namespace f4m_1409e4d20

// @f4 0x1409e4d70
// BSTOptional<NiPoint3>::SetValue   bstoptional.h:242
namespace f4m_1409e4d80 {
void BSTOptional_SetValue_2(char* self, const float* val) {
    float* dst = (float*)self;
    if (self[0xC]) {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
    } else {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
        self[0xC] = 1;
    }
}
}   // namespace f4m_1409e4d80

// @f4 0x1409e4d90
// BSTOptional<enum ACTOR_LIFE_STATE>::SetValue   bstoptional.h:258
namespace f4m_1409e4da0 {
uint32_t BSTOptional_SetValue_3(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    if (value1 != 0) {
        return value2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x4) = 1;
    return value2;
}
}   // namespace f4m_1409e4da0

// @f4 0x1409e4da0
// BSTOptional<enum ACTOR_LIFE_STATE>::SetValue   bstoptional.h:242
namespace f4m_1409e4db0 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_SetValue_4(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace f4m_1409e4db0

// @f4 0x1409e4db0
// BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_1409e4dc0 {
enum ACTOR_LIFE_STATE
{
	ACTOR_LIFE_STATE_ALIVE = 0
};

template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (!hasValue)
			return 0;
		return Value().IsEqual(arValue);
	}

	void CopyFrom(const BSTOptional& arOther)
	{
		hasValue = false;
		if (arOther.hasValue)
		{
			T* pValue = &Value();
			*pValue = arOther.Value();
			hasValue = true;
		}
	}

	bool SetValueIfDifferent(const T& arValue);

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

struct ViewCasterData
{
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t unk0C;
	uint64_t unk10;
	uint64_t unk18;
	uint32_t unk20;
};

struct ViewCasterUpdateData
{
	ViewCasterUpdateData& operator=(const ViewCasterUpdateData& arOther);

	int IsEqual(const ViewCasterUpdateData& arOther) const
	{
		if (PlayerShouldActivate != arOther.PlayerShouldActivate)
			return 0;
		if (eActorLifeState.hasValue != arOther.eActorLifeState.hasValue)
			return 0;
		if (eActorLifeState.hasValue && eActorLifeState.Value() != arOther.eActorLifeState.Value())
			return 0;
		if (CurrentVCData.unk00 != arOther.CurrentVCData.unk00 || CurrentVCData.unk04 != arOther.CurrentVCData.unk04 ||
			CurrentVCData.unk08 != arOther.CurrentVCData.unk08 || CurrentVCData.unk0C != arOther.CurrentVCData.unk0C ||
			CurrentVCData.unk10 != arOther.CurrentVCData.unk10 || CurrentVCData.unk18 != arOther.CurrentVCData.unk18 ||
			CurrentVCData.unk20 != arOther.CurrentVCData.unk20)
			return 0;
		return 1;
	}

	void CopyFrom(const ViewCasterUpdateData& arOther)
	{
		CurrentVCData.unk00 = arOther.CurrentVCData.unk00;
		CurrentVCData.unk04 = arOther.CurrentVCData.unk04;
		CurrentVCData.unk08 = arOther.CurrentVCData.unk08;
		CurrentVCData.unk0C = arOther.CurrentVCData.unk0C;
		CurrentVCData.unk10 = arOther.CurrentVCData.unk10;
		CurrentVCData.unk18 = arOther.CurrentVCData.unk18;
		CurrentVCData.unk20 = arOther.CurrentVCData.unk20;
		PlayerShouldActivate = arOther.PlayerShouldActivate;
		eActorLifeState.CopyFrom(arOther.eActorLifeState);
	}

	ViewCasterData CurrentVCData;
	bool PlayerShouldActivate;
	BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

// src: PC_PDB_2019 0x1409e4dc0
template <>
bool BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent(const ViewCasterUpdateData& arValue)
{
	uint8_t bSame = HasEqualValue(arValue);
	bool bDifferent = bSame == 0;
	if (bDifferent)
	{
		if (hasValue)
		{
			Value() = arValue;
		}
		else
		{
			Value().CopyFrom(arValue);
			hasValue = true;
		}
	}
	return bDifferent;
}
}   // namespace f4m_1409e4dc0

// @f4 0x1409e4ea0
// BSTValueEventSource<ViewCasterUpdateEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_1409e4eb0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x48.
struct LockedValueOwner48 {
    void* vtable;          // 00
    char value[0x40];      // 08
    BSSpinLock lock;       // 48
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent(LockedValueOwner48* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwner48* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace f4m_1409e4eb0

// @f4 0x1409e4f30
// BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_1409e4f40 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1409e4f40

// @f4 0x142a74ad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a74ae0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a74ae0

// @f4 0x142a74b00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a74b10 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a74b10

// @f4 0x142a74b10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a74b20 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a74b20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a74b20

// @f4 0x142a74b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a74b70 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a74b70

// @f4 0x142a74b70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a74b80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a74b80

// @f4 0x142a74b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a74b90 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a74b90

// @f4 0x142a74b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a74ba0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a74ba0

// @f4 0x142a74ba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a74bb0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a74bb0

// @f4 0x142a74bb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a74bc0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a74bc0

// @f4 0x142a74bc0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a74bd0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a74bd0

// @f4 0x142a74be0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142a74bf0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142a74bf0

// @f4 0x142a74c00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a74c10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a74c10

// @f4 0x142a74c20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a74c30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a74c30

// @f4 0x142a74e50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a74e60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a74e60

// @f4 0x142a74f50
// `dynamic initializer for 'fMaxActivateHeadingDiff_G''   viewcaster.cpp:74
namespace f4m_142a74f60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DAT_143758e38;
extern float DEG_180_f;
extern unsigned char fMaxActivateHeadingDiff_G_f[];
void SettingT_InitCollection(float);
void atexit_f(void (*)());
void destroy_fMaxActivateHeadingDiff_G();

void init_fMaxActivateHeadingDiff_G()
{
    DAT_143758e38 = DEG_180_f;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection(DEG_180_f);
    SettingT_pCollection->vf1(fMaxActivateHeadingDiff_G_f);
    etMemContextS = value;
    atexit_f(destroy_fMaxActivateHeadingDiff_G);
}
}   // namespace f4m_142a74f60

// @f4 0x142a74fd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a74fe0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a74fe0

// @f4 0x142a74ff0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a75000 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a75000

// @f4 0x142a75010
// `dynamic initializer for 'fMinTerminalActivateDotProduct''   viewcaster.cpp:77
namespace f4m_142a75020 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DEG_TO_RAD;
extern float DAT_143758e68;
extern unsigned char fMinTerminalActivateDotProduct_f[];
void SettingT_InitCollection();
void atexit_f(void (*)());
float sinf(float);
void destroy_fMinTerminalActivateDotProduct();

void init_fMinTerminalActivateDotProduct()
{
    DAT_143758e68 = sinf(DEG_TO_RAD * 3e+01f);
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->vf1(fMinTerminalActivateDotProduct_f);
    etMemContextS = value;
    atexit_f(destroy_fMinTerminalActivateDotProduct);
}
}   // namespace f4m_142a75020

// @f4 0x142a750a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a750b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a750b0

// @f4 0x142a750c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a750d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a750d0

// @f4 0x142a75270
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a75280 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5f714;
extern float DAT_145a5f718;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5f714 = fBS2HkScaleSC_f;
	DAT_145a5f718 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a75280

// @f4 0x142a752a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a752b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5f704;
extern float DAT_145a5f708;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5f704 = fHk2BSScaleSC;
	DAT_145a5f708 = fHk2BSScaleSC;
}
}   // namespace f4m_142a752b0

// @f4 0x142bc6820
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc6830 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc6830

// @f4 0x142bc6880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc6890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc6890

// @f4 0x142bc6890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc68a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc68a0

// @f4 0x142bc68a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc68b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc68b0

// @f4 0x142bc68b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc68c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc68c0

// @f4 0x142bc68c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bc68d0

// @f4 0x142bc68d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc68e0

// @f4 0x142bc6aa0
// `dynamic atexit destructor for 'fMaxActivateHeadingDiff_G''
namespace f4m_142bc6ab0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxActivateHeadingDiff:Interface".
extern SettingT<INISettingCollection> fMaxActivateHeadingDiff_G_f;

// Exit-time destructor of the INI setting "fMaxActivateHeadingDiff:Interface".  src: STRING "fMaxActivateHeadingDiff:Interface" (the setting's key)
void DestroyINISetting_fMaxActivateHeadingDiff_Interface()
{
    fMaxActivateHeadingDiff_G_f.~SettingT();
}
}   // namespace f4m_142bc6ab0

// @f4 0x142bc6ae0
// `dynamic atexit destructor for 'fMinTerminalActivateDotProduct''
namespace f4m_142bc6af0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinTerminalActivateDotProduct:Gameplay".
extern SettingT<INISettingCollection> fMinTerminalActivateDotProduct_f;

// Exit-time destructor of the INI setting "fMinTerminalActivateDotProduct:Gameplay".  src: STRING "fMinTerminalActivateDotProduct:Gameplay" (the setting's key)
void DestroyINISetting_fMinTerminalActivateDotProduct_Gameplay()
{
    fMinTerminalActivateDotProduct_f.~SettingT();
}
}   // namespace f4m_142bc6af0
