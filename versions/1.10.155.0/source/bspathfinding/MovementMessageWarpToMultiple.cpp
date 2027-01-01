#include "bscore/bstarray.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bspathfinding/movementmessagewarptomultiple.h"
#include "bssystem/bstsmartpointer.h"

MovementMessageWarpToMultiple::MovementMessageWarpToMultiple() {}

MovementMessageWarpToMultiple::~MovementMessageWarpToMultiple() {}

void MovementMessageWarpToMultiple::Read(BSPathingStreamRead &arStream) {
    BSPathingStream::Trait<BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> >::Read(arStream, LocationsA);
}

void MovementMessageWarpToMultiple::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}
