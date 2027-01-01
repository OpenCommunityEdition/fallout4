#include "havok/physics/physics/dynamics/world/hknpworld.local.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

extern const hknpWorld *g_hknpWorldDebugInstance;

void hknpWorldEx::_checkConsistencyOfActiveBodies() {}

void hknpWorld::setAsDebugInstance() const {
    g_hknpWorldDebugInstance = this;
}
