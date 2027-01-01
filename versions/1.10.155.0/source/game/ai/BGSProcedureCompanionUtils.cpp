#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140837470
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140837480 {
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
}   // namespace f4m_140837480

// @f4 0x1408374c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408374d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408374d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408374d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408374d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408374d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408374d0** item)
{
    EntryManager1408374d0* manager = DAT_1458cd0a0;
    Entry1408374d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408374d0

// @f4 0x140837510
// CompanionWarpUtil::CompanionWarpUtil   bgsprocedurecompanionutils.cpp:101
namespace f4m_140837520 {
// src: reasoned name. A best-so-far record: the smallest distance seen (starts at the largest float), a second float
// and a count.
struct NearestRecord {
    float distance;  // 00
    float second;    // 04
    uint32_t count;  // 08
};

// src: reasoned name (a constructor, written out). Starts the record empty; returns it.
NearestRecord* CompanionWarpUtil_ctor(NearestRecord* record)
{
    record->distance = 3.402823466e+38f;
    record->second = 0.0f;
    record->count = 0;
    return record;
}
}   // namespace f4m_140837520

// @f4 0x140837530
// CompanionWarpUtil::Initialize   bgsprocedurecompanionutils.cpp:109
namespace f4m_140837540 {
// src: reasoned name. A float and four 16-bit fields.
struct FloatAndWords {
    float value;     // 00
    uint16_t w4;     // 04
    uint16_t w6;     // 06
    uint16_t w8;     // 08
    uint16_t wA;     // 0A
};

// src: reasoned name. Sets the value and two words; with the flag also copies the last word into +8 and clears +4.
void CompanionWarpUtil_Initialize(FloatAndWords* fields, uint16_t w6, float value, uint16_t w, bool both)
{
    fields->value = value;
    fields->w6 = w6;
    fields->wA = w;
    if (both) {
        fields->w8 = w;
        fields->w4 = 0;
    }
}
}   // namespace f4m_140837540

// @f4 0x140837560
// CompanionWarpUtil::ClearFailCount   bgsprocedurecompanionutils.cpp:119
namespace f4m_140837570 {
// src: reasoned name. The fields this function touches.
struct Record_140837570 {
    char unk0[0x4];
    uint16_t used;  // 4
    char unk6[0x2];
    uint16_t current;  // 8
    uint16_t initial;  // a
};

// src: reasoned name. Clears the used count and resets the current value to the initial one.
void CompanionWarpUtil_ClearFailCount(Record_140837570* record)
{
    record->used = 0;
    record->current = record->initial;
}
}   // namespace f4m_140837570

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

// @f4 0x140838970
// CompanionWarpUtil::CheckIsOutOfLos   bgsprocedurecompanionutils.cpp:610
namespace f4m_140838980 {
// src: reasoned name. The object measured, with its part at +0xd0.
struct MeasuredWithPart {
    char unk00[0xd0];
    char part[1];  // D0
};

float Actor_GetRadius(MeasuredWithPart* object);  // the measured value
void CompanionWarpUtil_CheckSphereOutOfLos(void* owner, void* part, float value);  // the call

// src: reasoned name (one instance of a template). Measures the object and passes its part and the value on.
void CompanionWarpUtil_CheckIsOutOfLos(void* owner, MeasuredWithPart* object)
{
    float value = Actor_GetRadius(object);
    CompanionWarpUtil_CheckSphereOutOfLos(owner, object->part, value);
}
}   // namespace f4m_140838980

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

// @f4 0x140838bd0
// <lambda_e325187f521ddf05cd42783f8875b0ab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140838be0 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_e325187f_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838be0

// @f4 0x140838c50
// <lambda_cec8cd2a0242ad801e3ca22abd7a1a09>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140838c60 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_cec8cd2a_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838c60

// @f4 0x140838ce0
// <lambda_fdd74dab1065db0f75f0948772cf0f98>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140838cf0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fdd74dab_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140838cf0

// @f4 0x140838d00
// <lambda_fdd74dab1065db0f75f0948772cf0f98>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140838d10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fdd74dab(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140838d10

// @f4 0x140838d50
// <lambda_7c8174b0441c37bdf1319ae581055ffd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140838d60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140838d60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140838d60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140838d60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140838d60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7c8174b0_op_call(void* context, Entry140838d60** item)
{
    EntryManager140838d60* manager = DAT_1438ccfd0;
    Entry140838d60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140838d60

// @f4 0x140838da0
// <lambda_7c8174b0441c37bdf1319ae581055ffd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140838db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c8174b0(ManagedObject* const& object)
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
}   // namespace f4m_140838db0

// @f4 0x140838e40
// ProcessLists::ForHighProcessArray<Pathing::AddAvoidNodesForActorFunctor>   processlists.h:413
namespace f4m_140838e50 {
extern "C" bool Pathing_AddAvoidNodesForActorFunctor_op_call(void* self, uint32_t* value);

struct Cls_140838e50 {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void ProcessLists_ForHighProcessArray(Cls_140838e50* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = Pathing_AddAvoidNodesForActorFunctor_op_call(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140838e50

// @f4 0x142a6e680
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e690 {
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
}   // namespace f4m_142a6e690

// @f4 0x142a6e6b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e6c0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e6c0

// @f4 0x142a6e6c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6e6d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6e6d0

// @f4 0x142a6e6d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6e6e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6e6e0

// @f4 0x142a6e6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6e6f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6e6f0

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

// @f4 0x142a6e710
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6e720 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6e720

// @f4 0x142a6e730
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6e740 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6e740

// @f4 0x142a6e750
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6e760 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6e760

// @f4 0x142a6e820
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6e830 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6e830

// @f4 0x142a6e920
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6e930 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6e930

// @f4 0x142a6ea90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6eaa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6eaa0

// @f4 0x142a6eab0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6eac0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6eac0

// @f4 0x142a6ead0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6eae0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a59154;
extern float DAT_145a59158;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a59154 = fBS2HkScaleSC_f;
    DAT_145a59158 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6eae0

// @f4 0x142a6eb00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6eb10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59144;
extern float DAT_145a59148;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a59144 = fHk2BSScaleSC;
    DAT_145a59148 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6eb10

// @f4 0x142bc3740
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc3750 {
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
}   // namespace f4m_142bc3750

// @f4 0x142bc37a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc37b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc37b0

// @f4 0x142bc37b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc37c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc37c0

// @f4 0x142bc37c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc37d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc37d0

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
