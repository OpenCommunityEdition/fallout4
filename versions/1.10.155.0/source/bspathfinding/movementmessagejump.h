#pragma once
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/movementmessage.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct PathFollowerActionExecuteData;
struct PathFollowerActionPrepareData;
struct PathFollowerStateUpdateData;

class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    MovementMessageJump(float afJumpHeight, bool abClampJumpDistance);
    MovementMessageJump(float afJumpHeight);
    MovementMessageJump();
    virtual ~MovementMessageJump();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual IPathFollowerAction * GetPathFollowerActionInterface();
    virtual bool Prepare(const PathFollowerStateUpdateData & arUpdateData, PathFollowerActionPrepareData & arOutPrepareData);
    virtual bool Execute(const PathFollowerStateUpdateData & arUpdateData, PathFollowerActionExecuteData & arOutPrepareData);
    float QJumpHeight() const { return fJumpHeight; }
private:
    float fJumpHeight;  // 0x18
    bool ClampJumpDistance;  // 0x1c
};
