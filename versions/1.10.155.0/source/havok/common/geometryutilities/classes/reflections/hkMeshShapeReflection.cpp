#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

extern const hkClass hkMeshMaterialClass;
extern const hkClass hkMeshSectionClass;
extern const hkClass hkMeshSectionCinfoClass;
extern const hkClass hkMeshShapeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClassEnum *hkMeshSectionPrimitiveTypeEnum;
extern const hkClassEnum *hkMeshSectionMeshSectionIndexTypeEnum;
extern const hkClass hkMeshVertexBufferClass;
extern const hkClass hkMeshBoneIndexMappingClass;
extern const hkTypeInfo hkMeshSectionTypeInfo;
extern const hkTypeInfo hkMeshSectionCinfoTypeInfo;

const hkClass hkMeshMaterialClass(
    "hkMeshMaterial",
    &hkReferencedObjectClass,
    sizeof(hkMeshMaterial),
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

const hkClass &hkMeshMaterial::staticClass() {
    return hkMeshMaterialClass;
}

static const hkInternalClassEnumItem hkMeshSectionMeshSectionIndexTypeEnumItems[] = {
    {0, "INDEX_TYPE_NONE"},
    {1, "INDEX_TYPE_UINT16"},
    {2, "INDEX_TYPE_UINT32"},
};

static const hkInternalClassEnumItem hkMeshSectionPrimitiveTypeEnumItems[] = {
    {0, "PRIMITIVE_TYPE_UNKNOWN"},
    {1, "PRIMITIVE_TYPE_POINT_LIST"},
    {2, "PRIMITIVE_TYPE_LINE_LIST"},
    {3, "PRIMITIVE_TYPE_TRIANGLE_LIST"},
    {4, "PRIMITIVE_TYPE_TRIANGLE_STRIP"},
};

static const hkInternalClassEnum hkMeshSectionEnums[] = {
    {"MeshSectionIndexType", hkMeshSectionMeshSectionIndexTypeEnumItems, 3, 0, 0},
    {"PrimitiveType", hkMeshSectionPrimitiveTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkMeshSectionMeshSectionIndexTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshSectionEnums[0]);
const hkClassEnum *hkMeshSectionPrimitiveTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshSectionEnums[1]);

static const hkInternalClassMember hkMeshSectionClass_Members[] = {
    {"primitiveType", 0, hkMeshSectionPrimitiveTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMeshSection, m_primitiveType), 0},
    {"numPrimitives", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSection, m_numPrimitives), 0},
    {"numIndices", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSection, m_numIndices), 0},
    {"vertexStartIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSection, m_vertexStartIndex), 0},
    {"transformIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSection, m_transformIndex), 0},
    {"indexType", 0, hkMeshSectionMeshSectionIndexTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMeshSection, m_indexType), 0},
    {"indices", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMeshSection, m_indices), 0},
    {"vertexBuffer", &hkMeshVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMeshSection, m_vertexBuffer), 0},
    {"material", &hkMeshMaterialClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMeshSection, m_material), 0},
    {"boneMatrixMap", &hkMeshBoneIndexMappingClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMeshSection, m_boneMatrixMap), 0},
    {"sectionIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSection, m_sectionIndex), 0},
};

const hkClass hkMeshSectionClass(
    "hkMeshSection",
    0,
    sizeof(hkMeshSection),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMeshSectionEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkMeshSectionClass_Members),
    11,
    0,
    0,
    0,
    2);

const hkClass &hkMeshSection::staticClass() {
    return hkMeshSectionClass;
}

static void cleanupLoadedObjecthkMeshSection(void *p) {
    static_cast<hkMeshSection *>(p)->~hkMeshSection();
}

const hkTypeInfo hkMeshSectionTypeInfo(
    "hkMeshSection",
    "!hkMeshSection",
    0,
    cleanupLoadedObjecthkMeshSection,
    0,
    sizeof(hkMeshSection));

static const hkInternalClassMember hkMeshSectionCinfoClass_Members[] = {
    {"vertexBuffer", &hkMeshVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkMeshSectionCinfo, m_vertexBuffer), 0},
    {"material", &hkMeshMaterialClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkMeshSectionCinfo, m_material), 0},
    {"boneMatrixMap", &hkMeshBoneIndexMappingClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_boneMatrixMap), 0},
    {"primitiveType", 0, hkMeshSectionPrimitiveTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_primitiveType), 0},
    {"numPrimitives", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_numPrimitives), 0},
    {"indexType", 0, hkMeshSectionMeshSectionIndexTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_indexType), 0},
    {"indices", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMeshSectionCinfo, m_indices), 0},
    {"vertexStartIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_vertexStartIndex), 0},
    {"transformIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMeshSectionCinfo, m_transformIndex), 0},
};

const hkClass hkMeshSectionCinfoClass(
    "hkMeshSectionCinfo",
    0,
    sizeof(hkMeshSectionCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMeshSectionCinfoClass_Members),
    9,
    0,
    0,
    0,
    2);

const hkClass &hkMeshSectionCinfo::staticClass() {
    return hkMeshSectionCinfoClass;
}

static void finishLoadedObjecthkMeshSectionCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMeshSectionCinfo(f);
}

static void cleanupLoadedObjecthkMeshSectionCinfo(void *p) {
    static_cast<hkMeshSectionCinfo *>(p)->~hkMeshSectionCinfo();
}

const hkTypeInfo hkMeshSectionCinfoTypeInfo(
    "hkMeshSectionCinfo",
    "!hkMeshSectionCinfo",
    finishLoadedObjecthkMeshSectionCinfo,
    cleanupLoadedObjecthkMeshSectionCinfo,
    0,
    sizeof(hkMeshSectionCinfo));

static const hkInternalClassEnumItem hkMeshShapeAccessFlagsEnumItems[] = {
    {1, "ACCESS_INDICES"},
    {2, "ACCESS_VERTEX_BUFFER"},
};

static const hkInternalClassEnum hkMeshShapeEnums[] = {
    {"AccessFlags", hkMeshShapeAccessFlagsEnumItems, 2, 0, 0},
};

const hkClassEnum *hkMeshShapeAccessFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkMeshShapeEnums[0]);

const hkClass hkMeshShapeClass(
    "hkMeshShape",
    &hkReferencedObjectClass,
    sizeof(hkMeshShape),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMeshShapeEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkMeshShape::staticClass() {
    return hkMeshShapeClass;
}
