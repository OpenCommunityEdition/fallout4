#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/blob/hkxblobmeshshape.h"

extern const hkClass hkxBlobMeshShapeClass;
extern const hkClass hkxBlobClass;
extern const hkClass hkMeshShapeClass;
extern const hkTypeInfo hkxBlobMeshShapeTypeInfo;

static const hkInternalClassMember hkxBlobMeshShapeClass_Members[] = {
    {"blob", &hkxBlobClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxBlobMeshShape, m_blob), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxBlobMeshShape, m_name), 0},
};

const hkClass hkxBlobMeshShapeClass(
    "hkxBlobMeshShape",
    &hkMeshShapeClass,
    sizeof(hkxBlobMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxBlobMeshShapeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxBlobMeshShape::staticClass() {
    return hkxBlobMeshShapeClass;
}

static void finishLoadedObjecthkxBlobMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxBlobMeshShape(f);
}

static void cleanupLoadedObjecthkxBlobMeshShape(void *p) {
    static_cast<hkxBlobMeshShape *>(p)->~hkxBlobMeshShape();
}

static const void *getVtablehkxBlobMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxBlobMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxBlobMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkxBlobMeshShapeTypeInfo(
    "hkxBlobMeshShape",
    "!hkxBlobMeshShape",
    finishLoadedObjecthkxBlobMeshShape,
    cleanupLoadedObjecthkxBlobMeshShape,
    getVtablehkxBlobMeshShape(),
    sizeof(hkxBlobMeshShape));
