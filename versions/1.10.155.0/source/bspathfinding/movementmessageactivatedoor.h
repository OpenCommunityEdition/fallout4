#pragma once
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingDoor;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct PathFollowerActionExecuteData;
struct PathFollowerActionPrepareData;
struct PathFollowerStateUpdateData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementMessageDoor : public MovementMessage {
public:
    virtual ~MovementMessageDoor();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void FixupNumericID(BSPathingNumericIDVisitor & arVisitor);
    const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & QDoor() const { return spDoor; }
protected:
    MovementMessageDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    MovementMessageDoor();
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;  // 0x10
};

class MovementMessageApproachingDoor : public MovementMessageDoor {
public:
    MovementMessageApproachingDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    MovementMessageApproachingDoor();
    virtual ~MovementMessageApproachingDoor();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction {
public:
    MovementMessageActivateDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor);
    MovementMessageActivateDoor();
    virtual ~MovementMessageActivateDoor();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual IPathFollowerAction * GetPathFollowerActionInterface();
    virtual bool Init(const PathFollowerStateUpdateData & arUpdateData, float afNodeParameter, float & arfOutPrepareParameter);
    virtual bool Prepare(const PathFollowerStateUpdateData & arUpdateData, PathFollowerActionPrepareData & arOutPrepareData);
    virtual bool Execute(const PathFollowerStateUpdateData & arUpdateData, PathFollowerActionExecuteData & arOutExecuteData);
};
