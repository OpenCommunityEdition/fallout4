#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x140842080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140842090 {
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
}   // namespace f4m_140842090

// @f4 0x1408420d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408420e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408420e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408420e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408420e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408420e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408420e0** item)
{
    EntryManager1408420e0* manager = DAT_1458cd0a0;
    Entry1408420e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408420e0

// @f4 0x140842140
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140842150 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140842150

// @f4 0x1408421a0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1408421b0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_1408421b0

// @f4 0x1408421e0
// AimModel::Component::~Component   aimmodel.cpp:81
namespace f4m_1408421f0 {
// The destructor of AimModel::Component: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace AimModel {
// src: RTTI
class Component {
public:
    virtual ~Component();
};
}

AimModel::Component::~Component()
{
}
}   // namespace f4m_1408421f0

// @f4 0x140842200
// AimModel::Component::Update   aimmodel.cpp:82
namespace f4m_140842210 {
// Does nothing (an empty override or callback).
void AimModel_Component_Update()
{
}
}   // namespace f4m_140842210

// @f4 0x140842210
// AimModel::Component::ApplyAimAdjust   aimmodel.cpp:83
namespace f4m_140842220 {
// Does nothing (an empty override or callback).
void AimModel_Component_ApplyAimAdjust()
{
}
}   // namespace f4m_140842220

// @f4 0x140842220
// AimModel::AimModel   aimmodel.cpp:92
namespace f4m_140842230 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned int u50;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned int u64;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned int u98;
};
#pragma pack(pop)

extern unsigned __int64 NiPoint2_ZERO;
void BGSAimModel_Data_ctor(Object*, unsigned __int64);

Object* AimModel_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BGSAimModel_Data_ctor(apThis, auiArg2);
	apThis->u40 = NiPoint2_ZERO;
	unsigned __int64 v0 = NiPoint2_ZERO;
	apThis->u50 = 0x3f800000;
	apThis->u48 = v0;
	apThis->u54 = NiPoint2_ZERO;
	unsigned __int64 v1 = NiPoint2_ZERO;
	apThis->u64 = 0x3f800000;
	apThis->u5c = v1;
	apThis->u68 = NiPoint2_ZERO;
	apThis->u70 = NiPoint2_ZERO;
	apThis->u78 = NiPoint2_ZERO;
	unsigned __int64 v2 = NiPoint2_ZERO;
	apThis->u88 = auiArg1;
	apThis->u80 = v2;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace f4m_140842230

// @f4 0x1408422d0
// AimModel::~AimModel   aimmodel.cpp:97
namespace f4m_1408422e0 {
// Does nothing (an empty override or callback).
void AimModel_dtor()
{
}
}   // namespace f4m_1408422e0

// @f4 0x140842990
// AimModel::ApplyShotRecoil   aimmodel.cpp:206
namespace f4m_1408429a0 {
enum GunState { Sighted = 6, FireSighted = 8 };
struct ActorAimState {
  char actorState[0x134];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const ActorAimState *);
extern float BSRandom_Float(float low, float high);

extern float DAT_143728eb0, DAT_143728e98, DAT_143728ee0, DAT_143728ec8,
    DAT_143728f10, DAT_143728ef8;
extern float DEG_TO_RAD, DAT_14374da40, DAT_14374da70;

struct AimOffset {
  float yaw, pitch;
};
struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  AimOffset targetRecoilHead;
  AimOffset currentRecoilHead, previousRecoil, preShotAim;
  ActorAimState *actor;
  float cone, sinceShot;
  unsigned shots;
  void AimModel_ApplyShotRecoil();
};

void AimModel::AimModel_ApplyShotRecoil() {
  sinceShot = 0.0f;
  unsigned crippledLimbs = CombatFormulas_GetNumCrippledAttackConditions(actor);
  float arc = (crippledLimbs > 1 ? DAT_143728eb0
               : crippledLimbs   ? DAT_143728e98
                                 : 1.0f) *
              arcDeg;
  float low = (crippledLimbs > 1 ? DAT_143728ee0
               : crippledLimbs   ? DAT_143728ec8
                                 : 1.0f) *
              recoilMinDeg;
  float high = (crippledLimbs > 1 ? DAT_143728f10
                : crippledLimbs   ? DAT_143728ef8
                                  : 1.0f) *
               recoilMaxDeg;
  // Choose an angle within the model arc, then rotate it into the aim frame.
  float angle =
      BSRandom_Float(-0.5f * DEG_TO_RAD * arc, 0.5f * DEG_TO_RAD * arc) +
      rotationDeg * DEG_TO_RAD;
  AimOffset impulse = {sinf(angle), cosf(angle)};
  float ratio = 1.0f - (high > 0 ? low / high : 1.0f);
  float t = runawayShots ? float(shots) / float(runawayShots) : 1.0f;
  float ramp = powf(t, DAT_14374da40);
  ramp = ramp > 1.0f ? 1.0f : ramp >= 0.0f ? ramp : 0.0f;
  float amount = low + ratio * high * ramp;

  if (actor->gunStateValue() != Sighted &&
      actor->gunStateValue() != FireSighted)
    amount *= hipFireMultiplier;
  AimOffset offset = targetRecoilHead;
  float radians = amount * DEG_TO_RAD;
  impulse.yaw *= radians;
  impulse.pitch *= radians;
  offset.yaw += impulse.yaw;
  offset.pitch += impulse.pitch;
  float limit = DAT_14374da70 * DEG_TO_RAD;
  offset.yaw = offset.yaw > limit   ? limit
               : offset.yaw >= 0.0f ? offset.yaw
                                    : 0.0f;
  targetRecoilHead = offset;
  float spread = coneIncrease + cone;
  cone = spread > 1.0f ? 1.0f : spread;
  ++shots;
}
}   // namespace f4m_1408429a0

// @f4 0x140842c30
// AimModel::GetFireConeRadiusExtents   aimmodel.cpp:288
namespace f4m_140842c40 {
enum GunState { Sighted = 6, FireSighted = 8 };
struct ActorAimState;
struct AimFlagTable {
  void (*baseMethods[267])();
  bool (*isSet)(ActorAimState *, unsigned char);
};
struct ActorAimState {
  AimFlagTable *methods;
  char actorState[0x12c];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  char processState[0x1c8];
  void *process;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const ActorAimState *);

struct AimOffset {
  float yaw, pitch;
};
struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  AimOffset targetRecoilHead;
  AimOffset currentRecoilHead, previousRecoil, preShotAim;
  ActorAimState *actor;
  float cone, sinceShot;
  unsigned shots;
  void AimModel_GetFireConeRadiusExtents(float &maximum, float &minimum) const;
};

extern ActorAimState *TESObjectREFR_pPlayerRefr;
struct CameraState {
  char data[0x20];
  unsigned id;
};
struct Camera {
  char cameraData[0x28];
  CameraState *state;
};
struct ViewSettings {
  char settings[0xe01];
  unsigned char flags;
};
extern Camera *DAT_1458ceb28;
extern ViewSettings *pPlayer;
extern float DAT_14374db48, DAT_14374dad0, DAT_143728e80, DAT_143728e68;
extern bool DAT_14374dab8;
extern float DAT_143728e20, DAT_143728e08, DAT_143728e50, DAT_143728e38;
extern float DAT_143728f28, DAT_14374db00, DAT_14374db30, DAT_14374dae8,
    DAT_14374db18;
extern float DAT_14374db78, DAT_14374db60;
struct AimConditions {
  char conditions[0x178];
  void *keyword;
};
extern AimConditions *BSTSingletonImplicit_QInstance();
extern bool CombatFormulas_IsConditionCrippled(ActorAimState *, void *);
extern float CombatFormulas_CalculateActorAccuracyMult(ActorAimState *);
struct ConeAdjustment {
  const AimModel *model;
  float *multiplier;
};
extern void AIProcess_ForEachEquippedWeapon(void *, const ConeAdjustment &);

inline float toRadians(float degrees) {
  return degrees * 0.017453292519943295f;
}
void AimModel::AimModel_GetFireConeRadiusExtents(float &maximum, float &minimum) const {
  float stance = ((actor->stanceFlags >> 11) == 1) ? coneSneakMultiplier : 1.0f;
  unsigned limbs = CombatFormulas_GetNumCrippledAttackConditions(actor);
  float sights = 1.0f;
  if (actor->gunStateValue() == Sighted ||
      actor->gunStateValue() == FireSighted) {
    if (actor == TESObjectREFR_pPlayerRefr) {
      sights = coneSightMultiplier;
      CameraState *state = DAT_1458ceb28->state;
      if (state && state->id >= 8 && !(pPlayer->flags & 4))
        sights = sights > DAT_14374db48 ? sights : DAT_14374db48;
    } else {
      sights = DAT_14374dad0;
    }
    sights *= limbs > 1 ? DAT_143728e80 : limbs ? DAT_143728e68 : 1.0f;
  }
  float maxFactor = 1.0f, minFactor = 1.0f;
  if (actor != TESObjectREFR_pPlayerRefr || DAT_14374dab8) {
    maxFactor *= limbs > 1 ? DAT_143728e20 : limbs ? DAT_143728e08 : 1.0f;
    minFactor *= limbs > 1 ? DAT_143728e50 : limbs ? DAT_143728e38 : 1.0f;
    bool affected = CombatFormulas_IsConditionCrippled(actor, BSTSingletonImplicit_QInstance()->keyword);
    maxFactor += affected ? DAT_143728f28 : 0.0f;
    minFactor += affected ? DAT_143728f28 : 0.0f;
  }
  float maxOffset = 0.0f, minOffset = 0.0f;
  if (actor != TESObjectREFR_pPlayerRefr) {
    float t = CombatFormulas_CalculateActorAccuracyMult(actor);
    minOffset = DAT_14374dae8 + (DAT_14374db00 - DAT_14374dae8) * t;
    maxOffset = DAT_14374db18 + (DAT_14374db30 - DAT_14374db18) * t;
  }
  float multiplier = 1.0f;
  void *process = actor->process;
  if (process && actor->methods->isSet(actor, 0x86)) {
    ConeAdjustment args = {this, &multiplier};
    AIProcess_ForEachEquippedWeapon(process, args);
  }
  float scale = 0.5f * stance * sights * multiplier;
  float hi = scale * maxFactor * maxConeDegrees + maxOffset;
  if (hi >= DAT_14374db78)
    hi = DAT_14374db78;
  maximum = toRadians(hi);
  float lo = scale * minFactor * minConeDegrees + minOffset;
  if (lo >= DAT_14374db60)
    lo = DAT_14374db60;
  minimum = toRadians(lo);
}
}   // namespace f4m_140842c40

// @f4 0x140842f30
// AimModel::GetFireConeRadius   aimmodel.cpp:355
namespace f4m_140842f40 {
struct Blend_140842f40
{
    float AimModel_GetFireConeRadius();
    void  AimModel_GetFireConeRadiusExtents(float* to, float* from); // the two end values

    uint8_t unk00[0x90];
    float   amount; // 0x90
};

// Interpolates between the two end values by the amount.
float Blend_140842f40::AimModel_GetFireConeRadius()
{
    float to = 0.0f;
    float from = 0.0f;
    AimModel_GetFireConeRadiusExtents(&to, &from);
    return (to - from) * amount + from;
}
}   // namespace f4m_140842f40

// @f4 0x140843120
// <lambda_6bae4bf4b5b5480584b177877d04ae48>::operator()   aiprocess.h:1380
namespace f4m_140843130 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_6bae4bf4_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_140843130

// @f4 0x140843150
// <lambda_4a983c788188de024e3b42326d1f13dc>::operator()   aiprocess.h:1395
namespace f4m_140843160 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_4a983c78_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_140843160

// @f4 0x140843170
// <lambda_f0b5c00c2951a025e0a76b866ad7690f>::operator()   aimmodel.cpp:149
namespace f4m_140843180 {
// src: PC_PDB_2019 0x140843180

float BSAngleWrapAndAbs(float a_angle);

typedef struct {
    float operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const;
} AimModelDistanceSqFunctor;

float AimModelDistanceSqFunctor::operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const
{
    float angleDiff = BSAngleWrapAndAbs(afAngle1 - afAngle2);
    return (afRadius1 * afRadius1 + afRadius2 * afRadius2) - (afRadius1 * 2.0f * afRadius2 * cosf(angleDiff));
}
}   // namespace f4m_140843180

// @f4 0x1408431e0
// <lambda_f0b5c00c2951a025e0a76b866ad7690f>::<helper_func_cdecl>   aimmodel.cpp:149
namespace f4m_1408431f0 {
extern float BSAngleWrapAndAbs(float angle);

extern "C" float lambda_f0b5c00c(float a1, float r1, float a2, float r2) {
    float r1Sq = r1 * r1;
    float r2Sq = r2 * r2;
    return (r1Sq + r2Sq) - (cosf(BSAngleWrapAndAbs(a1 - a2)) * (r1 * 2.0f * r2));
}
}   // namespace f4m_1408431f0

// @f4 0x140843280
// <lambda_28bbe9e8bde1abd9c12b9cbb585c2e53>::operator()   aimmodel.cpp:335
namespace f4m_140843290 {
// src: reasoned name. The actor the event is about: what it is sent to at +0x88.
struct EventActor {
    char unk00[0x88];
    void* target;  // 88
};

// src: reasoned name. A functor: the actor and the extra argument.
struct ActorEventFunctor {
    EventActor* actor;  // 00
    void* extra;        // 08
};

// src: reasoned name. What the event is checked against: its owner at +0x20.
struct OwnedLink {
    char unk00[0x20];
    EventActor* owner;  // 20
};

// src: reasoned name. The item visited: its link at +0x20.
struct LinkedItem {
    char unk00[0x20];
    OwnedLink* link;  // 20
};

void BGSEntryPoint_HandleEntryPoint(uint32_t event, void* target, LinkedItem* item, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). For an item owned by the actor, sends event 0x86 and
// stops (0); otherwise asks for the next item.
uint32_t lambda_28bbe9e8_op_call(ActorEventFunctor* functor, LinkedItem* item)
{
    if (item->link->owner == functor->actor) {
        BGSEntryPoint_HandleEntryPoint(0x86, functor->actor->target, item, functor->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140843290

// @f4 0x1408432d0
// <lambda_44b991b48710441c1d8fdd003a1b10ab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408432e0 {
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
bool lambda_44b991b4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408432e0

// @f4 0x140843350
// <lambda_e74340471ed74dbaf8e4816c0207a628>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140843360 {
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
bool lambda_e7434047_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140843360

// @f4 0x140843400
// <lambda_759377ae27ee8124c1c747af68cc41f4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140843410 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_759377ae_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140843410

// @f4 0x140843420
// <lambda_759377ae27ee8124c1c747af68cc41f4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140843430 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_759377ae(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140843430

// @f4 0x140843470
// <lambda_7186d0a3e0d844d7c74c49e5bd17f617>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140843480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7186d0a3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140843480

// @f4 0x1408434c0
// <lambda_7186d0a3e0d844d7c74c49e5bd17f617>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408434d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7186d0a3(ManagedObject* const& object)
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
}   // namespace f4m_1408434d0

// @f4 0x140843540
// <lambda_cd81819db16e11263cb0039388ed404f>::operator()   aiprocess.h:1441
namespace f4m_140843550 {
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
int lambda_cd81819d_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140843550

// @f4 0x140843580
// <lambda_b6543f9111a591653d3a7a1d27ebca17>::operator()   aiprocess.h:1453
namespace f4m_140843590 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_b6543f91_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140843590

// @f4 0x1408435b0
// <lambda_2024637ed6d5d6fe6f4c8fb2900c4521>::operator()   aiprocess.h:1453
namespace f4m_1408435c0 {
// src: reasoned name. The target whose handler is at +0x88.
struct HandledTarget {
    char unk00[0x88];
    void* handler;  // 88
};

// src: reasoned name. What the event refers to: its owner at +0x20.
struct OwnedRef {
    char unk00[0x20];
    HandledTarget* owner;  // 20
};

// src: reasoned name. An event with its reference at +0x20.
struct RefEvent {
    char unk00[0x20];
    OwnedRef* ref;  // 20
};

// src: reasoned name. The target to match and an extra value.
struct TargetAndExtra {
    HandledTarget* target;  // 00
    void* extra;            // 08
};

// src: reasoned name. A functor holding the target and extra.
struct TargetEventFunctor {
    TargetAndExtra* context;  // 00
};

void BGSEntryPoint_HandleEntryPoint(uint32_t event, void* target, RefEvent* subject, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). Sends event 0x86 to the target's handler when the event
// belongs to it and stops; otherwise asks for the next one.
uint32_t lambda_2024637e_op_call(TargetEventFunctor* functor, RefEvent* event)
{
    TargetAndExtra* context = functor->context;
    if (event->ref->owner == context->target) {
        BGSEntryPoint_HandleEntryPoint(0x86, context->target->handler, event, context->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1408435c0

// @f4 0x140843620
// <lambda_87045905c75397158bd1361560e3845b>::operator()   aiprocess.h:1441
namespace f4m_140843630 {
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
int lambda_87045905_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140843630

// @f4 0x140843680
// <lambda_40d6f3c05cccfaa51bba349557747f15>::operator()   aiprocess.h:1441
namespace f4m_140843690 {
struct Inner_140843690 { char pad[0x88]; void* field88; };
struct Pair_140843690 { Inner_140843690* first; void* second; };
struct Mid_140843690 { char pad[0x20]; Inner_140843690* inner; };
struct Obj_140843690 { char pad[0x1a]; uint8_t flag; };
struct Event_140843690 { Obj_140843690* obj; char pad[0x18]; Mid_140843690* mid; };
struct Ctx_140843690 { uint8_t* flag; Pair_140843690** pairs; };

void BGSEntryPoint_HandleEntryPoint(uint32_t code, void* a, Event_140843690* event, void* b);

int lambda_40d6f3c0_op_call(Ctx_140843690* ctx, Event_140843690* event)
{
    if (event->obj->flag == *ctx->flag) {
        Pair_140843690* pair = *ctx->pairs;
        int result = 1;
        if (event->mid->inner == pair->first) {
            BGSEntryPoint_HandleEntryPoint(0x86, pair->first->field88, event, pair->second);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140843690

// @f4 0x1408436e0
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::Add<float,float>   bstarray.inl:641
namespace f4m_1408436f0 {
struct Pair_1408436f0
{
    Pair_1408436f0(float a, float b) : x(a), y(b) {}

    float x, y;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Pair_1408436f0* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1408436f0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

// Appends the pair; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_Add_3(ScrapArray_1408436f0* array, float x, float y)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Pair_1408436f0));
    if (index != 0xffffffff)
        new (&array->data[index]) Pair_1408436f0(x, y);
    return index;
}
}   // namespace f4m_1408436f0

// @f4 0x1408437a0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_40d6f3c05cccfaa51bba349557747f15> >   bstarray.h:712
namespace f4m_1408437b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

class Actor;

// src: PC_PDB_2019 (BGSEntryPoint::HandleEntryPoint)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// The object the aim model belongs to (its actor at 0x88).  src: offsets this function reads
struct AimModelOwner
{
    char cData[0x88];
    Actor* pActor;
};

// The data kept with an equipped item (the owner of its aim model at 0x20).  src: offsets this function reads
struct EquippedItemData
{
    char cData[0x20];
    AimModelOwner* pOwner;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in AimModel.cpp captures: the owner to match, and the value the entry point adjusts.
struct ApplyAimEntryPointCaptures
{
    AimModelOwner* pOwner;
    float* pfValue;
};

// The lambda in AimModel.cpp that applies the perk entry point (134) for the equipped item of a type that belongs to the owner.
class lambda_40d6f3c05cccfaa51bba349557747f15
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            const ApplyAimEntryPointCaptures* pCaptures = rpCaptures;
            if (arItem.spData->pOwner == pCaptures->pOwner)
            {
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(134), pCaptures->pOwner->pActor, &arItem, pCaptures->pfValue);
                eResult = BSContainer::Stop;
            }
            return eResult;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const ApplyAimEntryPointCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1408437b0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_40d6f3c05cccfaa51bba349557747f15>(
    const lambda_40d6f3c05cccfaa51bba349557747f15& functor) const;
}   // namespace f4m_1408437b0

// @f4 0x140843860
// AIProcess::ForEachEquippedItem<<lambda_2024637ed6d5d6fe6f4c8fb2900c4521> >   aiprocess.h:1438
namespace f4m_140843870 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140843870

// @f4 0x140843910
// AIProcess::ForEachEquippedWeapon<<lambda_28bbe9e8bde1abd9c12b9cbb585c2e53> >   aiprocess.h:1452
namespace f4m_140843920 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140843920 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel140843920* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140843920* obj = (Rel140843920*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140843920

// @f4 0x1408439b0
// BSScrapArray<BSTTuple<float,float> >::BSScrapArray<BSTTuple<float,float> >   bsscraparray.inl:35
namespace f4m_1408439c0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408439c0

// @f4 0x140843a20
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140843a30 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140843a30

// @f4 0x140843aa0
// BSScrapArray<BSTTuple<float,float> >::~BSScrapArray<BSTTuple<float,float> >
namespace f4m_140843ab0 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,float>, BSScrapArrayAllocator>
struct BSTTupleFloatFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatFloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140843ab0

// @f4 0x140843ad0
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140843ae0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140843ae0

// @f4 0x140843b10
// AimModel::Component::`scalar deleting destructor'
namespace f4m_140843b20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d087a8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AimModelComponent
{
    const void** vtable;

    AimModelComponent* AimModel_Component_scalar_deleting_destructor(uint8_t deleteFlags);
};

AimModelComponent* AimModelComponent::AimModel_Component_scalar_deleting_destructor(uint8_t deleteFlags)
{
    vtable = DAT_142d087a8;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140843b20

// @f4 0x140843b60
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140843b70 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140843b70

// @f4 0x140843ba0
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140843bb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140843bb0

// @f4 0x140843be0
// BSTArray<BSTTuple<float,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140843bf0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140843bf0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140843bf0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140843bf0

// @f4 0x140843c20
// ActorValue::QPERCEPTION_CONDITION   actorvalue.h:238
namespace f4m_140843c30 {
// src: reasoned name. What the getter returns: a record whose word at +0x178 is wanted.
struct GotRecord178 {
    char unk00[0x178];
    void* field;  // 178
};

GotRecord178* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x178 of the source's record.
void* ActorValue_QPERCEPTION_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_140843c30

// @f4 0x142a70300
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a70310 {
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
}   // namespace f4m_142a70310

// @f4 0x142a70330
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a70340 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a70340

// @f4 0x142a70340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a70350 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a70350

// @f4 0x142a70350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a70360 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a70360

// @f4 0x142a70360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a70370 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a70370

// @f4 0x142a70370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a70380 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a70380

// @f4 0x142a70380
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a70390 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a70390

// @f4 0x142a703a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a703b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a703b0

// @f4 0x142a703c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a703d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a703d0

// @f4 0x142a70900
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a70910 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a70910

// @f4 0x142a70920
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a70930 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a70930

// @f4 0x142a70940
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a70950 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a70950

// @f4 0x142a70960
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a70970 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a70970

// @f4 0x142a70980
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a70990 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a70990

// @f4 0x142a70a60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a70a70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a59394;
extern float DAT_145a59398;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a59394 = fBS2HkScaleSC_f;
	DAT_145a59398 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a70a70

// @f4 0x142a70a90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a70aa0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59384;
extern float DAT_145a59388;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a59384 = fHk2BSScaleSC;
	DAT_145a59388 = fHk2BSScaleSC;
}
}   // namespace f4m_142a70aa0

// @f4 0x142bc46e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc46f0 {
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
}   // namespace f4m_142bc46f0

// @f4 0x142bc4740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc4750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc4750

// @f4 0x142bc4750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc4760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc4760

// @f4 0x142bc4760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc4770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc4770

// @f4 0x142bc4770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4780
