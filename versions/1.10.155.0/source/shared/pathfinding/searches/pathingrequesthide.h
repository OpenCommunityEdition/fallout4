#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestHide;

class PathingRequestHide : public PathingRequest {
public:
    PathingRequestHide(const PathingRequestHide & aRequest);
    PathingRequestHide();
    PathingRequestHide & operator=(const PathingRequestHide & aRequest);
    void SetMinHideDistance(float);
    void SetThreatLocation(const BSPathingLocation &);
    float GetMinHideDistance() const { return fMinHideDistance; }
    BSPathingLocation & GetThreatLocation() { return ThreatLocation; }
    const BSPathingLocation & GetThreatLocation() const { return ThreatLocation; }
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    BSPathingLocation ThreatLocation;  // 0x140
    float fMinHideDistance;  // 0x170
};
