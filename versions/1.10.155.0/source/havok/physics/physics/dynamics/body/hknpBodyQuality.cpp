#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"

namespace hkString { void memSet(void *, int, int); }

hknpBodyQuality::hknpBodyQuality() {}

void hknpBodyQuality::initialize(float afValue) {
    hkString::memSet(this, 0, 16);
    m_supportedFlags = 0xFFFFFFFF;
    m_contactCachingRelativeMovementThreshold = 0.1f;
}
