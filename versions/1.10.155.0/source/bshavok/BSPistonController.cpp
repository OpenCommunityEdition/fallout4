#include "bshavok/bspistoncontroller.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"

BSPistonController::BSPistonController() : NiCollisionObject(0), pUpperMountTarget(0), pUpperMountPoint(0), fShaftLength(0.0f),
                                       fPistonLength(0.0f), bEnabled(true) {}
