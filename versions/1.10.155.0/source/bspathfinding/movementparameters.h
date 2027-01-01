#pragma once
#include "bspathfinding/imovementparameters.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(const float afMaxSpeedC, const float afAccelerationC, const float afDecelerationC, const NiPoint3 & arMaxRotationSpeedMultC, const float afAngleAccelerationC);
    MovementParameters();
    virtual ~MovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3 & arRotationSpeedMult) const;
    virtual float GetAngleAcceleration() const;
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
