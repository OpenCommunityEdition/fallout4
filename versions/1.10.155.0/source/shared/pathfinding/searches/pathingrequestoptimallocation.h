#pragma once
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestOptimalLocation;

class PathingRequestOptimalLocation : public PathingRequest {
public:
    PathingRequestOptimalLocation(const PathingRequestOptimalLocation & aRequest);
    PathingRequestOptimalLocation();
    PathingRequestOptimalLocation & operator=(const PathingRequestOptimalLocation & aRequest);
    void SetMinDistance(float afDistance);
    void SetMaxDistance(float afDistance);
    void SetAbsoluteMinDistance(float afDistance);
    void SetAbsoluteMaxDistance(float afDistance);
    float GetMinDistance() const;
    float GetMaxDistance() const;
    float GetAbsoluteMinDistance() const;
    float GetAbsoluteMaxDistance() const;
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    float fMinDistance;  // 0x140
    float fMaxDistance;  // 0x144
    float fAbsoluteMinDistance;  // 0x148
    float fAbsoluteMaxDistance;  // 0x14c
};
