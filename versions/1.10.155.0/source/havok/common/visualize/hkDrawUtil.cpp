#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkdrawutil.h"

hkDrawUtil::hkDrawUtil(float afValue) : m_scale(afValue) {}

float hkDrawUtil::getScale() {
    return m_scale;
}

void hkDrawUtil::setScale(float afValue) {
    m_scale = afValue;
}
