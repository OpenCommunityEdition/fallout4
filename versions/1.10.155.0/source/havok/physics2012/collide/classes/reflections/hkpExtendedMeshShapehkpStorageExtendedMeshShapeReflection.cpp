#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/compound/collection/storageextendedmesh/hkpstorageextendedmeshshape.h"

extern const hkClass hkpStorageExtendedMeshShapeMaterialClass;
extern const hkClass hkpStorageExtendedMeshShapeMeshSubpartStorageClass;
extern const hkClass hkpStorageExtendedMeshShapeShapeSubpartStorageClass;
extern const hkClass hkpStorageExtendedMeshShapeClass;
extern const hkClass hkpMeshMaterialClass;
extern const hkTypeInfo hkpStorageExtendedMeshShapeMaterialTypeInfo;
extern const hkClass hkpNamedMeshMaterialClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo;
extern const hkTypeInfo hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo;
extern const hkClass hkpExtendedMeshShapeClass;
extern const hkTypeInfo hkpStorageExtendedMeshShapeTypeInfo;

static const hkInternalClassMember hkpStorageExtendedMeshShape_MaterialClass_Members[] = {
    {"restitution", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::Material, m_restitution), 0},
    {"friction", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::Material, m_friction), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::Material, m_userData), 0},
};

const hkClass hkpStorageExtendedMeshShapeMaterialClass(
    "hkpStorageExtendedMeshShapeMaterial",
    &hkpMeshMaterialClass,
    sizeof(hkpStorageExtendedMeshShape::Material),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageExtendedMeshShape_MaterialClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpStorageExtendedMeshShape::Material::staticClass() {
    return hkpStorageExtendedMeshShapeMaterialClass;
}

static void cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial(void *p) {
    static_cast<hkpStorageExtendedMeshShape::Material *>(p)->~Material();
}

const hkTypeInfo hkpStorageExtendedMeshShapeMaterialTypeInfo(
    "hkpStorageExtendedMeshShapeMaterial",
    "!hkpStorageExtendedMeshShape::Material",
    0,
    cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial,
    0,
    sizeof(hkpStorageExtendedMeshShape::Material));

static const hkInternalClassMember hkpStorageExtendedMeshShape_MeshSubpartStorageClass_Members[] = {
    {"vertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_vertices), 0},
    {"indices8", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices8), 0},
    {"indices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices16), 0},
    {"indices32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices32), 0},
    {"materialIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materialIndices), 0},
    {"materials", &hkpStorageExtendedMeshShapeMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materials), 0},
    {"namedMaterials", &hkpNamedMeshMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_namedMaterials), 0},
    {"materialIndices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materialIndices16), 0},
};

const hkClass hkpStorageExtendedMeshShapeMeshSubpartStorageClass(
    "hkpStorageExtendedMeshShapeMeshSubpartStorage",
    &hkReferencedObjectClass,
    sizeof(hkpStorageExtendedMeshShape::MeshSubpartStorage),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageExtendedMeshShape_MeshSubpartStorageClass_Members),
    8,
    0,
    0,
    0,
    3);

const hkClass &hkpStorageExtendedMeshShape::MeshSubpartStorage::staticClass() {
    return hkpStorageExtendedMeshShapeMeshSubpartStorageClass;
}

static void finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStorageExtendedMeshShape::MeshSubpartStorage(f);
}

static void cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *p) {
    static_cast<hkpStorageExtendedMeshShape::MeshSubpartStorage *>(p)->~MeshSubpartStorage();
}

static const void *getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStorageExtendedMeshShape::MeshSubpartStorage)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStorageExtendedMeshShape::MeshSubpartStorage(f);
    return u.pointer;
}

const hkTypeInfo hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo(
    "hkpStorageExtendedMeshShapeMeshSubpartStorage",
    "!hkpStorageExtendedMeshShape::MeshSubpartStorage",
    finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage,
    cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage,
    getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage(),
    sizeof(hkpStorageExtendedMeshShape::MeshSubpartStorage));

static const hkInternalClassMember hkpStorageExtendedMeshShape_ShapeSubpartStorageClass_Members[] = {
    {"materialIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materialIndices), 0},
    {"materials", &hkpStorageExtendedMeshShapeMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materials), 0},
    {"materialIndices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materialIndices16), 0},
};

const hkClass hkpStorageExtendedMeshShapeShapeSubpartStorageClass(
    "hkpStorageExtendedMeshShapeShapeSubpartStorage",
    &hkReferencedObjectClass,
    sizeof(hkpStorageExtendedMeshShape::ShapeSubpartStorage),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageExtendedMeshShape_ShapeSubpartStorageClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hkpStorageExtendedMeshShape::ShapeSubpartStorage::staticClass() {
    return hkpStorageExtendedMeshShapeShapeSubpartStorageClass;
}

static void finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStorageExtendedMeshShape::ShapeSubpartStorage(f);
}

static void cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *p) {
    static_cast<hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(p)->~ShapeSubpartStorage();
}

static const void *getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStorageExtendedMeshShape::ShapeSubpartStorage)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStorageExtendedMeshShape::ShapeSubpartStorage(f);
    return u.pointer;
}

const hkTypeInfo hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo(
    "hkpStorageExtendedMeshShapeShapeSubpartStorage",
    "!hkpStorageExtendedMeshShape::ShapeSubpartStorage",
    finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage,
    cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage,
    getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage(),
    sizeof(hkpStorageExtendedMeshShape::ShapeSubpartStorage));

const hkInternalClassMember hkpStorageExtendedMeshShape::Members[] = {
    {"meshstorage", &hkpStorageExtendedMeshShapeMeshSubpartStorageClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape, m_meshstorage), 0},
    {"shapestorage", &hkpStorageExtendedMeshShapeShapeSubpartStorageClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkpStorageExtendedMeshShape, m_shapestorage), 0},
};

const hkClass hkpStorageExtendedMeshShapeClass(
    "hkpStorageExtendedMeshShape",
    &hkpExtendedMeshShapeClass,
    sizeof(hkpStorageExtendedMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStorageExtendedMeshShape::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpStorageExtendedMeshShape::staticClass() {
    return hkpStorageExtendedMeshShapeClass;
}

static void finishLoadedObjecthkpStorageExtendedMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStorageExtendedMeshShape(f);
}

static void cleanupLoadedObjecthkpStorageExtendedMeshShape(void *p) {
    static_cast<hkpStorageExtendedMeshShape *>(p)->~hkpStorageExtendedMeshShape();
}

static const void *getVtablehkpStorageExtendedMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStorageExtendedMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStorageExtendedMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkpStorageExtendedMeshShapeTypeInfo(
    "hkpStorageExtendedMeshShape",
    "!hkpStorageExtendedMeshShape",
    finishLoadedObjecthkpStorageExtendedMeshShape,
    cleanupLoadedObjecthkpStorageExtendedMeshShape,
    getVtablehkpStorageExtendedMeshShape(),
    sizeof(hkpStorageExtendedMeshShape));
