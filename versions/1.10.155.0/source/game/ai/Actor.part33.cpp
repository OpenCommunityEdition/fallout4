#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140dc6c10
// `anonymous namespace'::StoreMovementDeltaDerivedInfoOnProcess   actor.cpp:6124
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace f4m_140dc6c20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct ActorMovementMethods {
  void *baseMethods[90];
  bool (*DoesFloat)(const Actor *);
};
extern void AIProcess_SetDesiredSpeed(AIProcess *self, float afSpeed);
extern void AIProcess_SetDirection(AIProcess *self, float afDirection);
extern void AIProcess_SetPitch(AIProcess *self, float afPitch);
extern void AIProcess_SetRoll(AIProcess *self, float afRoll);
extern void AIProcess_SetHeadingRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetPitchRotationSpeed(AIProcess *self, float afRotationSpeed);
extern void AIProcess_SetRollRotationSpeed(AIProcess *self, float afRotationSpeed);
extern bool Actor_IsBeingRidden(const Actor *);
extern bool NiPoint3_IsOk(const NiPoint3 *);
extern const NiPoint3 NiPoint3_ZERO, WorldForwardS;
namespace MovementUtils {
float ComputeHeadingOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
float ComputePitchOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
} // namespace MovementUtils

inline bool isFlying(const Actor &actor) {
  return actor.nFlyState != 0 && actor.nFlyState != 5;
}
// src: PC_PDB_2019 0x140dc6c20
void StoreMovementDeltaDerivedInfoOnProcess(const Actor &arActor,
                                            float afTimeDelta,
                                            const NiPoint3 &arMoveDelta,
                                            const NiPoint3 &arAngleDelta) {
  AIProcess *process = arActor.pCurrentProcess;
  if (process && afTimeDelta > FLT_EPSILON) {
    NiPoint3 moveDelta = arMoveDelta;
    NiPoint3 angleDelta = arAngleDelta;
    if (!NiPoint3_IsOk(&moveDelta))
      moveDelta = NiPoint3_ZERO;
    if (!NiPoint3_IsOk(&angleDelta))
      angleDelta = NiPoint3_ZERO;
    float inverseTime = 1.0f / afTimeDelta;
    NiPoint3 deltaVec = moveDelta;
    float speed = deltaVec.UnitizeGetLength() * inverseTime;
    AIProcess_SetDesiredSpeed(process, speed);
    if (speed > 0)
      AIProcess_SetDirection(process, MovementUtils::ComputeHeadingOffsetBetweenVectors(
                                 WorldForwardS, deltaVec));
    if (!Actor_IsBeingRidden(&arActor) || isFlying(arActor) ||
        (*reinterpret_cast<const ActorMovementMethods *const *>(&arActor))
            ->DoesFloat(&arActor)) {
      AIProcess_SetPitch(process, MovementUtils::ComputePitchOffsetBetweenVectors(
                                 deltaVec, WorldForwardS));
      AIProcess_SetPitchRotationSpeed(process, angleDelta.x * inverseTime);
      if (isFlying(arActor))
        AIProcess_SetRollRotationSpeed(process, angleDelta.y * inverseTime);
    }
    AIProcess_SetRoll(process, 0);
    AIProcess_SetHeadingRotationSpeed(process, angleDelta.z * inverseTime);
  }
}
}   // namespace f4m_140dc6c20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
