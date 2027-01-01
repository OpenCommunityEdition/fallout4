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
    virtual ~IMovementState() {}
    unsigned int GetNumericID() const { return DoGetNumericID(); }
    float GetMovementRadius() const { return DoGetMovementRadius(); }
    float GetMovementWidth() const { return DoGetMovementWidth(); }
    float GetMovementLength() const { return DoGetMovementLength(); }
    float GetMovementHeight() const { return DoGetMovementHeight(); }
    float GetMovementPitch() const { return DoGetMovementPitch(); }
    float GetLookingHeight() const { return DoGetLookingHeight(); }
    float GetPathingRadius() const { return DoGetPathingRadius(); }
    bool GetUseVelocityObstacles() const { return DoGetUseVelocityObstacles(); }
    unsigned int GetCollisionFilter() const { return DoGetCollisionFilter(); }
    void GetPathingLocation(BSPathingLocation & arRetLocation) const { DoGetPathingLocation(arRetLocation); }
    void GetLocation(NiPoint3 & arRetLocation) const { DoGetLocation(arRetLocation); }
    void GetEulerAngles(NiPoint3 & arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    float GetAnimationSpeed() const { return DoGetAnimationSpeed(); }
    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }
    void GetRotationSpeed(NiPoint3 & arOutRotationSpeed) const { DoGetRotationSpeed(arOutRotationSpeed); }
    void GetMovementRotation(NiPoint3 & arRetMovementRotation) const { DoGetMovementRotation(arRetMovementRotation); }
    bool GetCurrentMaxSpeeds(Movement::MaxSpeeds & arRetMaxSpeeds) const { return DoGetCurrentMaxSpeeds(arRetMaxSpeeds); }
    bool MakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspParameters) const {
        return DoMakeDefaultMovementParameters(aspParameters);
    }
    const IMovementParameters & GetDefaultMovementParameters() const { return DoGetDefaultMovementParameters(); }
    float GetFlightAngleGain() const { return DoGetFlightAngleGain(); }
    IMovementState::CHARACTER_STATE GetCharacterState() const { return DoGetCharacterState(); }
    bool CanRotate() const { return DoCanRotate(); }
    bool UpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest) const {
        return DoUpdatePathingRequest(arspRequest);
    }
    void GetFaceTargetSource(NiPoint3 & arLocation, NiPoint3 & arOrientation) const { DoGetFaceTargetSource(arLocation, arOrientation); }
    bool GetFaceTargetAllowRoll() const { return DoGetFaceTargetAllowRoll(); }
    bool ShouldDecelerateToStop(const float afCurrentSpeedC, float & arfNonDecelerateStopDistance) const;
    void GetMaxAngles(NiPoint3 & arMaxAngles) const { DoGetMaxAngles(arMaxAngles); }
    void GetLookingLocation(NiPoint3 & arLocation) const { DoGetLookingLocation(arLocation); }
    bool GetSprinting() const { return DoGetSprinting(); }
    bool IsHovering() const { return DoIsHovering(); }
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
