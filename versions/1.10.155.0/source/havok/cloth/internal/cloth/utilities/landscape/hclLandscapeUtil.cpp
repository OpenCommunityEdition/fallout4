#include "havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutil.local.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

void hclAabb16Sorter::setEndMarker(hkAabb16 &arAabb16) {
    arAabb16.m_min[0] = 0xFFFF;
}
