#pragma once
#include "shared/pathfinding/pathing/pathingrequest.h"

class PathingRequestStopMoving;

class PathingRequestStopMoving : public PathingRequest {
    PathingRequestStopMoving(const PathingRequestStopMoving &);
public:
    PathingRequestStopMoving();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
private:
    const PathingRequestStopMoving & operator=(const PathingRequestStopMoving &);
};
