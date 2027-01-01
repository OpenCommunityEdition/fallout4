#pragma once
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFlee;

class PathingRequestFlee : public PathingRequest {
public:
    PathingRequestFlee(const PathingRequestFlee & aRequest);
    PathingRequestFlee();
    PathingRequestFlee & operator=(const PathingRequestFlee & aRequest);
    void SetMinFleeDistance(float afDistance) { fMinFleeDistance = afDistance; }
    float GetMinFleeDistance() const { return fMinFleeDistance; }
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    float fMinFleeDistance;  // 0x140
};
