#include "havok/behavior/behavior/utils/hkbclosestlocalframecollector.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

void hkbClosestLocalFrameCollector::setMinimumDistance(float afValue) {
    m_minDistance = afValue;
}

void hkbClosestLocalFrameCollector::setGroup(const hkLocalFrameGroup *apLocalFrameGroup) {
    m_group = apLocalFrameGroup;
}
