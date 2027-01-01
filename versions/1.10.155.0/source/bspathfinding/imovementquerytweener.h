#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class MovementCorrection;
class NiPoint3;
class NiTransform;

class IMovementQueryTweener : public IMovementInterface {
public:
    virtual bool GetTransform(NiTransform &) const = 0;
    virtual bool GetCCTransform(NiTransform &) const = 0;
    virtual bool GetSpeeds(NiPoint3 &, float &) const = 0;
    virtual const MovementCorrection & GetCorrection() const = 0;
    virtual bool GetTweenerActive() const = 0;
    virtual float GetTweenerTimeRemaining() const = 0;
    IMovementQueryTweener() {}
    virtual ~IMovementQueryTweener() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
