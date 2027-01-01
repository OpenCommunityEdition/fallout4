#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"

class BSPathingGoal;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class PathingRequestFlyHover;

class PathingRequestFlyHover : public PathingRequestFly {
public:
    PathingRequestFlyHover(const PathingRequestFlyHover & arRequest);
    PathingRequestFlyHover();
    PathingRequestFlyHover & operator=(const PathingRequestFlyHover & arRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    void SetHoverLocation(const NiPoint3 & arLocation);
    const NiPoint3 & QHoverLocation() const;
    void AddProspectiveGoal(const BSPathingGoal & arGoal);
    unsigned int QProspectiveGoalCount() const;
    const BSPathingGoal & QProspectiveGoal(unsigned int auiIndex) const;
private:
    NiPoint3 HoverLocation;  // 0x160
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> ProspectiveGoalsA;  // 0x170
};
