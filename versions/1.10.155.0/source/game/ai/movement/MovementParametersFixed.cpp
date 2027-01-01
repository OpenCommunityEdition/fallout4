#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementparametersfixed.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementParametersFixed::MovementParametersFixed() : MaxRotationSpeedMult(-1.0f, -1.0f, -1.0f), fMaxSpeed(-1.0f), fAcceleration(-1.0f),
    fDeceleration(-1.0f), fAngleAcceleration(-1.0f) {
}

MovementParametersFixed::~MovementParametersFixed() {}

MovementParametersFixed::MovementParametersFixed(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afMaxSpeedC,
                                                 float afAccelerationC, float afDecelerationC, const NiPoint3 &arMaxRotationSpeedMultC,
                                                 float afAngleAccelerationC) : MaxRotationSpeedMult(arMaxRotationSpeedMultC),
                                                 fMaxSpeed(afMaxSpeedC), fAcceleration(afAccelerationC), fDeceleration(afDecelerationC),
                                                 fAngleAcceleration(afAngleAccelerationC), hActor(ahActor) {}

float MovementParametersFixed::GetAcceleration() const {
    return 2.0f;
}

float MovementParametersFixed::GetDeceleration() const {
    return 2.0f;
}

void MovementParametersFixed::GetRotationSpeedMult(NiPoint3 &arOutMaxRotationSpeed) const {
    arOutMaxRotationSpeed = MaxRotationSpeedMult;
}

void MovementParametersFixed::SetActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
    hActor = ahActor;
}
