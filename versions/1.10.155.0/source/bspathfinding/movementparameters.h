#pragma once
#include "bspathfinding/imovementparameters.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(const float afMaxSpeedC, const float afAccelerationC, const float afDecelerationC,
                       const NiPoint3 &arMaxRotationSpeedMultC, const float afAngleAccelerationC)
        : MaxRotationSpeedMult(arMaxRotationSpeedMultC), fMaxSpeed(afMaxSpeedC), fAcceleration(afAccelerationC),
          fDeceleration(afDecelerationC), fAngleAcceleration(afAngleAccelerationC) {}
    MovementParameters() : MaxRotationSpeedMult(-1.0f, -1.0f, -1.0f), fMaxSpeed(-1.0f), fAcceleration(-1.0f), fDeceleration(-1.0f), fAngleAcceleration(-1.0f) {}
    virtual ~MovementParameters() {}
    virtual float GetMaxSpeed() const { return fMaxSpeed; }
    virtual float GetAcceleration() const { return fAcceleration; }
    virtual float GetDeceleration() const { return fDeceleration; }
    virtual void GetRotationSpeedMult(NiPoint3 & arRotationSpeedMult) const {
        arRotationSpeedMult.x = MaxRotationSpeedMult.x;
        arRotationSpeedMult.y = MaxRotationSpeedMult.y;
        arRotationSpeedMult.z = MaxRotationSpeedMult.z;
    }
    virtual float GetAngleAcceleration() const { return fAngleAcceleration; }
    void SetParameters(const float afMaxSpeedC, const float afAccelerationC, const float afDecelerationC, const NiPoint3 & arMaxRotationSpeedMultC, const float afAngleAccelerationC);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    NiPoint3 MaxRotationSpeedMult;  // 0x10
    float fMaxSpeed;  // 0x1c
    float fAcceleration;  // 0x20
    float fDeceleration;  // 0x24
    float fAngleAcceleration;  // 0x28
};
