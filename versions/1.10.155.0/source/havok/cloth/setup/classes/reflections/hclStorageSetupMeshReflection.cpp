#include "havok/cloth/setup/setupmesh/storage/hclstoragesetupmesh.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStorageSetupMeshVertexChannelClass;
extern const hkClass hclStorageSetupMeshEdgeChannelClass;
extern const hkClass hclStorageSetupMeshTriangleChannelClass;
extern const hkClass hclStorageSetupMeshBoneClass;
extern const hkClass hclStorageSetupMeshClass;
extern const hkTypeInfo hclStorageSetupMeshVertexChannelTypeInfo;
extern const hkTypeInfo hclStorageSetupMeshEdgeChannelTypeInfo;
extern const hkTypeInfo hclStorageSetupMeshTriangleChannelTypeInfo;
extern const hkTypeInfo hclStorageSetupMeshBoneTypeInfo;
extern const hkClass hclStorageSetupMeshSectionClass;
extern const hkClass hclSetupMeshClass;
extern const hkTypeInfo hclStorageSetupMeshTypeInfo;

static const hkInternalClassMember hclStorageSetupMesh_VertexChannelClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::VertexChannel, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::VertexChannel, m_type), 0},
};

const hkClass hclStorageSetupMeshVertexChannelClass(
    "hclStorageSetupMeshVertexChannel",
    0,
    sizeof(hclStorageSetupMesh::VertexChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMesh_VertexChannelClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMesh::VertexChannel::staticClass() {
    return hclStorageSetupMeshVertexChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshVertexChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMesh::VertexChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshVertexChannel(void *p) {
    static_cast<hclStorageSetupMesh::VertexChannel *>(p)->~VertexChannel();
}

const hkTypeInfo hclStorageSetupMeshVertexChannelTypeInfo(
    "hclStorageSetupMeshVertexChannel",
    "!hclStorageSetupMesh::VertexChannel",
    finishLoadedObjecthclStorageSetupMeshVertexChannel,
    cleanupLoadedObjecthclStorageSetupMeshVertexChannel,
    0,
    sizeof(hclStorageSetupMesh::VertexChannel));

static const hkInternalClassMember hclStorageSetupMesh_EdgeChannelClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::EdgeChannel, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::EdgeChannel, m_type), 0},
};

const hkClass hclStorageSetupMeshEdgeChannelClass(
    "hclStorageSetupMeshEdgeChannel",
    0,
    sizeof(hclStorageSetupMesh::EdgeChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMesh_EdgeChannelClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMesh::EdgeChannel::staticClass() {
    return hclStorageSetupMeshEdgeChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshEdgeChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMesh::EdgeChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshEdgeChannel(void *p) {
    static_cast<hclStorageSetupMesh::EdgeChannel *>(p)->~EdgeChannel();
}

const hkTypeInfo hclStorageSetupMeshEdgeChannelTypeInfo(
    "hclStorageSetupMeshEdgeChannel",
    "!hclStorageSetupMesh::EdgeChannel",
    finishLoadedObjecthclStorageSetupMeshEdgeChannel,
    cleanupLoadedObjecthclStorageSetupMeshEdgeChannel,
    0,
    sizeof(hclStorageSetupMesh::EdgeChannel));

static const hkInternalClassMember hclStorageSetupMesh_TriangleChannelClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::TriangleChannel, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::TriangleChannel, m_type), 0},
};

const hkClass hclStorageSetupMeshTriangleChannelClass(
    "hclStorageSetupMeshTriangleChannel",
    0,
    sizeof(hclStorageSetupMesh::TriangleChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMesh_TriangleChannelClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMesh::TriangleChannel::staticClass() {
    return hclStorageSetupMeshTriangleChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshTriangleChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMesh::TriangleChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshTriangleChannel(void *p) {
    static_cast<hclStorageSetupMesh::TriangleChannel *>(p)->~TriangleChannel();
}

const hkTypeInfo hclStorageSetupMeshTriangleChannelTypeInfo(
    "hclStorageSetupMeshTriangleChannel",
    "!hclStorageSetupMesh::TriangleChannel",
    finishLoadedObjecthclStorageSetupMeshTriangleChannel,
    cleanupLoadedObjecthclStorageSetupMeshTriangleChannel,
    0,
    sizeof(hclStorageSetupMesh::TriangleChannel));

static const hkInternalClassMember hclStorageSetupMesh_BoneClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::Bone, m_name), 0},
    {"boneFromSkin", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh::Bone, m_boneFromSkin), 0},
};

const hkClass hclStorageSetupMeshBoneClass(
    "hclStorageSetupMeshBone",
    0,
    sizeof(hclStorageSetupMesh::Bone),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMesh_BoneClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMesh::Bone::staticClass() {
    return hclStorageSetupMeshBoneClass;
}

static void finishLoadedObjecthclStorageSetupMeshBone(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMesh::Bone(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshBone(void *p) {
    static_cast<hclStorageSetupMesh::Bone *>(p)->~Bone();
}

const hkTypeInfo hclStorageSetupMeshBoneTypeInfo(
    "hclStorageSetupMeshBone",
    "!hclStorageSetupMesh::Bone",
    finishLoadedObjecthclStorageSetupMeshBone,
    cleanupLoadedObjecthclStorageSetupMeshBone,
    0,
    sizeof(hclStorageSetupMesh::Bone));

const hkInternalClassMember hclStorageSetupMesh::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_name), 0},
    {"worldFromMesh", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_worldFromMesh), 0},
    {"sections", &hclStorageSetupMeshSectionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_sections), 0},
    {"vertexChannels", &hclStorageSetupMeshVertexChannelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_vertexChannels), 0},
    {"edgeChannels", &hclStorageSetupMeshEdgeChannelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_edgeChannels), 0},
    {"triangleChannels", &hclStorageSetupMeshTriangleChannelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_triangleChannels), 0},
    {"bones", &hclStorageSetupMeshBoneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_bones), 0},
    {"isSkinned", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStorageSetupMesh, m_isSkinned), 0},
    {"stringPool", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclStorageSetupMesh, m_stringPool), 0},
};

const hkClass hclStorageSetupMeshClass(
    "hclStorageSetupMesh",
    &hclSetupMeshClass,
    sizeof(hclStorageSetupMesh),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMesh::Members),
    9,
    0,
    0,
    0,
    2);

const hkClass &hclStorageSetupMesh::staticClass() {
    return hclStorageSetupMeshClass;
}

static void cleanupLoadedObjecthclStorageSetupMesh(void *p) {
    static_cast<hclStorageSetupMesh *>(p)->~hclStorageSetupMesh();
}

static void finishLoadedObjecthclStorageSetupMesh(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMesh(f);
}

const hkTypeInfo hclStorageSetupMeshTypeInfo(
    "hclStorageSetupMesh",
    "!hclStorageSetupMesh",
    finishLoadedObjecthclStorageSetupMesh,
    cleanupLoadedObjecthclStorageSetupMesh,
    getVtablehclStorageSetupMesh(),
    sizeof(hclStorageSetupMesh));
