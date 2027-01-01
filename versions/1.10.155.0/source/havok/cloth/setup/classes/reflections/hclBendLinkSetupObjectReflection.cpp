#include "havok/cloth/setup/constraint/bendlink/hclbendlinksetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBendLinkSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclBendLinkSetupObjectTypeInfo;

static const hkInternalClassMember hclBendLinkSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_simulationMesh), 0},
    {"createStandardLinks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_createStandardLinks), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_vertexSelection), 0},
    {"bendStiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_bendStiffness), 0},
    {"stretchStiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_stretchStiffness), 0},
    {"flatnessFactor", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBendLinkSetupObject, m_flatnessFactor), 0},
};

const hkClass hclBendLinkSetupObjectClass(
    "hclBendLinkSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclBendLinkSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBendLinkSetupObjectClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hclBendLinkSetupObject::staticClass() {
    return hclBendLinkSetupObjectClass;
}

static void finishLoadedObjecthclBendLinkSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBendLinkSetupObject(f);
}

static void cleanupLoadedObjecthclBendLinkSetupObject(void *p) {
    static_cast<hclBendLinkSetupObject *>(p)->~hclBendLinkSetupObject();
}

static const void *getVtablehclBendLinkSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBendLinkSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBendLinkSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclBendLinkSetupObjectTypeInfo(
    "hclBendLinkSetupObject",
    "!hclBendLinkSetupObject",
    finishLoadedObjecthclBendLinkSetupObject,
    cleanupLoadedObjecthclBendLinkSetupObject,
    getVtablehclBendLinkSetupObject(),
    sizeof(hclBendLinkSetupObject));
