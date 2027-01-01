#include "havok/cloth/setup/constraint/standardlink/hclstandardlinksetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclStandardLinkSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclEdgeSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclStandardLinkSetupObjectTypeInfo;

static const hkInternalClassMember hclStandardLinkSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_simulationMesh), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_vertexSelection), 0},
    {"edgeSelection", &hclEdgeSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_edgeSelection), 0},
    {"ignoreHiddenEdges", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_ignoreHiddenEdges), 0},
    {"stiffness", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_stiffness), 0},
    {"allowedCompression", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_allowedCompression), 0},
    {"allowedStretching", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclStandardLinkSetupObject, m_allowedStretching), 0},
};

const hkClass hclStandardLinkSetupObjectClass(
    "hclStandardLinkSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclStandardLinkSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclStandardLinkSetupObjectClass_Members),
    8,
    0,
    0,
    0,
    2);

const hkClass &hclStandardLinkSetupObject::staticClass() {
    return hclStandardLinkSetupObjectClass;
}

static void finishLoadedObjecthclStandardLinkSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclStandardLinkSetupObject(f);
}

static void cleanupLoadedObjecthclStandardLinkSetupObject(void *p) {
    static_cast<hclStandardLinkSetupObject *>(p)->~hclStandardLinkSetupObject();
}

static const void *getVtablehclStandardLinkSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclStandardLinkSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclStandardLinkSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclStandardLinkSetupObjectTypeInfo(
    "hclStandardLinkSetupObject",
    "!hclStandardLinkSetupObject",
    finishLoadedObjecthclStandardLinkSetupObject,
    cleanupLoadedObjecthclStandardLinkSetupObject,
    getVtablehclStandardLinkSetupObject(),
    sizeof(hclStandardLinkSetupObject));
