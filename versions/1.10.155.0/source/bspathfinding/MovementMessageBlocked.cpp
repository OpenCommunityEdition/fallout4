#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bssystem/bstsmartpointer.h"

MovementMessageBlocked::MovementMessageBlocked() {}

MovementMessageBlocked::~MovementMessageBlocked() {}

void MovementMessageBlocked::Write(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementMessageBlocked::Read(BSPathingStreamRead &arPathingStreamRead) {}

void MovementMessageBlocked::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}
