#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsmain/xinisetting.h"
#include "game/ai/combat/combatutilities.h"
#include "game/misc/actorutils.local.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float NI_HALF_PI;

namespace {

SettingT<INISettingCollection> fVertibirdAvoidNodeSizeS("fVertibirdAvoidNodeSize", 185.0f);
SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS("fVertibirdAvoidNodeSpacing", 80.0f);

float DamageResistanceCollector::QTotalResistance() const {
    return fTotalResistance;
}

}  // namespace

namespace ActorUtils {

float GetActorAimHeading(const NiPoint3 &arActorRotation, const NiPoint2 &arAimAngles) {
    if (0.0f == arActorRotation.x && 0.0f == arActorRotation.y)
        return arActorRotation.z + arAimAngles.x;
    if (arAimAngles.x == NiPoint2::ZERO.x && NiPoint2::ZERO.y == arAimAngles.y)
        return arActorRotation.z;
    NiPoint3 kPoint3;
    CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, arActorRotation, kPoint3);
    return kPoint3.GetZAngleFromVector();
}

float GetActorAimLooking(const NiPoint3 &arActorRotation, const NiPoint2 &arAimAngles) {
    if (arActorRotation.x == 0.0f && 0.0f == arActorRotation.y)
        return arActorRotation.x + arAimAngles.y;
    if (arAimAngles.x == NiPoint2::ZERO.x && NiPoint2::ZERO.y == arAimAngles.y)
        return arActorRotation.x;
    NiPoint3 kPoint3;
    CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, arActorRotation, kPoint3);
    if (kPoint3.z > -1.0f) {
        if (kPoint3.z < 1.0f)
            return -asinf(kPoint3.z);
        return -NI_HALF_PI;
    }
    return -(-NI_HALF_PI);
}

}  // namespace ActorUtils
