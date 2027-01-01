#include "havok/cloth/cloth/collide/shape/convexplanes/hclconvexplanesshape.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclConvexPlanesShapeClass;
extern const hkClass hkAabbClass;
extern const hkClass hclShapeClass;
extern const hkTypeInfo hclConvexPlanesShapeTypeInfo;

const hkInternalClassMember hclConvexPlanesShape::Members[] = {
    {"planeEquations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hclConvexPlanesShape, m_planeEquations), 0},
    {"localFromWorld", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexPlanesShape, m_localFromWorld), 0},
    {"worldFromLocal", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexPlanesShape, m_worldFromLocal), 0},
    {"objAabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hclConvexPlanesShape, m_objAabb), 0},
    {"geomCentroid", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConvexPlanesShape, m_geomCentroid), 0},
};

const hkClass hclConvexPlanesShapeClass(
    "hclConvexPlanesShape",
    &hclShapeClass,
    sizeof(hclConvexPlanesShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclConvexPlanesShape::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclConvexPlanesShape::staticClass() {
    return hclConvexPlanesShapeClass;
}

static void cleanupLoadedObjecthclConvexPlanesShape(void *p) {
    static_cast<hclConvexPlanesShape *>(p)->~hclConvexPlanesShape();
}

static const void *getVtablehclConvexPlanesShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclConvexPlanesShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclConvexPlanesShape(f);
    return u.pointer;
}

static void finishLoadedObjecthclConvexPlanesShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclConvexPlanesShape(f);
}

const hkTypeInfo hclConvexPlanesShapeTypeInfo(
    "hclConvexPlanesShape",
    "!hclConvexPlanesShape",
    finishLoadedObjecthclConvexPlanesShape,
    cleanupLoadedObjecthclConvexPlanesShape,
    getVtablehclConvexPlanesShape(),
    sizeof(hclConvexPlanesShape));
