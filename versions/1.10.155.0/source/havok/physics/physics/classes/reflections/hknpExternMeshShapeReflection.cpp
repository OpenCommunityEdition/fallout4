#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

extern const hkClass hknpExternMeshShapeGeometryClass;
extern const hkClass hknpExternMeshShapeClass;
extern const hkClass hknpExternMeshShapeDataClass;
extern const hkClass hknpCompositeShapeClass;
extern const hkTypeInfo hknpExternMeshShapeTypeInfo;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpExternMeshShapeRebuildFlagsEnumEnumItems[] = {
    {1, "REBUILD_USE_DOUBLE_BUFFERING"},
    {2, "REBUILD_REFIT_ONLY"},
};

static const hkInternalClassEnum hknpExternMeshShapeEnums[] = {
    {"RebuildFlagsEnum", hknpExternMeshShapeRebuildFlagsEnumEnumItems, 2, 0, 0},
};

const hkClassEnum *hknpExternMeshShapeRebuildFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpExternMeshShapeEnums[0]);

const hkInternalClassMember hknpExternMeshShape::Members[] = {
    {"geometry", &hknpExternMeshShapeGeometryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpExternMeshShape, m_geometry), 0},
    {"boundingVolumeData", &hknpExternMeshShapeDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpExternMeshShape, m_boundingVolumeData), 0},
};

const hkClass hknpExternMeshShapeClass(
    "hknpExternMeshShape",
    &hknpCompositeShapeClass,
    sizeof(hknpExternMeshShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpExternMeshShapeEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpExternMeshShape::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hknpExternMeshShape::staticClass() {
    return hknpExternMeshShapeClass;
}

static void finishLoadedObjecthknpExternMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpExternMeshShape(f);
}

static void cleanupLoadedObjecthknpExternMeshShape(void *p) {
    static_cast<hknpExternMeshShape *>(p)->~hknpExternMeshShape();
}

static const void *getVtablehknpExternMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpExternMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpExternMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hknpExternMeshShapeTypeInfo(
    "hknpExternMeshShape",
    "!hknpExternMeshShape",
    finishLoadedObjecthknpExternMeshShape,
    cleanupLoadedObjecthknpExternMeshShape,
    getVtablehknpExternMeshShape(),
    sizeof(hknpExternMeshShape));

const hkClass hknpExternMeshShapeGeometryClass(
    "hknpExternMeshShapeGeometry",
    &hkReferencedObjectClass,
    sizeof(hknpExternMeshShapeGeometry),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpExternMeshShapeGeometry::staticClass() {
    return hknpExternMeshShapeGeometryClass;
}
