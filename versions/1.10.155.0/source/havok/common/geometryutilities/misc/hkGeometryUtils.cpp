#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkGeometryUtils::Node::Node(unsigned int auiValue) : m_vertexIndex(auiValue) {}

namespace {

bool hkTriangle_isDegenerate(const hkGeometry::Triangle &arTriangle) {
    return arTriangle.m_a == arTriangle.m_b || arTriangle.m_a == arTriangle.m_c || arTriangle.m_b == arTriangle.m_c;
}

}  // namespace

unsigned int sortByKey::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    if (arTriInfo.m_key >= arTriInfo2.m_key && (arTriInfo.m_key != arTriInfo2.m_key || arTriInfo.m_index >= arTriInfo2.m_index))
        return 0;
    return 1;
}

unsigned int sortByIndex::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    return arTriInfo.m_index < arTriInfo2.m_index;
}
