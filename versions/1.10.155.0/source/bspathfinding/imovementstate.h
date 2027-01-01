#pragma once
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementinterface.h"

class BSPathingLocation;
class BSPathingRequest;
class IMovementParameters;
class NiMatrix3;
class NiPoint3;
class NiTransform;
struct IMovementState;
struct NullMovementState;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace Movement { struct MaxSpeeds; }

struct IMovementState : public IMovementInterface {
    enum CHARACTER_STATE {
        CS_ON_GROUND,
        CS_JUMPING,
        CS_IN_AIR,
        CS_CLIMBING,
        CS_FLYING,
        CS_SWIMMING,
        CS_FLOATING,
    };
private:
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
    virtual void DoGetLocation(NiPoint3 &) const = 0;
    virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
    virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds &) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual const IMovementParameters & DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual void DoGetFaceTargetSource(NiPoint3 &, NiPoint3 &) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float &) const = 0;
    virtual void DoGetMaxAngles(NiPoint3 &) const = 0;
    virtual void DoGetLookingLocation(NiPoint3 &) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;
public:
    virtual ~IMovementState();
    unsigned int GetNumericID() const;
    float GetMovementRadius() const;
    float GetMovementWidth() const;
    float GetMovementLength() const;
    float GetMovementHeight() const;
    float GetMovementPitch() const;
    float GetLookingHeight() const;
    float GetPathingRadius() const;
    bool GetUseVelocityObstacles() const;
    unsigned int GetCollisionFilter() const;
    void GetPathingLocation(BSPathingLocation & arRetLocation) const;
    void GetLocation(NiPoint3 & arRetLocation) const;
    void GetEulerAngles(NiPoint3 & arRetEulerAngles) const;
    float GetMovementSpeed() const;
    float GetAnimationSpeed() const;
    float GetCurrentSpeed() const;
    void GetRotationSpeed(NiPoint3 & arOutRotationSpeed) const;
    void GetMovementRotation(NiPoint3 & arRetMovementRotation) const;
    bool GetCurrentMaxSpeeds(Movement::MaxSpeeds & arRetMaxSpeeds) const;
    bool MakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspParameters) const;
    const IMovementParameters & GetDefaultMovementParameters() const;
    float GetFlightAngleGain() const;
    IMovementState::CHARACTER_STATE GetCharacterState() const;
    bool CanRotate() const;
    bool UpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest) const;
    void GetFaceTargetSource(NiPoint3 & arLocation, NiPoint3 & arOrientation) const;
    bool GetFaceTargetAllowRoll() const;
    bool ShouldDecelerateToStop(const float afCurrentSpeedC, float & arfNonDecelerateStopDistance) const;
    void GetMaxAngles(NiPoint3 & arMaxAngles) const;
    void GetLookingLocation(NiPoint3 & arLocation) const;
    bool GetSprinting() const;
    bool IsHovering() const;
    void GetDirectionVector(NiPoint3 & arRetVector, bool abHeadingOnly) const;
    void GetDirectionAngles(NiPoint3 & arAngles, bool abHeadingOnly) const;
    float GetMovementHeading() const;
    void GetRotation(NiMatrix3 & arRetRotation) const;
    void GetTransform(NiTransform & arRetTransform) const;
    void GetCCRotation(NiMatrix3 & arRetRotation) const;
    void GetCCTransform(NiTransform & arRetTransform) const;
    float GetMinSpeed() const;
    float GetMaxSpeed() const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds & arMaxSpeeds, NiPoint3 & arMaxRotationSpeed) const;
    bool GetCurrentWalkRunPercent(float & arfRetWalkPercent, float & arfRetRunPercent) const;
    bool CanStrafe() const;
    bool RequestedMoving() const;
    bool CurrentlyMoving() const;
    bool CanMoveBackwards() const;
    bool IsCharacterStateGroundBased() const;
    bool CanMoveVertical() const;
    float NormalizeSpeed(float afSpeed) const;
    float DenormalizeSpeed(float afSpeed) const;
    void DenormalizeMaxRotationSpeed(const float afSpeedC, NiPoint3 & arOutMaxRotationSpeed) const;
    float DenormalizeAcceleration(float afAcceleration) const;
    float NormalizeAngleAcceleration(float afAcceleration) const;
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

struct NullMovementState : public IMovementState, public BSTSingletonImplicit<NullMovementState> {
private:
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation &) const;
    virtual void DoGetLocation(NiPoint3 & arRetLocation) const;
    virtual void DoGetEulerAngles(NiPoint3 & arRetEulerAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3 & arOutRotationSpeed) const;
    virtual void DoGetMovementRotation(NiPoint3 &) const;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds &) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetMovementPitch() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual const IMovementParameters & DoGetDefaultMovementParameters() const;
    virtual float DoGetFlightAngleGain() const;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;
    virtual unsigned int DoGetCollisionFilter() const;
    virtual bool DoCanRotate() const;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual void DoGetFaceTargetSource(NiPoint3 &, NiPoint3 &) const;
    virtual bool DoGetFaceTargetAllowRoll() const;
    virtual bool DoShouldDecelerateToStop(const float, float &) const;
    virtual void DoGetMaxAngles(NiPoint3 &) const;
    virtual void DoGetLookingLocation(NiPoint3 &) const;
    virtual bool DoGetSprinting() const;
    virtual bool DoIsHovering() const;
};

struct MovementStateTransformOverride : public IMovementState {
private:
    virtual const IMovementState & GetBaseMovementState() const = 0;
    virtual unsigned int DoGetNumericID() const;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds & arRetMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetMovementPitch() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspParameters) const;
    virtual const IMovementParameters & DoGetDefaultMovementParameters() const;
    virtual float DoGetFlightAngleGain() const;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;
    virtual void DoGetPathingLocation(BSPathingLocation & arRetLocation) const;
    virtual unsigned int DoGetCollisionFilter() const;
    virtual bool DoCanRotate() const;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest) const;
    virtual void DoGetFaceTargetSource(NiPoint3 & arLocation, NiPoint3 & arOrientation) const;
    virtual bool DoGetFaceTargetAllowRoll() const;
    virtual bool DoShouldDecelerateToStop(const float afCurrentSpeedC, float & arfNonDecelerateStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3 & arMaxAngles) const;
    virtual void DoGetLookingLocation(NiPoint3 & arLocation) const;
    virtual bool DoGetSprinting() const;
    virtual bool DoIsHovering() const;
};
