#pragma once
#include "bscore/bstarray.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class PathingRequestClosestGoal;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathingRequestClosestGoal : public PathingRequest {
public:
    struct PathBuilder {
        bool BuildPath(const BSTSmartPointer<PathingRequestClosestGoal, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
        bool BuildPathToGoal(PathingRequest & arRequest, BSPathingSolution & arSolution) const;
    };
private:
    PathingRequestClosestGoal(const PathingRequestClosestGoal &);
public:
    PathingRequestClosestGoal();
    void SetGoals(const BSScrapArray<BSPathingLocation> & arGoals);
    const BSTArray<BSPathingLocation, BSTArrayHeapAllocator> & QGoals() const { return Goals; }
    unsigned int QClosestGoalIndex() const;
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
private:
    PathingRequestClosestGoal & operator=(const PathingRequestClosestGoal &);
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> Goals;  // 0x140
    unsigned int uiClosestGoal;  // 0x158
};
