#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

extern hkClass hkGeometryClass;
extern hkClass hkGeometryTriangleClass;

const hkClass &hkGeometry::Triangle::staticClass() {
    return hkGeometryTriangleClass;
}

const hkClass &hkGeometry::staticClass() {
    return hkGeometryClass;
}
