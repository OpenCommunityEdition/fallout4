#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"

extern const hkClass hknpDefaultExternMeshShapeGeometryClass;
extern const hkClass hkGeometryClass;
extern const hkClass hknpExternMeshShapeGeometryClass;
extern const hkTypeInfo hknpDefaultExternMeshShapeGeometryTypeInfo;

static const hkInternalClassMember hknpDefaultExternMeshShapeGeometryClass_Members[] = {
    {"geometry", &hkGeometryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpDefaultExternMeshShapeGeometry, m_geometry), 0},
};

const hkClass hknpDefaultExternMeshShapeGeometryClass(
    "hknpDefaultExternMeshShapeGeometry",
    &hknpExternMeshShapeGeometryClass,
    sizeof(hknpDefaultExternMeshShapeGeometry),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpDefaultExternMeshShapeGeometryClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpDefaultExternMeshShapeGeometry::staticClass() {
    return hknpDefaultExternMeshShapeGeometryClass;
}

static void finishLoadedObjecthknpDefaultExternMeshShapeGeometry(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDefaultExternMeshShapeGeometry(f);
}

static void cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry(void *p) {
    static_cast<hknpDefaultExternMeshShapeGeometry *>(p)->~hknpDefaultExternMeshShapeGeometry();
}

static const void *getVtablehknpDefaultExternMeshShapeGeometry() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDefaultExternMeshShapeGeometry)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDefaultExternMeshShapeGeometry(f);
    return u.pointer;
}

const hkTypeInfo hknpDefaultExternMeshShapeGeometryTypeInfo(
    "hknpDefaultExternMeshShapeGeometry",
    "!hknpDefaultExternMeshShapeGeometry",
    finishLoadedObjecthknpDefaultExternMeshShapeGeometry,
    cleanupLoadedObjecthknpDefaultExternMeshShapeGeometry,
    getVtablehknpDefaultExternMeshShapeGeometry(),
    sizeof(hknpDefaultExternMeshShapeGeometry));
