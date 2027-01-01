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
    void SetHoverLocation(const NiPoint3 & arLocation) {
        HoverLocation.x = arLocation.x;
        HoverLocation.y = arLocation.y;
        HoverLocation.z = arLocation.z;
    }
    const NiPoint3 & QHoverLocation() const { return HoverLocation; }
    void AddProspectiveGoal(const BSPathingGoal & arGoal) { ProspectiveGoalsA.Add(arGoal); }
    unsigned int QProspectiveGoalCount() const { return ProspectiveGoalsA.QSize(); }
    const BSPathingGoal &QProspectiveGoal(unsigned int auiIndex) const { return ProspectiveGoalsA.GetAt(auiIndex); }
private:
    NiPoint3 HoverLocation;  // 0x160
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> ProspectiveGoalsA;  // 0x170
};
