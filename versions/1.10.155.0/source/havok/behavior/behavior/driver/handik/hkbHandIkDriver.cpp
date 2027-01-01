#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriver.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbHandIkDriver::hkbHandIkDriver() : m_isSetUp('\0') {
}

void hkbHandIkDriver::reset() {
    m_isSetUp = false;
}
