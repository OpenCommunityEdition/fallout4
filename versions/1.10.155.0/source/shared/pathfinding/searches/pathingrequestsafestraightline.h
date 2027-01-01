#pragma once
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestSafeStraightLine;
class TESObjectREFR;

class PathingRequestSafeStraightLine : public PathingRequestClosePoint {
public:
    PathingRequestSafeStraightLine(const PathingRequestSafeStraightLine & aRequest);
    PathingRequestSafeStraightLine();
    PathingRequestSafeStraightLine & operator=(const PathingRequestSafeStraightLine & aRequest);
    void SetTarget(TESObjectREFR * apTarget) { pTarget = apTarget; }
    TESObjectREFR * GetTarget() const { return pTarget; }
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    TESObjectREFR * pTarget;  // 0x188
};
