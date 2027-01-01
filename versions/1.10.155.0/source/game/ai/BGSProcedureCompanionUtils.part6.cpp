#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140837580
// CompanionWarpUtil::UpdateTrackerAndCheckIfReadyToRun   bgsprocedurecompanionutils.cpp:126
namespace f4m_140837590 {
// src: reasoned name. A 16-bit use count at +8.
struct HalfWordCounter {
    char unk00[8];
    uint16_t count;  // 08
};

// src: reasoned name. Whether the count was already zero; otherwise takes one off it.
bool CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(HalfWordCounter* counter)
{
    uint16_t count = counter->count;
    bool empty = count == 0;
    if (count) {
        counter->count = count - 1;
    }
    return empty;
}
}   // namespace f4m_140837590

// @f4 0x1408375a0
// CompanionWarpUtil::ProcessPathFailureWarpRequest   bgsprocedurecompanionutils.cpp:141
namespace f4m_1408375b0 {
struct Actor;
struct MovementContext;

struct MovementProbe
{
    uint32_t flags;
    uint16_t elapsedSamples;
    uint16_t sampleInterval;

    bool CompanionWarpUtil_ProcessPathFailureWarpRequest(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate);
};

extern bool DAT_14374d0a8;
extern float DAT_14374d120;
bool TESObjectREFR_GetInterior(Actor* actor);
void MakeRearOffsetVector_f(__m128* direction, Actor* actor, float timeStep);
bool CompanionWarpUtil_ProcessWarpRequestInternal(MovementProbe* probe, MovementContext* context, Actor* actor,
                   const __m128* direction, bool allowUpdate);

bool MovementProbe::CompanionWarpUtil_ProcessPathFailureWarpRequest(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate)
{
    ++elapsedSamples;
    if (elapsedSamples >= sampleInterval && DAT_14374d0a8)
    {
        const float adjustedTime = TESObjectREFR_GetInterior(actor) ? DAT_14374d120 * timeStep : timeStep;
        __m128 direction;
        MakeRearOffsetVector_f(&direction, actor, adjustedTime);
        return CompanionWarpUtil_ProcessWarpRequestInternal(this, context, actor, &direction, allowUpdate);
    }
    return false;
}
}   // namespace f4m_1408375b0

// @f4 0x1408379f0
// CompanionWarpUtil::GetDistanceToCurrentGoal   bgsprocedurecompanionutils.cpp:262
namespace f4m_140837a00 {
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" void* IMovementQueryPathFollowing_TypeString;

extern "C" float CompanionWarpUtil_GetDistanceToCurrentGoal(void* self, void* obj)
{
    float result = 0.0f;
    void* p = Actor_QMovementControllerNPC(obj);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        void* q = Actor_QMovementControllerNPC(obj);
        void* v = *reinterpret_cast<void**>(q);
        void** vtbl = *reinterpret_cast<void***>(v);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vtbl[3])(v, &IMovementQueryPathFollowing_TypeString);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(r);
            typedef void (__fastcall *Fn48)(void*, float*);
            reinterpret_cast<Fn48>(vtbl2[9])(r, &result);
        }
    }
    return result;
}
}   // namespace f4m_140837a00

// @f4 0x140837a50
// CompanionWarpUtil::CalculatePathToStraightLineRatio   bgsprocedurecompanionutils.cpp:276
namespace f4m_140837a60 {
extern const __m128 DirectX_g_XMInfinity;
extern const float DAT_142c52e94;
extern BSFixedString IMovementQueryPathFollowing_TypeString;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    float Distance(const NiPoint3A& other) const {
        __m128 v = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        __m128 squared = _mm_mul_ps(v, v);
        __m128 part = _mm_shuffle_ps(squared, squared, 0x66);
        squared = _mm_add_ss(squared, part);
        part = _mm_shuffle_ps(part, part, 0x55);
        squared = _mm_add_ss(squared, part);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, length), length));
    }
};
class IMovementQueryPathFollowing {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2; void* slot3; void* slot4;
        void* slot5; void* slot6; void* slot7; void* slot8;
        bool (*GetDistanceToCurrentGoal)(const IMovementQueryPathFollowing*, float&);
    };
    Interface* table;
    bool GetDistanceToCurrentGoal(float& value) const { return table->GetDistanceToCurrentGoal(this, value); }
};
class MovementControllerNPC {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2;
        const IMovementQueryPathFollowing* (*GetInterface)(const MovementControllerNPC*, const BSFixedString&);
    };
    Interface* table;
    const IMovementQueryPathFollowing* GetInterface(const BSFixedString& name) const { return table->GetInterface(this, name); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Ref> class BSTSmartPointer { public: T* pObject; };
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    const NiPoint3& GetLocationOnActor() const;
};
class CompanionWarpUtil {
public:
    float CalculatePathToStraightLineRatio(const Actor&, const NiPoint3A&, float*, float*);
};
float CompanionWarpUtil::CalculatePathToStraightLineRatio(const Actor& aActor, const NiPoint3A& aGoalPoint, float* apDistanceToGoal, float* apDirectDistanceToGoal) // src: PC_PDB_2019 0x140837a60
{
    float pathDistance = 0.0f;
    if (aActor.QMovementControllerNPC().pObject) {
        const IMovementQueryPathFollowing* follower = aActor.QMovementControllerNPC().pObject->GetInterface(IMovementQueryPathFollowing_TypeString);
        if (follower)
            follower->GetDistanceToCurrentGoal(pathDistance);
    }
    const float distance = pathDistance;
    if (apDistanceToGoal) *apDistanceToGoal = distance;
    NiPoint3A subjectLocation(aActor.GetLocationOnActor());
    float directDistance = subjectLocation.Distance(aGoalPoint);
    if (!(directDistance > DAT_142c52e94)) directDistance = DAT_142c52e94;
    if (apDirectDistanceToGoal) *apDirectDistanceToGoal = directDistance;
    return distance > 0.0f ? distance / directDistance : 0.0f;
}
}   // namespace f4m_140837a60

// @f4 0x140837b80
// CompanionWarpUtil::IsInAirCheck   bgsprocedurecompanionutils.cpp:302
namespace f4m_140837b90 {
uint64_t Actor_IsInAir(uint64_t);

uint8_t CompanionWarpUtil_IsInAirCheck(uint64_t argument1,int64_t argument2,int64_t argument3)

{
  char value1;
  uint32_t value2;
  
  value1 = (char)(Actor_IsInAir((uint64_t)(argument3)));
  if (value1 == '\0') {
    value2 = *(uint32_t *)(argument3 + 0x130) >> 0xe & 7;
    if ((value2 == 0) || (value2 == 5)) {
      value1 = (char)(Actor_IsInAir((uint64_t)(argument2)));
      if (value1 == '\0') {
        value2 = *(uint32_t *)(argument2 + 0x130) >> 0xe & 7;
        if ((value2 == 0) || (value2 == 5)) {
          return static_cast<uint8_t>(0);
        }
      }
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace f4m_140837b90

// @f4 0x140837bf0
// CompanionWarpUtil::CheckTargetCellForFollowerWarping   bgsprocedurecompanionutils.cpp:310
namespace f4m_140837c00 {
extern "C" bool Actor_IsInPlayerFollowerWarpRestrictedArea(void* self);
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" bool TESWorldSpace_PlayerFollowersCantWarpHere(void* self);
extern "C" bool TESObjectCELL_PlayerFollowersCantWarpHere(void* self);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls_140837c00 {
    uint8_t unk00[4];
    uint16_t unk04;
    uint8_t unk06[2];
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" bool CompanionWarpUtil_CheckTargetCellForFollowerWarping(Cls_140837c00* self, void* a2, void* a3)
{
    if (a3 == TESObjectREFR_pPlayerRefr) {
        if (!Actor_IsInPlayerFollowerWarpRestrictedArea(a2)) {
            void* rax = TESObjectREFR_GetWorldSpace(a3);
            void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0xb8);
            bool ok = false;
            if (rax != nullptr) {
                if (TESWorldSpace_PlayerFollowersCantWarpHere(rax)) {
                    ok = true;
                }
            }
            if (!ok) {
                if (rdi == nullptr) {
                    return true;
                }
                if (!TESObjectCELL_PlayerFollowersCantWarpHere(rdi)) {
                    return true;
                }
            }
            self->unk04 = 0;
            self->unk08 = self->unk0a;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140837c00

// @f4 0x1408389b0
// CompanionWarpUtil::CheckSphereOutOfLos   bgsprocedurecompanionutils.cpp:619
namespace f4m_1408389c0 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142c89518;
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& other) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound() {}
};

class NiCamera {
public:
    void ScreenSpaceBoundBoundNoClip(const NiBound& bound, NiPoint3& outMin, NiPoint3& outMax, float epsilon) const;
};

NiCamera* Main_WorldRootCamera();

class CompanionWarpUtil {
private:
    bool CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius);
};

// src: PC_PDB_2019 0x1408389c0
bool CompanionWarpUtil::CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius)
{
    NiBound warpToBound;
    warpToBound.m_fRadius = aRadius;
    NiPoint3A warpToBoundCenter = arPoint;
    warpToBoundCenter.z += aRadius;
    warpToBound.m_kCenter.x = warpToBoundCenter.x;
    warpToBound.m_kCenter.y = warpToBoundCenter.y;
    warpToBound.m_kCenter.z = warpToBoundCenter.z;

    NiPoint3 screenSpaceBoundMin;
    NiPoint3 screenSpaceBoundMax;

    NiCamera* camera = Main_WorldRootCamera();
    camera->ScreenSpaceBoundBoundNoClip(warpToBound, screenSpaceBoundMin, screenSpaceBoundMax, DAT_142c89518);

    if (screenSpaceBoundMin.x >= DAT_142c48d60 ||
        screenSpaceBoundMin.y >= DAT_142c48d60 ||
        screenSpaceBoundMin.z >= DAT_142c48d60 ||
        !(screenSpaceBoundMax.x > DAT_142c4b1f0) ||
        !(screenSpaceBoundMax.y > DAT_142c4b1f0) ||
        !(screenSpaceBoundMax.y > 0.0f)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408389c0

// @f4 0x140838ab0
// MakeRearOffsetVector   bgsprocedurecompanionutils.cpp:80
namespace f4m_140838ac0 {
struct Object
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float WorldForwardS;
extern float DAT_14374d074;
extern float DAT_14374d078;
extern __m128 DirectX_g_XMInfinity;

void ActorUtils_ApplyActorRotation(const StackObj20*, Object*);
void* Actor_GetActorRotation(void*, StackObj20*);

void* MakeRearOffsetVector_f(Object* ret, void* aWarpToTarget, float aDistanceBehind)
{
    StackObj20 actorRot;
    actorRot.m0 = NiPoint3_ZERO;
    (&actorRot.m4)[0] = DAT_145c08da4;
    (&actorRot.m8)[0] = DAT_145c08da8;
    Actor_GetActorRotation(aWarpToTarget, &actorRot);
    ret->m0 = WorldForwardS;
    (&ret->m4)[0] = DAT_14374d074;
    ret->m8 = DAT_14374d078;
    ActorUtils_ApplyActorRotation(&actorRot, ret);
    (*(uint32_t*)&ret->m8) = 0;
    __m128 v = _mm_load_ps(&ret->m0);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 zero = _mm_setzero_ps();
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    __m128 inv = _mm_div_ps(v, len);
    __m128 nz1 = _mm_cmpneq_ps(len, zero);
    __m128 nz2 = _mm_cmpneq_ps(DirectX_g_XMInfinity, len);
    __m128 result = _mm_and_ps(_mm_and_ps(inv, nz1), nz2);
    _mm_store_ps(&ret->m0, result);
    float dist = aDistanceBehind > 4e+02f ? aDistanceBehind : 4e+02f;
    dist = -dist;
    __m128 cur = _mm_load_ps(&ret->m0);
    __m128 factor = _mm_set1_ps(dist);
    _mm_store_ps(&ret->m0, _mm_mul_ps(cur, factor));
    return ret;
}
}   // namespace f4m_140838ac0

// @f4 0x142a6e6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6e700 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6e700

// @f4 0x142a6e700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6e710 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6e710

// @f4 0x142bc37d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc37e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc37e0

// @f4 0x142bc37e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc37f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc37f0
