#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class NiPoint3;

class IMovementQueryDeltas : public IMovementInterface {
public:
    virtual float GetMovementSpeed() const = 0;
    virtual const NiPoint3 & GetMovementDirection() const = 0;
    virtual const NiPoint3 & GetRotationSpeed() const = 0;
    virtual void GetPredictedLocation(NiPoint3 &) const = 0;
    IMovementQueryDeltas() {}
    virtual ~IMovementQueryDeltas();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

class IMovementDeltaStore : public IMovementInterface {
public:
    virtual void StoreLastRequestedDelta(const NiPoint3 &) = 0;
    IMovementDeltaStore() {}
    virtual ~IMovementDeltaStore();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
