#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bssystem/bstsmartpointer.h"

MovementMessageDoor::MovementMessageDoor() {
    spDoor = 0;
}

MovementMessageDoor::MovementMessageDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) :
                                         spDoor(aspDoor) {}

MovementMessageDoor::~MovementMessageDoor() {}

void MovementMessageDoor::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    if (spDoor)
        spDoor->FixupNumericID(arVisitor);
}

MovementMessageApproachingDoor::MovementMessageApproachingDoor() {}

MovementMessageApproachingDoor::~MovementMessageApproachingDoor() {}

MovementMessageActivateDoor::MovementMessageActivateDoor() {}

MovementMessageActivateDoor::~MovementMessageActivateDoor() {}

IPathFollowerAction *MovementMessageActivateDoor::GetPathFollowerActionInterface() {
    if (this)
        return this;
    return 0;
}

bool MovementMessageActivateDoor::Execute(const PathFollowerStateUpdateData &arUpdateData,
                                          PathFollowerActionExecuteData &arOutExecuteData) {
    arOutExecuteData.fNextParameter = arUpdateData.fCurrentParameter;
    return true;
}
