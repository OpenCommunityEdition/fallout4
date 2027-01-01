#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
struct BSPathingFaceTarget;

class IMovementQueryState : public IMovementInterface {
public:
    virtual const BSPathingFaceTarget & QFaceTarget() const = 0;
    virtual bool CanIgnoreFaceTarget() const = 0;
    IMovementQueryState();
    virtual ~IMovementQueryState();
    static const BSFixedString & QClassType();
    static const BSFixedString TypeString;
};
