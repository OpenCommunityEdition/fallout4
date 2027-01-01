#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementMessageWarpToLocation::MovementMessageWarpToLocation() : EulerAngles(NiPoint3::ZERO) {}

MovementMessageWarpToLocation::MovementMessageWarpToLocation(const BSPathingLocation &arLocation, const NiPoint3 &arEulerAngles) :
                                                             Location(arLocation), EulerAngles(arEulerAngles) {}

MovementMessageWarpToLocation::~MovementMessageWarpToLocation() {}

void MovementMessageWarpToLocation::FixupNumericID(BSPathingNumericIDVisitor &arPathingNumericIDVisitor) {}
