#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"

namespace hkString { void memSet(void *, int, int); }

hkpCollidable::BoundingVolumeData::BoundingVolumeData() {
    hkString::memSet(this, 0, 56);
    m_min[0] = 1;
    m_max[0] = 0;
}
