#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxmeshsection.h"

extern const hkClass hkxMeshSectionClass;
extern const hkClass hkxVertexBufferClass;
extern const hkClass hkxIndexBufferClass;
extern const hkClass hkxMaterialClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkxVertexAnimationClass;
extern const hkClass hkMeshBoneIndexMappingClass;
extern const hkTypeInfo hkxMeshSectionTypeInfo;

static const hkInternalClassMember hkxMeshSectionClass_Members[] = {
    {"vertexBuffer", &hkxVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_vertexBuffer), 0},
    {"indexBuffers", &hkxIndexBufferClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_indexBuffers), 0},
    {"material", &hkxMaterialClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_material), 0},
    {"userChannels", &hkReferencedObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_userChannels), 0},
    {"vertexAnimations", &hkxVertexAnimationClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_vertexAnimations), 0},
    {"linearKeyFrameHints", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_linearKeyFrameHints), 0},
    {"boneMatrixMap", &hkMeshBoneIndexMappingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxMeshSection, m_boneMatrixMap), 0},
};

const hkClass hkxMeshSectionClass(
    "hkxMeshSection",
    &hkReferencedObjectClass,
    sizeof(hkxMeshSection),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMeshSectionClass_Members),
    7,
    0,
    0,
    0,
    5);

const hkClass &hkxMeshSection::staticClass() {
    return hkxMeshSectionClass;
}

static void finishLoadedObjecthkxMeshSection(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMeshSection(f);
}

static void cleanupLoadedObjecthkxMeshSection(void *p) {
    static_cast<hkxMeshSection *>(p)->~hkxMeshSection();
}

static const void *getVtablehkxMeshSection() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMeshSection)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMeshSection(f);
    return u.pointer;
}

const hkTypeInfo hkxMeshSectionTypeInfo(
    "hkxMeshSection",
    "!hkxMeshSection",
    finishLoadedObjecthkxMeshSection,
    cleanupLoadedObjecthkxMeshSection,
    getVtablehkxMeshSection(),
    sizeof(hkxMeshSection));
