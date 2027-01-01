#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/tempeffects/bsterraineffect.local.h"

namespace {

void PhysicsWorldHandler::RemoveFromWorld(NiAVObject &arObject) {
    if (spWorld)
        bhkWorld::RemoveObjects(&arObject, true, false);
}

}  // namespace
