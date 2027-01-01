#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"

extern const hkClass hknpCompressedMeshShapeClass;
extern const hkClass hknpCompressedMeshShapeDataClass;
extern const hkClass hkBitFieldClass;
extern const hkClass hknpCompositeShapeClass;
extern const hkTypeInfo hknpCompressedMeshShapeTypeInfo;

const hkInternalClassMember hknpCompressedMeshShape::Members[] = {
    {"data", &hknpCompressedMeshShapeDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpCompressedMeshShape, m_data), 0},
    {"quadIsFlat", &hkBitFieldClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompressedMeshShape, m_quadIsFlat), 0},
    {"triangleIsInterior", &hkBitFieldClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpCompressedMeshShape, m_triangleIsInterior), 0},
    {"numTriangles", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpCompressedMeshShape, m_numTriangles), 0},
    {"numConvexShapes", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpCompressedMeshShape, m_numConvexShapes), 0},
};

const hkClass hknpCompressedMeshShapeClass(
    "hknpCompressedMeshShape",
    &hknpCompositeShapeClass,
    sizeof(hknpCompressedMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpCompressedMeshShape::Members),
    5,
    0,
    0,
    0,
    5);

const hkClass &hknpCompressedMeshShape::staticClass() {
    return hknpCompressedMeshShapeClass;
}

static void finishLoadedObjecthknpCompressedMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpCompressedMeshShape(f);
}

static void cleanupLoadedObjecthknpCompressedMeshShape(void *p) {
    static_cast<hknpCompressedMeshShape *>(p)->~hknpCompressedMeshShape();
}

static const void *getVtablehknpCompressedMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpCompressedMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpCompressedMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hknpCompressedMeshShapeTypeInfo(
    "hknpCompressedMeshShape",
    "!hknpCompressedMeshShape",
    finishLoadedObjecthknpCompressedMeshShape,
    cleanupLoadedObjecthknpCompressedMeshShape,
    getVtablehknpCompressedMeshShape(),
    sizeof(hknpCompressedMeshShape));
