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

MovementMessagePathEvent::MovementMessagePathEvent() {
    spRequest = 0;
}

void MovementMessagePathEvent::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}
