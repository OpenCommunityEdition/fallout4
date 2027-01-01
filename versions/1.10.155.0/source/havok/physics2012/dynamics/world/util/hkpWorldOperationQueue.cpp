#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/util/hkpworldoperationqueue.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpWorldOperationQueue::hkpWorldOperationQueue(hkpWorld *apWorld) {
    m_world = apWorld;
}

hkpWorldOperationQueue::~hkpWorldOperationQueue() {
}
