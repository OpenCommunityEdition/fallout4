#pragma once
#include "shared/pathfinding/pathing/pathingrequest.h"

class PathingRequestRotate;
struct BSPathingFaceTarget;

class PathingRequestRotate : public PathingRequest {
public:
    PathingRequestRotate(const PathingRequestRotate & arFaceTarget);
    PathingRequestRotate(const BSPathingFaceTarget & arFaceTarget);
    PathingRequestRotate();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
private:
    const PathingRequestRotate & operator=(const PathingRequestRotate &);
};
