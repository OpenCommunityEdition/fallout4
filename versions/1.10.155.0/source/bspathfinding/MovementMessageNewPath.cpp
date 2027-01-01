#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bssystem/bstsmartpointer.h"

MovementMessage::~MovementMessage() {}

void MovementMessage::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}

IPathFollowerAction *MovementMessage::GetPathFollowerActionInterface() {
    return 0;
}

MovementMessagePathEvent::MovementMessagePathEvent(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest) :
                                                   spRequest(aspRequest) {}

MovementMessagePathEvent::~MovementMessagePathEvent() {}

void MovementMessagePathEvent::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}

MovementMessagePathComplete::MovementMessagePathComplete() {}

MovementMessagePathComplete::~MovementMessagePathComplete() {}

MovementMessagePathFailed::MovementMessagePathFailed() {}

MovementMessagePathFailed::~MovementMessagePathFailed() {}

MovementMessagePathCleared::MovementMessagePathCleared() {}

MovementMessagePathCleared::~MovementMessagePathCleared() {}
