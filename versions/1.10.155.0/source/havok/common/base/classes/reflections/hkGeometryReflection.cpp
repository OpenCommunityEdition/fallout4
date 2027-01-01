#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

extern const hkClass hkGeometryClass;
extern const hkClass hkGeometryTriangleClass;
extern const hkTypeInfo hkGeometryTriangleTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkGeometryTypeInfo;

static const hkInternalClassMember hkGeometry_TriangleClass_Members[] = {
    {"a", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGeometry::Triangle, m_a), 0},
    {"b", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGeometry::Triangle, m_b), 0},
    {"c", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGeometry::Triangle, m_c), 0},
    {"material", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkGeometry::Triangle, m_material), 0},
};

const hkClass hkGeometryTriangleClass(
    "hkGeometryTriangle",
    0,
    sizeof(hkGeometry::Triangle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkGeometry_TriangleClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkGeometry::Triangle::staticClass() {
    return hkGeometryTriangleClass;
}

static void cleanupLoadedObjecthkGeometryTriangle(void *p) {
    static_cast<hkGeometry::Triangle *>(p)->~Triangle();
}

const hkTypeInfo hkGeometryTriangleTypeInfo(
    "hkGeometryTriangle",
    "!hkGeometry::Triangle",
    0,
    cleanupLoadedObjecthkGeometryTriangle,
    0,
    sizeof(hkGeometry::Triangle));

static const hkInternalClassEnumItem hkGeometryGeometryTypeEnumItems[] = {
    {0, "GEOMETRY_STATIC"},
    {1, "GEOMETRY_DYNAMIC_VERTICES"},
};

static const hkInternalClassEnum hkGeometryEnums[] = {
    {"GeometryType", hkGeometryGeometryTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkGeometryGeometryTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkGeometryEnums[0]);

static const hkInternalClassMember hkGeometryClass_Members[] = {
    {"vertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkGeometry, m_vertices), 0},
    {"triangles", &hkGeometryTriangleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkGeometry, m_triangles), 0},
};

const hkClass hkGeometryClass(
    "hkGeometry",
    &hkReferencedObjectClass,
    sizeof(hkGeometry),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkGeometryEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkGeometryClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkGeometry::staticClass() {
    return hkGeometryClass;
}

static void finishLoadedObjecthkGeometry(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkGeometry(f);
}

static void cleanupLoadedObjecthkGeometry(void *p) {
    static_cast<hkGeometry *>(p)->~hkGeometry();
}

static const void *getVtablehkGeometry() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkGeometry)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkGeometry(f);
    return u.pointer;
}

const hkTypeInfo hkGeometryTypeInfo(
    "hkGeometry",
    "!hkGeometry",
    finishLoadedObjecthkGeometry,
    cleanupLoadedObjecthkGeometry,
    getVtablehkGeometry(),
    sizeof(hkGeometry));
