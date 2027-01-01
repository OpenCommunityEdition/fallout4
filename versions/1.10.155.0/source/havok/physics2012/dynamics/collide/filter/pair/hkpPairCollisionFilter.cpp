#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/physics2012/dynamics/collide/filter/pair/hkppaircollisionfilter.h"

void hkpPairCollisionFilter::clearAll() {
    m_disabledPairs.clear();
}
