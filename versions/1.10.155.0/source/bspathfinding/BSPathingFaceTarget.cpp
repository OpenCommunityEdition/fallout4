#include <math.h>
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);

bool BSPathingFaceTarget::HasFaceTarget() const {
    return eType != FACE_TARGET_NONE;
}

void BSPathingFaceTarget::ComputeTargetAngle(const IMovementState &arState, NiPoint3 &arRetAngle) const {
    NiPoint3A actorLoc;
    NiPoint3A actorEuler;
    NiPoint3A sourceLoc;
    NiPoint3A sourceOrientation;
    arState.GetEulerAngles(actorEuler);
    arState.GetLocation(actorLoc);
    actorLoc.z += arState.GetLookingHeight();
    arState.GetFaceTargetSource(sourceOrientation, sourceLoc);
    bool valid = arState.GetFaceTargetAllowRoll();
    const_cast<BSPathingFaceTarget *>(this)->ComputeTargetAngle(sourceOrientation, sourceLoc, actorLoc, actorEuler, arRetAngle, valid);
}

bool BSPathingFaceTarget::IsWithinTolerance(const IMovementState &arState) const {
    NiPoint3 targetAngle;
    NiPoint3 b;
    ComputeTargetAngle(arState, targetAngle);
    arState.GetEulerAngles(b);
    float fdeltaAngle = targetAngle.z - b.z;
    if (fdeltaAngle > 3.1415927f) {
        fdeltaAngle = fmodf(fdeltaAngle - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (fdeltaAngle < -3.1415927f)
        fdeltaAngle = fmodf(fdeltaAngle - -3.1415927f, 6.2831855f) + 3.1415927f;
    if (-fAngleToleranceCCW > fdeltaAngle || fdeltaAngle > fAngleToleranceCW)
        return false;
    return true;
}
