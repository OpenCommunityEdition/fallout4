#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedrefmeshshape.h"

extern const hkClass hkSkinnedRefMeshShapeClass;
extern const hkClass hkSkinnedMeshShapeClass;
extern const hkClass hkMeshShapeClass;
extern const hkTypeInfo hkSkinnedRefMeshShapeTypeInfo;

const hkInternalClassMember hkSkinnedRefMeshShape::Members[] = {
    {"skinnedMeshShape", &hkSkinnedMeshShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkSkinnedRefMeshShape, m_skinnedMeshShape), 0},
    {"bones", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkSkinnedRefMeshShape, m_bones), 0},
    {"localFromRootTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkSkinnedRefMeshShape, m_localFromRootTransforms), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSkinnedRefMeshShape, m_name), 0},
};

const hkClass hkSkinnedRefMeshShapeClass(
    "hkSkinnedRefMeshShape",
    &hkMeshShapeClass,
    sizeof(hkSkinnedRefMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSkinnedRefMeshShape::Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkSkinnedRefMeshShape::staticClass() {
    return hkSkinnedRefMeshShapeClass;
}

static void finishLoadedObjecthkSkinnedRefMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSkinnedRefMeshShape(f);
}

static void cleanupLoadedObjecthkSkinnedRefMeshShape(void *p) {
    static_cast<hkSkinnedRefMeshShape *>(p)->~hkSkinnedRefMeshShape();
}

static const void *getVtablehkSkinnedRefMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkSkinnedRefMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkSkinnedRefMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkSkinnedRefMeshShapeTypeInfo(
    "hkSkinnedRefMeshShape",
    "!hkSkinnedRefMeshShape",
    finishLoadedObjecthkSkinnedRefMeshShape,
    cleanupLoadedObjecthkSkinnedRefMeshShape,
    getVtablehkSkinnedRefMeshShape(),
    sizeof(hkSkinnedRefMeshShape));
