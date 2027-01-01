#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementParameters;
class NiPoint3;

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
    virtual float GetMaxSpeed() const = 0;
    virtual float GetAcceleration() const = 0;
    virtual float GetDeceleration() const = 0;
    virtual float GetAngleAcceleration() const = 0;
    virtual void GetRotationSpeedMult(NiPoint3 &) const = 0;
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite &) const = 0;
    virtual void Read(BSPathingStreamRead &) = 0;
private:
    IMovementParameters(const IMovementParameters &);
public:
    IMovementParameters() {}
private:
    IMovementParameters & operator=(const IMovementParameters &);
};
