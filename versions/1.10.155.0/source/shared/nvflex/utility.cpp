#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

namespace NVFlex {

bool getHullEdges2dRightTurn(const NiPoint3 &v0, const NiPoint3 &v1, const NiPoint3 &v2) {
    return (v1.y - v0.y) * (v2.x - v0.x) - (v2.y - v0.y) * (v1.x - v0.x) > 0.0f;
}

bool isEmpty(const hkAabb16 &aabb) {
    return aabb.m_max[0] < aabb.m_min[0] || aabb.m_max[1] < aabb.m_min[1] || aabb.m_max[2] < aabb.m_min[2];
}

}  // namespace NVFlex
