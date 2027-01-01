#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/physics/physics/dynamics/world/hknpworld.local.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

extern const hknpWorld *g_hknpWorldDebugInstance;

void hknpPostCollideTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Post Collide";
}

void hknpPostSolveTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Post Solve";
}

void hknpWorldEx::_checkConsistencyOfActiveBodies() {}

void hknpWorld::checkConsistency() {}

void hknpWorld::setAsDebugInstance() const {
    g_hknpWorldDebugInstance = this;
}
