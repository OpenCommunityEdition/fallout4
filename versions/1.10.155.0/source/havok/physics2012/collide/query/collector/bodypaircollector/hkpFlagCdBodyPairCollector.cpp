#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/query/collector/bodypaircollector/hkpflagcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"

void hkpFlagCdBodyPairCollector::addCdBodyPair(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2) {
    m_earlyOut = true;
}
