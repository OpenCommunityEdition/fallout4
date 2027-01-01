#pragma once
#include "bspathfinding/movementnode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class MovementNodeAvoidance;

class MovementNodeAvoidance : public MovementNode {
    MovementNodeAvoidance(const MovementNodeAvoidance &);
public:
    MovementNodeAvoidance(const NiPoint3 &arLocation, float afRadius);
    MovementNodeAvoidance();
    virtual ~MovementNodeAvoidance();
    virtual unsigned int QNodeType() const;
    static unsigned int QClassNodeType();
private:
    const MovementNodeAvoidance &operator=(const MovementNodeAvoidance &);
public:
    NiPoint3 Location;
    float fRadius;
};
