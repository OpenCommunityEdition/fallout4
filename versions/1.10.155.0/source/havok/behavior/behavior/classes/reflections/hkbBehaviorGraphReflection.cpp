#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

extern const hkClass hkbBehaviorGraphClass;
extern const hkClassEnum *hkbBehaviorGraphVariableModeEnum;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbBehaviorGraphDataClass;
extern const hkTypeInfo hkbBehaviorGraphTypeInfo;

static const hkInternalClassEnumItem hkbBehaviorGraphVariableModeEnumItems[] = {
    {0, "VARIABLE_MODE_DISCARD_WHEN_INACTIVE"},
    {1, "VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE"},
};

static const hkInternalClassEnum hkbBehaviorGraphEnums[] = {
    {"VariableMode", hkbBehaviorGraphVariableModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbBehaviorGraphVariableModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbBehaviorGraphEnums[0]);

const hkInternalClassMember hkbBehaviorGraph::Members[] = {
    {"variableMode", 0, hkbBehaviorGraphVariableModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbBehaviorGraph, m_variableMode), 0},
    {"uniqueIdPool", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_uniqueIdPool), 0},
    {"idToStateMachineTemplateMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_idToStateMachineTemplateMap), 0},
    {"mirroredExternalIdMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_mirroredExternalIdMap), 0},
    {"pseudoRandomGenerator", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_pseudoRandomGenerator), 0},
    {"rootGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraph, m_rootGenerator), 0},
    {"data", &hkbBehaviorGraphDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraph, m_data), 0},
    {"template", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_template), 0},
    {"rootGeneratorClone", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_rootGeneratorClone), 0},
    {"activeNodes", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_activeNodes), 0},
    {"globalTransitionData", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_globalTransitionData), 0},
    {"eventIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_eventIdMap), 0},
    {"attributeIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_attributeIdMap), 0},
    {"variableIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_variableIdMap), 0},
    {"characterPropertyIdMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_characterPropertyIdMap), 0},
    {"variableValueSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_variableValueSet), 0},
    {"nodeTemplateToCloneMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_nodeTemplateToCloneMap), 0},
    {"stateListenerTemplateToCloneMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_stateListenerTemplateToCloneMap), 0},
    {"recentlyCreatedClones", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_recentlyCreatedClones), 0},
    {"nodePartitionInfo", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_nodePartitionInfo), 0},
    {"numIntermediateOutputs", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_numIntermediateOutputs), 0},
    {"intermediateOutputSizes", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_intermediateOutputSizes), 0},
    {"jobs", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_jobs), 0},
    {"allPartitionMemory", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_allPartitionMemory), 0},
    {"internalToRootVariableIdMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_internalToRootVariableIdMap), 0},
    {"internalToCharacterCharacterPropertyIdMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_internalToCharacterCharacterPropertyIdMap), 0},
    {"internalToRootAttributeIdMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_internalToRootAttributeIdMap), 0},
    {"nextUniqueId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_nextUniqueId), 0},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_isActive), 0},
    {"isLinked", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_isLinked), 0},
    {"updateActiveNodes", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_updateActiveNodes), 0},
    {"updateActiveNodesForEnable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_updateActiveNodesForEnable), 0},
    {"checkNodeValidity", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_checkNodeValidity), 0},
    {"stateOrTransitionChanged", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBehaviorGraph, m_stateOrTransitionChanged), 0},
};

const hkClass hkbBehaviorGraphClass(
    "hkbBehaviorGraph",
    &hkbGeneratorClass,
    sizeof(hkbBehaviorGraph),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbBehaviorGraphEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorGraph::Members),
    34,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorGraph::staticClass() {
    return hkbBehaviorGraphClass;
}

static void finishLoadedObjecthkbBehaviorGraph(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorGraph(f);
}

static void cleanupLoadedObjecthkbBehaviorGraph(void *p) {
    static_cast<hkbBehaviorGraph *>(p)->~hkbBehaviorGraph();
}

static const void *getVtablehkbBehaviorGraph() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorGraph)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorGraph(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorGraphTypeInfo(
    "hkbBehaviorGraph",
    "!hkbBehaviorGraph",
    finishLoadedObjecthkbBehaviorGraph,
    cleanupLoadedObjecthkbBehaviorGraph,
    getVtablehkbBehaviorGraph(),
    sizeof(hkbBehaviorGraph));
