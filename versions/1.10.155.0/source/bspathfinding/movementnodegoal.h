#pragma once
#include "bspathfinding/movementnode.h"

class MovementNodeGoal;

class MovementNodeGoal : public MovementNode {
    MovementNodeGoal(const MovementNodeGoal &);
public:
    MovementNodeGoal();
    virtual ~MovementNodeGoal();
    virtual unsigned int QNodeType() const;
    static unsigned int QClassNodeType();
private:
    const MovementNodeGoal &operator=(const MovementNodeGoal &);
public:
    float fPathingDistanceToStoppingPoint;
    float fSpeedAtGoal;
    bool bSoftGoalRadius;
};
