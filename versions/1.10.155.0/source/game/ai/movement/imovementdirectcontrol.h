#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementDirectControl;
class NiPoint3;

class IMovementDirectControl : public IMovementInterface {
public:
    virtual void SetDirectControl() = 0;
    virtual void SetMovementDirection(const NiPoint3 &) = 0;
    virtual void SetMovementSpeed(float) = 0;
    virtual void SetMovementRotationSpeed(const NiPoint3 &) = 0;
    virtual void RampToMovementDirection(const NiPoint3 &, float) = 0;
    virtual void RampToMovementSpeed(float, float) = 0;
    virtual void RampToRotationSpeed(const NiPoint3 &, float) = 0;
    virtual void ClearDirectControl() = 0;
private:
    IMovementDirectControl(const IMovementDirectControl &);
public:
    IMovementDirectControl() {}
    virtual ~IMovementDirectControl() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const IMovementDirectControl & operator=(const IMovementDirectControl &);
public:
    static const BSFixedString TypeString;
};
