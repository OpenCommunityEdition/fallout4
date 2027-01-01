#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

extern const hkClass hkMeshBoneIndexMappingClass;
extern const hkClass hkIndexedTransformSetClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkIndexedTransformSetTypeInfo;
extern const hkTypeInfo hkMeshBoneIndexMappingTypeInfo;

static const hkInternalClassMember hkIndexedTransformSetClass_Members[] = {
    {"matrices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_matrices), 0},
    {"inverseMatrices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_inverseMatrices), 0},
    {"matricesOrder", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_matricesOrder), 0},
    {"matricesNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_matricesNames), 0},
    {"indexMappings", &hkMeshBoneIndexMappingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_indexMappings), 0},
    {"allMatricesAreAffine", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkIndexedTransformSet, m_allMatricesAreAffine), 0},
};

const hkClass hkIndexedTransformSetClass(
    "hkIndexedTransformSet",
    &hkReferencedObjectClass,
    sizeof(hkIndexedTransformSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkIndexedTransformSetClass_Members),
    6,
    0,
    0,
    0,
    2);

const hkClass &hkIndexedTransformSet::staticClass() {
    return hkIndexedTransformSetClass;
}

static void finishLoadedObjecthkIndexedTransformSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkIndexedTransformSet(f);
}

static void cleanupLoadedObjecthkIndexedTransformSet(void *p) {
    static_cast<hkIndexedTransformSet *>(p)->~hkIndexedTransformSet();
}

static const void *getVtablehkIndexedTransformSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkIndexedTransformSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkIndexedTransformSet(f);
    return u.pointer;
}

const hkTypeInfo hkIndexedTransformSetTypeInfo(
    "hkIndexedTransformSet",
    "!hkIndexedTransformSet",
    finishLoadedObjecthkIndexedTransformSet,
    cleanupLoadedObjecthkIndexedTransformSet,
    getVtablehkIndexedTransformSet(),
    sizeof(hkIndexedTransformSet));

static const hkInternalClassMember hkMeshBoneIndexMappingClass_Members[] = {
    {"mapping", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkMeshBoneIndexMapping, m_mapping), 0},
};

const hkClass hkMeshBoneIndexMappingClass(
    "hkMeshBoneIndexMapping",
    0,
    sizeof(hkMeshBoneIndexMapping),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMeshBoneIndexMappingClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkMeshBoneIndexMapping::staticClass() {
    return hkMeshBoneIndexMappingClass;
}

static void finishLoadedObjecthkMeshBoneIndexMapping(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMeshBoneIndexMapping(f);
}

static void cleanupLoadedObjecthkMeshBoneIndexMapping(void *p) {
    static_cast<hkMeshBoneIndexMapping *>(p)->~hkMeshBoneIndexMapping();
}

const hkTypeInfo hkMeshBoneIndexMappingTypeInfo(
    "hkMeshBoneIndexMapping",
    "!hkMeshBoneIndexMapping",
    finishLoadedObjecthkMeshBoneIndexMapping,
    cleanupLoadedObjecthkMeshBoneIndexMapping,
    0,
    sizeof(hkMeshBoneIndexMapping));
