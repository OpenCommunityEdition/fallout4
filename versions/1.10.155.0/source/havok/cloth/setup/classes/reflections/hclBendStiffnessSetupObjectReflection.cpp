#include "havok/cloth/setup/constraint/bendstiffness/hclbendstiffnesssetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendStiffnessSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclBendStiffnessSetupObjectTypeInfo;

static const hkInternalClassMember hclBendStiffnessSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendStiffnessSetupObject, m_simulationMesh), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessSetupObject, m_vertexSelection), 0},
    {"bendStiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessSetupObject, m_bendStiffness), 0},
    {"useRestPoseConfig", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendStiffnessSetupObject, m_useRestPoseConfig), 0},
};

const hkClass hclBendStiffnessSetupObjectClass(
    "hclBendStiffnessSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclBendStiffnessSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendStiffnessSetupObjectClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclBendStiffnessSetupObject::staticClass() {
    return hclBendStiffnessSetupObjectClass;
}

static void finishLoadedObjecthclBendStiffnessSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendStiffnessSetupObject(f);
}

static void cleanupLoadedObjecthclBendStiffnessSetupObject(void *p) {
    static_cast<hclBendStiffnessSetupObject *>(p)->~hclBendStiffnessSetupObject();
}

static const void *getVtablehclBendStiffnessSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendStiffnessSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendStiffnessSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclBendStiffnessSetupObjectTypeInfo(
    "hclBendStiffnessSetupObject",
    "!hclBendStiffnessSetupObject",
    finishLoadedObjecthclBendStiffnessSetupObject,
    cleanupLoadedObjecthclBendStiffnessSetupObject,
    getVtablehclBendStiffnessSetupObject(),
    sizeof(hclBendStiffnessSetupObject));
