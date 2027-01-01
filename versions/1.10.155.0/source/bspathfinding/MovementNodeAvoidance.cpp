#include "bspathfinding/movementnodeavoidance.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementNodeAvoidance::MovementNodeAvoidance() : Location(NiPoint3::INFINITY_POINT3), fRadius(0.0f) {}

MovementNodeAvoidance::MovementNodeAvoidance(const NiPoint3 &arLocation, float afRadius) : Location(arLocation), fRadius(afRadius) {}

MovementNodeAvoidance::~MovementNodeAvoidance() {}
