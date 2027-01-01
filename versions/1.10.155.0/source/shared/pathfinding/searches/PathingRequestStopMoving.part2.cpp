#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x140798fe0
// BSTDerivedCreator<PathingRequestStopMoving,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140798ff0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class IMovementParameters;
class BSPathingAvoidNodeArray;
class BSPathingStart;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingRequest {
    const void* vtable;
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*);

class PathingRequest : public BSPathingRequest {
protected:
    PathingRequest() { PathingRequest_ctor(this); }
    ~PathingRequest();
};
extern const void* const DAT_142d01328[];

class PathingRequestStopMoving : public PathingRequest {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    PathingRequestStopMoving()
    {
        vtable = DAT_142d01328;
        BSPathingGoal& goal = Goal;
        goal.Location.uiClientData &= ~1;
        goal.Location.uiClientData |= 2;
        goal.fGoalRadius = FLT_MAX;
        ActorAttributes.uiFlags |= 0x200;
    }
};

template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x140798ff0
BSPathingRequest* BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::Create() const
{
    return new PathingRequestStopMoving;
}
}   // namespace f4m_140798ff0
