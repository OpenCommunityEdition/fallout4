#include "havok/cloth/setup/setupmesh/storage/hclstoragesetupmeshsection.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern hkClass hclStorageSetupMeshSectionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hclStorageSetupMeshSectionSectionVertexChannelClass;
extern const hkTypeInfo hclStorageSetupMeshSectionSectionVertexChannelTypeInfo;
extern const hkClass hclStorageSetupMeshSectionSectionVertexSelectionChannelClass;
extern const hkTypeInfo hclStorageSetupMeshSectionSectionVertexSelectionChannelTypeInfo;
extern const hkClass hclStorageSetupMeshSectionSectionVertexFloatChannelClass;
extern const hkTypeInfo hclStorageSetupMeshSectionSectionVertexFloatChannelTypeInfo;
extern const hkClass hclStorageSetupMeshSectionSectionEdgeSelectionChannelClass;
extern const hkTypeInfo hclStorageSetupMeshSectionSectionEdgeSelectionChannelTypeInfo;
extern const hkClass hclStorageSetupMeshSectionSectionTriangleSelectionChannelClass;
extern const hkTypeInfo hclStorageSetupMeshSectionSectionTriangleSelectionChannelTypeInfo;
extern const hkClass hclStorageSetupMeshSectionBoneInfluencesClass;
extern const hkTypeInfo hclStorageSetupMeshSectionBoneInfluencesTypeInfo;

const hkClass hclStorageSetupMeshSectionSectionVertexChannelClass(
    "hclStorageSetupMeshSectionSectionVertexChannel",
    &hkReferencedObjectClass,
    sizeof(hclStorageSetupMeshSection::SectionVertexChannel),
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

const hkClass &hclStorageSetupMeshSection::SectionVertexChannel::staticClass() {
    return hclStorageSetupMeshSectionSectionVertexChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionSectionVertexChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::SectionVertexChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexChannel(void *p) {
    static_cast<hclStorageSetupMeshSection::SectionVertexChannel *>(p)->~SectionVertexChannel();
}

static const void *getVtablehclStorageSetupMeshSectionSectionVertexChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::SectionVertexChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::SectionVertexChannel(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionSectionVertexChannelTypeInfo(
    "hclStorageSetupMeshSectionSectionVertexChannel",
    "!hclStorageSetupMeshSection::SectionVertexChannel",
    finishLoadedObjecthclStorageSetupMeshSectionSectionVertexChannel,
    cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexChannel,
    getVtablehclStorageSetupMeshSectionSectionVertexChannel(),
    sizeof(hclStorageSetupMeshSection::SectionVertexChannel));

static const hkInternalClassMember hclStorageSetupMeshSection_SectionVertexSelectionChannelClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::SectionVertexSelectionChannel, m_vertexIndices), 0},
};

const hkClass hclStorageSetupMeshSectionSectionVertexSelectionChannelClass(
    "hclStorageSetupMeshSectionSectionVertexSelectionChannel",
    &hclStorageSetupMeshSectionSectionVertexChannelClass,
    sizeof(hclStorageSetupMeshSection::SectionVertexSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMeshSection_SectionVertexSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMeshSection::SectionVertexSelectionChannel::staticClass() {
    return hclStorageSetupMeshSectionSectionVertexSelectionChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionSectionVertexSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::SectionVertexSelectionChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexSelectionChannel(void *p) {
    static_cast<hclStorageSetupMeshSection::SectionVertexSelectionChannel *>(p)->~SectionVertexSelectionChannel();
}

static const void *getVtablehclStorageSetupMeshSectionSectionVertexSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::SectionVertexSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::SectionVertexSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionSectionVertexSelectionChannelTypeInfo(
    "hclStorageSetupMeshSectionSectionVertexSelectionChannel",
    "!hclStorageSetupMeshSection::SectionVertexSelectionChannel",
    finishLoadedObjecthclStorageSetupMeshSectionSectionVertexSelectionChannel,
    cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexSelectionChannel,
    getVtablehclStorageSetupMeshSectionSectionVertexSelectionChannel(),
    sizeof(hclStorageSetupMeshSection::SectionVertexSelectionChannel));

static const hkInternalClassMember hclStorageSetupMeshSection_SectionVertexFloatChannelClass_Members[] = {
    {"vertexFloats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::SectionVertexFloatChannel, m_vertexFloats), 0},
};

const hkClass hclStorageSetupMeshSectionSectionVertexFloatChannelClass(
    "hclStorageSetupMeshSectionSectionVertexFloatChannel",
    &hclStorageSetupMeshSectionSectionVertexChannelClass,
    sizeof(hclStorageSetupMeshSection::SectionVertexFloatChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMeshSection_SectionVertexFloatChannelClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMeshSection::SectionVertexFloatChannel::staticClass() {
    return hclStorageSetupMeshSectionSectionVertexFloatChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionSectionVertexFloatChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::SectionVertexFloatChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexFloatChannel(void *p) {
    static_cast<hclStorageSetupMeshSection::SectionVertexFloatChannel *>(p)->~SectionVertexFloatChannel();
}

static const void *getVtablehclStorageSetupMeshSectionSectionVertexFloatChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::SectionVertexFloatChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::SectionVertexFloatChannel(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionSectionVertexFloatChannelTypeInfo(
    "hclStorageSetupMeshSectionSectionVertexFloatChannel",
    "!hclStorageSetupMeshSection::SectionVertexFloatChannel",
    finishLoadedObjecthclStorageSetupMeshSectionSectionVertexFloatChannel,
    cleanupLoadedObjecthclStorageSetupMeshSectionSectionVertexFloatChannel,
    getVtablehclStorageSetupMeshSectionSectionVertexFloatChannel(),
    sizeof(hclStorageSetupMeshSection::SectionVertexFloatChannel));

static const hkInternalClassMember hclStorageSetupMeshSection_SectionEdgeSelectionChannelClass_Members[] = {
    {"edgeIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::SectionEdgeSelectionChannel, m_edgeIndices), 0},
};

const hkClass hclStorageSetupMeshSectionSectionEdgeSelectionChannelClass(
    "hclStorageSetupMeshSectionSectionEdgeSelectionChannel",
    &hkReferencedObjectClass,
    sizeof(hclStorageSetupMeshSection::SectionEdgeSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMeshSection_SectionEdgeSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMeshSection::SectionEdgeSelectionChannel::staticClass() {
    return hclStorageSetupMeshSectionSectionEdgeSelectionChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionSectionEdgeSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::SectionEdgeSelectionChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionSectionEdgeSelectionChannel(void *p) {
    static_cast<hclStorageSetupMeshSection::SectionEdgeSelectionChannel *>(p)->~SectionEdgeSelectionChannel();
}

static const void *getVtablehclStorageSetupMeshSectionSectionEdgeSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::SectionEdgeSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::SectionEdgeSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionSectionEdgeSelectionChannelTypeInfo(
    "hclStorageSetupMeshSectionSectionEdgeSelectionChannel",
    "!hclStorageSetupMeshSection::SectionEdgeSelectionChannel",
    finishLoadedObjecthclStorageSetupMeshSectionSectionEdgeSelectionChannel,
    cleanupLoadedObjecthclStorageSetupMeshSectionSectionEdgeSelectionChannel,
    getVtablehclStorageSetupMeshSectionSectionEdgeSelectionChannel(),
    sizeof(hclStorageSetupMeshSection::SectionEdgeSelectionChannel));

static const hkInternalClassMember hclStorageSetupMeshSection_SectionTriangleSelectionChannelClass_Members[] = {
    {"triangleIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::SectionTriangleSelectionChannel, m_triangleIndices), 0},
};

const hkClass hclStorageSetupMeshSectionSectionTriangleSelectionChannelClass(
    "hclStorageSetupMeshSectionSectionTriangleSelectionChannel",
    &hkReferencedObjectClass,
    sizeof(hclStorageSetupMeshSection::SectionTriangleSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMeshSection_SectionTriangleSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMeshSection::SectionTriangleSelectionChannel::staticClass() {
    return hclStorageSetupMeshSectionSectionTriangleSelectionChannelClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionSectionTriangleSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::SectionTriangleSelectionChannel(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionSectionTriangleSelectionChannel(void *p) {
    static_cast<hclStorageSetupMeshSection::SectionTriangleSelectionChannel *>(p)->~SectionTriangleSelectionChannel();
}

static const void *getVtablehclStorageSetupMeshSectionSectionTriangleSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::SectionTriangleSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::SectionTriangleSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionSectionTriangleSelectionChannelTypeInfo(
    "hclStorageSetupMeshSectionSectionTriangleSelectionChannel",
    "!hclStorageSetupMeshSection::SectionTriangleSelectionChannel",
    finishLoadedObjecthclStorageSetupMeshSectionSectionTriangleSelectionChannel,
    cleanupLoadedObjecthclStorageSetupMeshSectionSectionTriangleSelectionChannel,
    getVtablehclStorageSetupMeshSectionSectionTriangleSelectionChannel(),
    sizeof(hclStorageSetupMeshSection::SectionTriangleSelectionChannel));

static const hkInternalClassMember hclStorageSetupMeshSection_BoneInfluencesClass_Members[] = {
    {"boneIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::BoneInfluences, m_boneIndices), 0},
    {"weights", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclStorageSetupMeshSection::BoneInfluences, m_weights), 0},
};

const hkClass hclStorageSetupMeshSectionBoneInfluencesClass(
    "hclStorageSetupMeshSectionBoneInfluences",
    &hkReferencedObjectClass,
    sizeof(hclStorageSetupMeshSection::BoneInfluences),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStorageSetupMeshSection_BoneInfluencesClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclStorageSetupMeshSection::BoneInfluences::staticClass() {
    return hclStorageSetupMeshSectionBoneInfluencesClass;
}

static void finishLoadedObjecthclStorageSetupMeshSectionBoneInfluences(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStorageSetupMeshSection::BoneInfluences(f);
}

static void cleanupLoadedObjecthclStorageSetupMeshSectionBoneInfluences(void *p) {
    static_cast<hclStorageSetupMeshSection::BoneInfluences *>(p)->~BoneInfluences();
}

static const void *getVtablehclStorageSetupMeshSectionBoneInfluences() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStorageSetupMeshSection::BoneInfluences)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStorageSetupMeshSection::BoneInfluences(f);
    return u.pointer;
}

const hkTypeInfo hclStorageSetupMeshSectionBoneInfluencesTypeInfo(
    "hclStorageSetupMeshSectionBoneInfluences",
    "!hclStorageSetupMeshSection::BoneInfluences",
    finishLoadedObjecthclStorageSetupMeshSectionBoneInfluences,
    cleanupLoadedObjecthclStorageSetupMeshSectionBoneInfluences,
    getVtablehclStorageSetupMeshSectionBoneInfluences(),
    sizeof(hclStorageSetupMeshSection::BoneInfluences));

const hkClass &hclStorageSetupMeshSection::staticClass() {
    return hclStorageSetupMeshSectionClass;
}
