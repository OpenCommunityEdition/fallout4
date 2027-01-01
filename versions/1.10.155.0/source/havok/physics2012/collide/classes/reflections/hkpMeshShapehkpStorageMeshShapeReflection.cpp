#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/deprecated/storagemesh/hkpstoragemeshshape.h"

extern const hkClass hkpStorageMeshShapeSubpartStorageClass;
extern const hkClass hkpStorageMeshShapeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpStorageMeshShapeSubpartStorageTypeInfo;
extern const hkClass hkpMeshShapeClass;
extern const hkTypeInfo hkpStorageMeshShapeTypeInfo;

static const hkInternalClassMember hkpStorageMeshShape_SubpartStorageClass_Members[] = {
    {"vertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_vertices), 0},
    {"indices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_indices16), 0},
    {"indices32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_indices32), 0},
    {"materialIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_materialIndices), 0},
    {"materials", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_materials), 0},
    {"materialIndices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape::SubpartStorage, m_materialIndices16), 0},
};

const hkClass hkpStorageMeshShapeSubpartStorageClass(
    "hkpStorageMeshShapeSubpartStorage",
    &hkReferencedObjectClass,
    sizeof(hkpStorageMeshShape::SubpartStorage),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageMeshShape_SubpartStorageClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkpStorageMeshShape::SubpartStorage::staticClass() {
    return hkpStorageMeshShapeSubpartStorageClass;
}

static void finishLoadedObjecthkpStorageMeshShapeSubpartStorage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStorageMeshShape::SubpartStorage(f);
}

static void cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage(void *p) {
    static_cast<hkpStorageMeshShape::SubpartStorage *>(p)->~SubpartStorage();
}

static const void *getVtablehkpStorageMeshShapeSubpartStorage() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStorageMeshShape::SubpartStorage)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStorageMeshShape::SubpartStorage(f);
    return u.pointer;
}

const hkTypeInfo hkpStorageMeshShapeSubpartStorageTypeInfo(
    "hkpStorageMeshShapeSubpartStorage",
    "!hkpStorageMeshShape::SubpartStorage",
    finishLoadedObjecthkpStorageMeshShapeSubpartStorage,
    cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage,
    getVtablehkpStorageMeshShapeSubpartStorage(),
    sizeof(hkpStorageMeshShape::SubpartStorage));

const hkInternalClassMember hkpStorageMeshShape::Members[] = {
    {"storage", &hkpStorageMeshShapeSubpartStorageClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpStorageMeshShape, m_storage), 0},
};

const hkClass hkpStorageMeshShapeClass(
    "hkpStorageMeshShape",
    &hkpMeshShapeClass,
    sizeof(hkpStorageMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageMeshShape::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpStorageMeshShape::staticClass() {
    return hkpStorageMeshShapeClass;
}

static void finishLoadedObjecthkpStorageMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStorageMeshShape(f);
}

static void cleanupLoadedObjecthkpStorageMeshShape(void *p) {
    static_cast<hkpStorageMeshShape *>(p)->~hkpStorageMeshShape();
}

static const void *getVtablehkpStorageMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStorageMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStorageMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkpStorageMeshShapeTypeInfo(
    "hkpStorageMeshShape",
    "!hkpStorageMeshShape",
    finishLoadedObjecthkpStorageMeshShape,
    cleanupLoadedObjecthkpStorageMeshShape,
    getVtablehkpStorageMeshShape(),
    sizeof(hkpStorageMeshShape));
