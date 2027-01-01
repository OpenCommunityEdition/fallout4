#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace MovementUtils { void ComputeDirectionVector(const NiPoint3 &, const NiPoint3 &, NiPoint3 &, bool); }
namespace MovementUtils { void ComputeRotationFromEulerAngles(float, float, float, NiMatrix3 &); }
namespace MovementUtils { void GetMaxRotationSpeedFromSpeed(float, const Movement::MaxSpeeds &, NiPoint3 &); }

void IMovementState::GetRotation(NiMatrix3 &arRetRotation) const {
    NiPoint3 kPoint3;
    DoGetEulerAngles(kPoint3);
    MovementUtils::ComputeRotationFromEulerAngles(kPoint3.z, kPoint3.x, kPoint3.y, arRetRotation);
}

void IMovementState::GetTransform(NiTransform &arRetTransform) const {
    DoGetLocation(arRetTransform.m_Translate);
    NiPoint3 kPoint3;
    DoGetEulerAngles(kPoint3);
    MovementUtils::ComputeRotationFromEulerAngles(kPoint3.z, kPoint3.x, kPoint3.y, arRetTransform.m_Rotate);
    arRetTransform.m_fScale = 1.0f;
}

void IMovementState::GetCCTransform(NiTransform &arRetTransform) const {
    DoGetLocation(arRetTransform.m_Translate);
    GetCCRotation(arRetTransform.m_Rotate);
    arRetTransform.m_fScale = 1.0f;
}

void IMovementState::GetDirectionVector(NiPoint3 &arRetVector, bool abHeadingOnly) const {
    NiPoint3 kPoint3(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
    DoGetEulerAngles(kPoint3);
    NiPoint3 kPoint32(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
    DoGetMovementRotation(kPoint32);
    MovementUtils::ComputeDirectionVector(kPoint3, kPoint32, arRetVector, abHeadingOnly);
}

void IMovementState::GetMaxRotationSpeed(const Movement::MaxSpeeds &arMaxSpeeds, NiPoint3 &arMaxRotationSpeed) const {
    arMaxRotationSpeed = NiPoint3::ZERO;
    if (DoGetSprinting()) {
        arMaxRotationSpeed.x = arMaxSpeeds.Speeds[4][3];
        arMaxRotationSpeed.y = arMaxSpeeds.Speeds[5][3];
        arMaxRotationSpeed.z = arMaxSpeeds.Speeds[6][3];
    } else if (DoGetMovementSpeed() >= 5.0f) {
        MovementUtils::GetMaxRotationSpeedFromSpeed(DoGetMovementSpeed(), arMaxSpeeds, arMaxRotationSpeed);
    } else {
        arMaxRotationSpeed.x = arMaxSpeeds.Speeds[4][0];
        arMaxRotationSpeed.y = arMaxSpeeds.Speeds[5][0];
        arMaxRotationSpeed.z = arMaxSpeeds.Speeds[6][0];
    }
}

bool IMovementState::RequestedMoving() const {
    return DoGetMovementSpeed() >= 5.0f;
}

bool IMovementState::CurrentlyMoving() const {
    return DoGetCurrentSpeed() >= 5.0f;
}

bool IMovementState::CanMoveVertical() const {
    IMovementState::CHARACTER_STATE eDoGetCharacterState = DoGetCharacterState();
    return eDoGetCharacterState >= CS_CLIMBING && eDoGetCharacterState <= CS_FLOATING;
}

bool IMovementState::IsCharacterStateGroundBased() const {
    IMovementState::CHARACTER_STATE eDoGetCharacterState = DoGetCharacterState();
    return eDoGetCharacterState >= CS_ON_GROUND && eDoGetCharacterState <= CS_IN_AIR;
}

unsigned int NullMovementState::DoGetNumericID() const {
    return 0;
}

void NullMovementState::DoGetPathingLocation(BSPathingLocation &arPathingLocation) const {}

void NullMovementState::DoGetLocation(NiPoint3 &arRetLocation) const {
    arRetLocation = NiPoint3::ZERO;
}

void NullMovementState::DoGetEulerAngles(NiPoint3 &arRetEulerAngles) const {
    arRetEulerAngles = NiPoint3::ZERO;
}

float NullMovementState::DoGetMovementSpeed() const {
    return 0.0f;
}

float NullMovementState::DoGetAnimationSpeed() const {
    return 0.0f;
}

float NullMovementState::DoGetCurrentSpeed() const {
    return 0.0f;
}

void NullMovementState::DoGetRotationSpeed(NiPoint3 &arOutRotationSpeed) const {
    arOutRotationSpeed = NiPoint3::ZERO;
}

void NullMovementState::DoGetMovementRotation(NiPoint3 &arPoint3) const {}

bool NullMovementState::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const {
    return false;
}

float NullMovementState::DoGetMovementRadius() const {
    return 0.0f;
}

float NullMovementState::DoGetMovementWidth() const {
    return 0.0f;
}

float NullMovementState::DoGetMovementLength() const {
    return 0.0f;
}

float NullMovementState::DoGetMovementHeight() const {
    return 0.0f;
}

float NullMovementState::DoGetMovementPitch() const {
    return 0.0f;
}

float NullMovementState::DoGetLookingHeight() const {
    return 0.0f;
}

float NullMovementState::DoGetPathingRadius() const {
    return 0.0f;
}

bool NullMovementState::DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters,
                                                        BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    return false;
}

float NullMovementState::DoGetFlightAngleGain() const {
    return 0.0f;
}

IMovementState::CHARACTER_STATE NullMovementState::DoGetCharacterState() const {
    return IMovementState::CS_ON_GROUND;
}

bool NullMovementState::DoGetUseVelocityObstacles() const {
    return false;
}

unsigned int NullMovementState::DoGetCollisionFilter() const {
    return 0;
}

bool NullMovementState::DoCanRotate() const {
    return false;
}

bool NullMovementState::DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest,
                                               BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    return false;
}

void NullMovementState::DoGetFaceTargetSource(NiPoint3 &arPoint3, NiPoint3 &arPoint32) const {}

bool NullMovementState::DoGetFaceTargetAllowRoll() const {
    return false;
}

bool NullMovementState::DoShouldDecelerateToStop(float afValue, float &arValue) const {
    return true;
}

void NullMovementState::DoGetMaxAngles(NiPoint3 &arPoint3) const {}

void NullMovementState::DoGetLookingLocation(NiPoint3 &arPoint3) const {}

bool NullMovementState::DoGetSprinting() const {
    return false;
}

bool NullMovementState::DoIsHovering() const {
    return false;
}
