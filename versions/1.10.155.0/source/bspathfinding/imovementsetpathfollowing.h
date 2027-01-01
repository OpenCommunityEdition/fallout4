#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;

class IMovementSetPathFollowing : public IMovementInterface {
public:
    enum STOP_MOVING_PREFERENCE {
        STOP_MOVING_ALWAYS,
        STOP_MOVING_IF_IN_SOFT_RADIUS,
    };
    enum STOP_MOVING_RESULT {
        STOP_MOVING_NO_CHANGE,
        STOP_MOVING_PATH_WILL_COMPLETE,
        STOP_MOVING_PATH_WILL_FAIL,
    };
    virtual IMovementSetPathFollowing::STOP_MOVING_RESULT StopMoving(IMovementSetPathFollowing::STOP_MOVING_PREFERENCE) = 0;
    IMovementSetPathFollowing() {}
    virtual ~IMovementSetPathFollowing() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
