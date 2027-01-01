#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmeshmap.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSimulationSetupMeshMapOptionsClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkTypeInfo hclSimulationSetupMeshMapOptionsTypeInfo;

static const hkInternalClassMember hclSimulationSetupMeshMapOptionsClass_Members[] = {
    {"collapseVertices", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulationSetupMeshMapOptions, m_collapseVertices), 0},
    {"collapseThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulationSetupMeshMapOptions, m_collapseThreshold), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSimulationSetupMeshMapOptions, m_vertexSelection), 0},
};

const hkClass hclSimulationSetupMeshMapOptionsClass(
    "hclSimulationSetupMeshMapOptions",
    0,
    sizeof(hclSimulationSetupMeshMapOptions),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSimulationSetupMeshMapOptionsClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclSimulationSetupMeshMapOptions::staticClass() {
    return hclSimulationSetupMeshMapOptionsClass;
}

static void finishLoadedObjecthclSimulationSetupMeshMapOptions(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSimulationSetupMeshMapOptions(f);
}

static void cleanupLoadedObjecthclSimulationSetupMeshMapOptions(void *p) {
    static_cast<hclSimulationSetupMeshMapOptions *>(p)->~hclSimulationSetupMeshMapOptions();
}

const hkTypeInfo hclSimulationSetupMeshMapOptionsTypeInfo(
    "hclSimulationSetupMeshMapOptions",
    "!hclSimulationSetupMeshMapOptions",
    finishLoadedObjecthclSimulationSetupMeshMapOptions,
    cleanupLoadedObjecthclSimulationSetupMeshMapOptions,
    0,
    sizeof(hclSimulationSetupMeshMapOptions));
