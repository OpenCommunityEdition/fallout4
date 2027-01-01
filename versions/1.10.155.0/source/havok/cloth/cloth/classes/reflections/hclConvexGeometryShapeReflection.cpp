#include "havok/cloth/cloth/collide/shape/convexgeometry/hclconvexgeometryshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclConvexGeometryShapeClass;
extern const hkClass hkAabbClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclConvexGeometryShapeTypeInfo;

const hkInternalClassMember hclConvexGeometryShape::Members[] = {
    {"tetrahedraGrid", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_tetrahedraGrid), 0},
    {"gridCells", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_gridCells), 0},
    {"tetrahedraEquations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_tetrahedraEquations), 0},
    {"localFromWorld", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_localFromWorld), 0},
    {"worldFromLocal", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_worldFromLocal), 0},
    {"objAabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hclConvexGeometryShape, m_objAabb), 0},
    {"geomCentroid", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_geomCentroid), 0},
    {"invCellSize", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_invCellSize), 0},
    {"gridRes", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexGeometryShape, m_gridRes), 0},
};

const hkClass hclConvexGeometryShapeClass(
    "hclConvexGeometryShape",
    &hclShapeClass,
    sizeof(hclConvexGeometryShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclConvexGeometryShape::Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hclConvexGeometryShape::staticClass() {
    return hclConvexGeometryShapeClass;
}

static void cleanupLoadedObjecthclConvexGeometryShape(void *p) {
    static_cast<hclConvexGeometryShape *>(p)->~hclConvexGeometryShape();
}

static const void *getVtablehclConvexGeometryShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclConvexGeometryShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclConvexGeometryShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclConvexGeometryShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclConvexGeometryShape(f);
}

const hkTypeInfo hclConvexGeometryShapeTypeInfo(
    "hclConvexGeometryShape",
    "!hclConvexGeometryShape",
    finishLoadedObjecthclConvexGeometryShape,
    cleanupLoadedObjecthclConvexGeometryShape,
    getVtablehclConvexGeometryShape(),
    sizeof(hclConvexGeometryShape));
