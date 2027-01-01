#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
struct BSPathingFaceTarget;

class IMovementSetState : public IMovementInterface {
public:
    virtual void SetFaceTarget(const BSPathingFaceTarget &) = 0;
    virtual void SetFaceTarget(const BSPathingFaceTarget &, const float, const float) = 0;
    IMovementSetState() {}
    virtual ~IMovementSetState() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
