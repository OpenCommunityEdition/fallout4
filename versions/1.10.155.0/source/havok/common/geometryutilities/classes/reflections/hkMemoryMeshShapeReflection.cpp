#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"

extern const hkClass hkMemoryMeshShapeClass;
extern const hkClass hkMemoryMeshShapeSectionClass;
extern const hkClass hkMeshVertexBufferClass;
extern const hkClass hkMeshMaterialClass;
extern const hkClass hkMeshBoneIndexMappingClass;
extern const hkTypeInfo hkMemoryMeshShapeSectionTypeInfo;
extern const hkClass hkMeshShapeClass;
extern const hkTypeInfo hkMemoryMeshShapeTypeInfo;

static const hkInternalClassMember hkMemoryMeshShape_SectionClass_Members[] = {
    {"vertexBuffer", &hkMeshVertexBufferClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_vertexBuffer), 0},
    {"material", &hkMeshMaterialClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_material), 0},
    {"boneMatrixMap", &hkMeshBoneIndexMappingClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_boneMatrixMap), 0},
    {"primitiveType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_primitiveType), 0},
    {"numPrimitives", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_numPrimitives), 0},
    {"indexType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_indexType), 0},
    {"vertexStartIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_vertexStartIndex), 0},
    {"transformIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_transformIndex), 0},
    {"indexBufferOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape::Section, m_indexBufferOffset), 0},
};

const hkClass hkMemoryMeshShapeSectionClass(
    "hkMemoryMeshShapeSection",
    0,
    sizeof(hkMemoryMeshShape::Section),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshShape_SectionClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkMemoryMeshShape::Section::staticClass() {
    return hkMemoryMeshShapeSectionClass;
}

static void finishLoadedObjecthkMemoryMeshShapeSection(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshShape::Section(f);
}

static void cleanupLoadedObjecthkMemoryMeshShapeSection(void *p) {
    static_cast<hkMemoryMeshShape::Section *>(p)->~Section();
}

const hkTypeInfo hkMemoryMeshShapeSectionTypeInfo(
    "hkMemoryMeshShapeSection",
    "!hkMemoryMeshShape::Section",
    finishLoadedObjecthkMemoryMeshShapeSection,
    cleanupLoadedObjecthkMemoryMeshShapeSection,
    0,
    sizeof(hkMemoryMeshShape::Section));

const hkInternalClassMember hkMemoryMeshShape::Members[] = {
    {"sections", &hkMemoryMeshShapeSectionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape, m_sections), 0},
    {"indices16", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape, m_indices16), 0},
    {"indices32", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape, m_indices32), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshShape, m_name), 0},
};

const hkClass hkMemoryMeshShapeClass(
    "hkMemoryMeshShape",
    &hkMeshShapeClass,
    sizeof(hkMemoryMeshShape),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshShape::Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkMemoryMeshShape::staticClass() {
    return hkMemoryMeshShapeClass;
}

static void finishLoadedObjecthkMemoryMeshShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshShape(f);
}

static void cleanupLoadedObjecthkMemoryMeshShape(void *p) {
    static_cast<hkMemoryMeshShape *>(p)->~hkMemoryMeshShape();
}

static const void *getVtablehkMemoryMeshShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryMeshShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryMeshShape(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryMeshShapeTypeInfo(
    "hkMemoryMeshShape",
    "!hkMemoryMeshShape",
    finishLoadedObjecthkMemoryMeshShape,
    cleanupLoadedObjecthkMemoryMeshShape,
    getVtablehkMemoryMeshShape(),
    sizeof(hkMemoryMeshShape));
