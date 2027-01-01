#pragma once
#include "shared/pathfinding/searches/pathingrequestfly.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFlyTakeOff;

class PathingRequestFlyTakeOff : public PathingRequestFly {
public:
    PathingRequestFlyTakeOff(const PathingRequestFlyTakeOff & arRequest);
    PathingRequestFlyTakeOff();
    PathingRequestFlyTakeOff & operator=(const PathingRequestFlyTakeOff & arRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
};
