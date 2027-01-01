#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class NiPoint3;

class IMovementQueryAnimDeltas : public IMovementInterface {
public:
    virtual bool GetLastAnimDeltas(NiPoint3 &, NiPoint3 &) const = 0;
    virtual bool GetRemainingDeltas(float, NiPoint3 &, NiPoint3 &) const = 0;
    virtual bool GetGraphMovementDelta(NiPoint3 &) const = 0;
    virtual bool GetGraphRotationDelta(NiPoint3 &) const = 0;
    IMovementQueryAnimDeltas() {}
    virtual ~IMovementQueryAnimDeltas();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
