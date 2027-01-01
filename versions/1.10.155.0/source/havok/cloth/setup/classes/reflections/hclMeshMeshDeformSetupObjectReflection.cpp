#include "havok/cloth/setup/operator/meshmeshdeform/hclmeshmeshdeformsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMeshMeshDeformSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclTriangleSelectionInputClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClassEnum *hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclMeshMeshDeformSetupObjectTypeInfo;

static const hkInternalClassMember hclMeshMeshDeformSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_name), 0},
    {"inputBufferSetupObject", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_inputBufferSetupObject), 0},
    {"inputTriangleSelection", &hclTriangleSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_inputTriangleSelection), 0},
    {"outputBufferSetupObject", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_outputBufferSetupObject), 0},
    {"outputVertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_outputVertexSelection), 0},
    {"influenceRadiusPerVertex", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_influenceRadiusPerVertex), 0},
    {"scaleNormalBehaviour", 0, hclMeshMeshDeformOperatorScaleNormalBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_scaleNormalBehaviour), 0},
    {"maxTrianglesPerVertex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_maxTrianglesPerVertex), 0},
    {"minimumTriangleWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_minimumTriangleWeight), 0},
    {"deformNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_deformNormals), 0},
    {"deformTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_deformTangents), 0},
    {"deformBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_deformBiTangents), 0},
    {"useMeshTopology", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformSetupObject, m_useMeshTopology), 0},
};

const hkClass hclMeshMeshDeformSetupObjectClass(
    "hclMeshMeshDeformSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclMeshMeshDeformSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMeshMeshDeformSetupObjectClass_Members),
    13,
    0,
    0,
    0,
    2);

const hkClass &hclMeshMeshDeformSetupObject::staticClass() {
    return hclMeshMeshDeformSetupObjectClass;
}

static void finishLoadedObjecthclMeshMeshDeformSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclMeshMeshDeformSetupObject(f);
}

static void cleanupLoadedObjecthclMeshMeshDeformSetupObject(void *p) {
    static_cast<hclMeshMeshDeformSetupObject *>(p)->~hclMeshMeshDeformSetupObject();
}

static const void *getVtablehclMeshMeshDeformSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclMeshMeshDeformSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclMeshMeshDeformSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclMeshMeshDeformSetupObjectTypeInfo(
    "hclMeshMeshDeformSetupObject",
    "!hclMeshMeshDeformSetupObject",
    finishLoadedObjecthclMeshMeshDeformSetupObject,
    cleanupLoadedObjecthclMeshMeshDeformSetupObject,
    getVtablehclMeshMeshDeformSetupObject(),
    sizeof(hclMeshMeshDeformSetupObject));
