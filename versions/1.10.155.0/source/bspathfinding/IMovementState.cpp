#include "bscore/bsassert.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace MovementUtils { void GetMaxRotationSpeedFromNormalizedSpeed(float afNormalizedSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, NiPoint3 &arOutMaxRotationSpeed); }
namespace MovementUtils { float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds); }
namespace MovementUtils { float NormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC); }
namespace MovementUtils { float DenormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC); }
namespace MovementUtils { float NormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC); }
namespace MovementUtils { void ComputeDirectionVector(const NiPoint3 &, const NiPoint3 &, NiPoint3 &, bool); }
namespace MovementUtils { void ComputeRotationFromEulerAngles(float, float, float, NiMatrix3 &); }
namespace MovementUtils { void GetMaxRotationSpeedFromSpeed(float, const Movement::MaxSpeeds &, NiPoint3 &); }
#undef BS_FILE
#define BS_FILE "IMovementState.cpp"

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

float IMovementState::GetMinSpeed() const {
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return maxSpeeds.Speeds[2][1];
    return 0.0f;
}

float IMovementState::GetMaxSpeed() const {
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return maxSpeeds.Speeds[2][2];
    return 0.0f;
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

bool IMovementState::CanMoveBackwards() const {
    Movement::MaxSpeeds maxSpeeds;
    return GetCurrentMaxSpeeds(maxSpeeds) && (maxSpeeds.Speeds[3][1] >= 5.0f || maxSpeeds.Speeds[3][2] >= 5.0f);
}

bool IMovementState::CanMoveVertical() const {
    IMovementState::CHARACTER_STATE eDoGetCharacterState = DoGetCharacterState();
    return eDoGetCharacterState >= CS_CLIMBING && eDoGetCharacterState <= CS_FLOATING;
}

bool IMovementState::IsCharacterStateGroundBased() const {
    IMovementState::CHARACTER_STATE eDoGetCharacterState = DoGetCharacterState();
    return eDoGetCharacterState >= CS_ON_GROUND && eDoGetCharacterState <= CS_IN_AIR;
}

float IMovementState::NormalizeSpeed(float afSpeed) const {
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 28; ++i)
        maxSpeeds.Speeds[0][i] = 0.0f;
    if (const_cast<IMovementState *>(this)->GetCurrentMaxSpeeds(maxSpeeds))
        return MovementUtils::NormalizeSpeed(afSpeed, maxSpeeds);
    return 0.0f;
}

void IMovementState::DenormalizeMaxRotationSpeed(float afSpeedC, NiPoint3 &arOutMaxRotationSpeed) const {
    Movement::MaxSpeeds maxSpeeds;
    for (int i = 0; i < 28; ++i)
        maxSpeeds.Speeds[0][i] = 0.0f;
    arOutMaxRotationSpeed = NiPoint3::ZERO;
    bool ok = const_cast<IMovementState *>(this)->GetCurrentMaxSpeeds(maxSpeeds);
    if (ok)
        MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed(afSpeedC, maxSpeeds, arOutMaxRotationSpeed);
}

float IMovementState::DenormalizeAcceleration(float afAcceleration) const {
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 28; ++i)
        maxSpeeds.Speeds[0][i] = 0.0f;
    if (const_cast<IMovementState *>(this)->GetCurrentMaxSpeeds(maxSpeeds))
        return MovementUtils::DenormalizeAcceleration(afAcceleration, maxSpeeds);
    return 0.0f;
}

float IMovementState::NormalizeAngleAcceleration(float afAcceleration) const {
    Movement::MaxSpeeds maxSpeeds;
    for (int i = 0; i < 28; ++i)
        maxSpeeds.Speeds[0][i] = 0.0f;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return MovementUtils::NormalizeAngleAcceleration(GetMovementSpeed(), afAcceleration, maxSpeeds);
    return 0.0f;
}

float IMovementState::DenormalizeAngleAcceleration(float afAcceleration) const {
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return MovementUtils::DenormalizeAngleAcceleration(GetMovementSpeed(), afAcceleration, maxSpeeds);
    return 0.0f;
}

unsigned int NullMovementState::DoGetNumericID() const {
    BSASSERT(390, false, "Movement Controller is using nullptr Movement State");
    return 0;
}

void NullMovementState::DoGetPathingLocation(BSPathingLocation &arPathingLocation) const {
    BSASSERT(398, false, "Movement Controller is using nullptr Movement State");
}

void NullMovementState::DoGetLocation(NiPoint3 &arRetLocation) const {
    BSASSERT(405, false, "Movement Controller is using nullptr Movement State");
    arRetLocation = NiPoint3::ZERO;
}

void NullMovementState::DoGetEulerAngles(NiPoint3 &arRetEulerAngles) const {
    BSASSERT(413, false, "Movement Controller is using nullptr Movement State");
    arRetEulerAngles = NiPoint3::ZERO;
}

float NullMovementState::DoGetMovementSpeed() const {
    BSASSERT(421, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetAnimationSpeed() const {
    BSASSERT(429, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetCurrentSpeed() const {
    BSASSERT(437, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

void NullMovementState::DoGetRotationSpeed(NiPoint3 &arOutRotationSpeed) const {
    BSASSERT(445, false, "Movement Controller is using nullptr Movement State");
    arOutRotationSpeed = NiPoint3::ZERO;
}

void NullMovementState::DoGetMovementRotation(NiPoint3 &arPoint3) const {
    BSASSERT(453, false, "Movement Controller is using nullptr Movement State");
}

bool NullMovementState::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const {
    BSASSERT(461, false, "Movement Controller is using nullptr Movement State");
    return false;
}

float NullMovementState::DoGetMovementRadius() const {
    BSASSERT(469, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetMovementWidth() const {
    BSASSERT(477, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetMovementLength() const {
    BSASSERT(485, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetMovementHeight() const {
    BSASSERT(493, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetMovementPitch() const {
    BSASSERT(501, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetLookingHeight() const {
    BSASSERT(509, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

float NullMovementState::DoGetPathingRadius() const {
    BSASSERT(517, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

bool NullMovementState::DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters,
                                                        BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    BSASSERT(526, false, "Movement Controller is using nullptr Movement State");
    return false;
}

float NullMovementState::DoGetFlightAngleGain() const {
    BSASSERT(543, false, "Movement Controller is using nullptr Movement State");
    return 0.0f;
}

IMovementState::CHARACTER_STATE NullMovementState::DoGetCharacterState() const {
    BSASSERT(550, false, "Movement Controller is using nullptr Movement State");
    return IMovementState::CS_ON_GROUND;
}

bool NullMovementState::DoGetUseVelocityObstacles() const {
    BSASSERT(557, false, "Movement Controller is using nullptr Movement State");
    return false;
}

unsigned int NullMovementState::DoGetCollisionFilter() const {
    BSASSERT(564, false, "Movement Controller is using nullptr Movement State");
    return 0;
}

bool NullMovementState::DoCanRotate() const {
    BSASSERT(572, false, "Movement Controller is using nullptr Movement State");
    return false;
}

bool NullMovementState::DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest,
                                               BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    BSASSERT(581, false, "Movement Controller is using nullptr Movement State");
    return false;
}

void NullMovementState::DoGetFaceTargetSource(NiPoint3 &arPoint3, NiPoint3 &arPoint32) const {
    BSASSERT(590, false, "Movement Controller is using nullptr Movement State");
}

bool NullMovementState::DoGetFaceTargetAllowRoll() const {
    BSASSERT(597, false, "Movement Controller is using nullptr Movement State");
    return false;
}

bool NullMovementState::DoShouldDecelerateToStop(float afValue, float &arValue) const {
    BSASSERT(606, false, "Movement Controller is using nullptr Movement State");
    return true;
}

void NullMovementState::DoGetMaxAngles(NiPoint3 &arPoint3) const {
    BSASSERT(614, false, "Movement Controller is using nullptr Movement State");
}

void NullMovementState::DoGetLookingLocation(NiPoint3 &arPoint3) const {
    BSASSERT(621, false, "Movement Controller is using nullptr Movement State");
}

bool NullMovementState::DoGetSprinting() const {
    BSASSERT(628, false, "Movement Controller is using nullptr Movement State");
    return false;
}

bool NullMovementState::DoIsHovering() const {
    BSASSERT(636, false, "Movement Controller is using nullptr Movement State");
    return false;
}

unsigned int MovementStateTransformOverride::DoGetNumericID() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetNumericID();
}

bool MovementStateTransformOverride::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds &arRetMaxSpeeds) const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetCurrentMaxSpeeds(arRetMaxSpeeds);
}

float MovementStateTransformOverride::DoGetMovementRadius() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMovementRadius();
}

float MovementStateTransformOverride::DoGetMovementWidth() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMovementWidth();
}

float MovementStateTransformOverride::DoGetMovementLength() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMovementLength();
}

float MovementStateTransformOverride::DoGetMovementHeight() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMovementHeight();
}

float MovementStateTransformOverride::DoGetMovementPitch() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMovementPitch();
}

float MovementStateTransformOverride::DoGetLookingHeight() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetLookingHeight();
}

bool MovementStateTransformOverride::DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters> &aspParameters) const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().MakeDefaultMovementParameters(aspParameters);
}

const IMovementParameters &MovementStateTransformOverride::DoGetDefaultMovementParameters() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetDefaultMovementParameters();
}

float MovementStateTransformOverride::DoGetFlightAngleGain() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetFlightAngleGain();
}

IMovementState::CHARACTER_STATE MovementStateTransformOverride::DoGetCharacterState() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetCharacterState();
}

bool MovementStateTransformOverride::DoGetUseVelocityObstacles() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetUseVelocityObstacles();
}

unsigned int MovementStateTransformOverride::DoGetCollisionFilter() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetCollisionFilter();
}

bool MovementStateTransformOverride::DoCanRotate() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().CanRotate();
}

bool MovementStateTransformOverride::DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest> &arspRequest) const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().UpdatePathingRequest(arspRequest);
}

void MovementStateTransformOverride::DoGetFaceTargetSource(NiPoint3 &arLocation, NiPoint3 &arOrientation) const {
    const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetFaceTargetSource(arLocation, arOrientation);
}

bool MovementStateTransformOverride::DoGetFaceTargetAllowRoll() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetFaceTargetAllowRoll();
}

void MovementStateTransformOverride::DoGetMaxAngles(NiPoint3 &arMaxAngles) const {
    const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetMaxAngles(arMaxAngles);
}

void MovementStateTransformOverride::DoGetLookingLocation(NiPoint3 &arLocation) const {
    const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetLookingLocation(arLocation);
}

bool MovementStateTransformOverride::DoGetSprinting() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().GetSprinting();
}

bool MovementStateTransformOverride::DoIsHovering() const {
    return const_cast<MovementStateTransformOverride *>(this)->GetBaseMovementState().IsHovering();
}
