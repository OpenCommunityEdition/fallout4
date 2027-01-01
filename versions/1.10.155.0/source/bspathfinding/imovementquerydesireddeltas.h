#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class NiPoint3;

class IMovementQueryDesiredDeltas : public IMovementInterface {
public:
    virtual float GetDesiredMovementSpeed() const = 0;
    virtual void GetDesiredMovementAngle(NiPoint3 &) const = 0;
    virtual void GetDesiredAngle(NiPoint3 &) const = 0;
    IMovementQueryDesiredDeltas() {}
    virtual ~IMovementQueryDesiredDeltas();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
