#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

void hknpCharacterProxy::getAabb(hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(m_transform, m_aabb, arAabb);
}
