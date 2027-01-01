#include "havok/cloth/setup/operator/meshbonedeform/hclmeshbonedeformsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMeshBoneDeformSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclTriangleSelectionInputClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclMeshBoneDeformSetupObjectTypeInfo;

static const hkInternalClassMember hclMeshBoneDeformSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_name), 0},
    {"inputBufferSetupObject", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_inputBufferSetupObject), 0},
    {"inputTriangleSelection", &hclTriangleSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_inputTriangleSelection), 0},
    {"outputTransformSetSetupObject", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_outputTransformSetSetupObject), 0},
    {"deformedBones", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_deformedBones), 0},
    {"maxTrianglesPerBone", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_maxTrianglesPerBone), 0},
    {"minimumTriangleWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshBoneDeformSetupObject, m_minimumTriangleWeight), 0},
};

const hkClass hclMeshBoneDeformSetupObjectClass(
    "hclMeshBoneDeformSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclMeshBoneDeformSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMeshBoneDeformSetupObjectClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hclMeshBoneDeformSetupObject::staticClass() {
    return hclMeshBoneDeformSetupObjectClass;
}

static void finishLoadedObjecthclMeshBoneDeformSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclMeshBoneDeformSetupObject(f);
}

static void cleanupLoadedObjecthclMeshBoneDeformSetupObject(void *p) {
    static_cast<hclMeshBoneDeformSetupObject *>(p)->~hclMeshBoneDeformSetupObject();
}

static const void *getVtablehclMeshBoneDeformSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclMeshBoneDeformSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclMeshBoneDeformSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclMeshBoneDeformSetupObjectTypeInfo(
    "hclMeshBoneDeformSetupObject",
    "!hclMeshBoneDeformSetupObject",
    finishLoadedObjecthclMeshBoneDeformSetupObject,
    cleanupLoadedObjecthclMeshBoneDeformSetupObject,
    getVtablehclMeshBoneDeformSetupObject(),
    sizeof(hclMeshBoneDeformSetupObject));
