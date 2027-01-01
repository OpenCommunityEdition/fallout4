#pragma once
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclSetupMesh;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hclSimulationSetupMeshMapOptions {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclSimulationSetupMeshMapOptions);
    static const hkClass &staticClass();
    hclSimulationSetupMeshMapOptions(hkFinishLoadedObjectFlag flag) : m_vertexSelection(flag) {}
    hclSimulationSetupMeshMapOptions();
    static const hkInternalClassMember Members[];
    hkBool m_collapseVertices;
    float m_collapseThreshold;
    hclVertexSelectionInput m_vertexSelection;
};

struct hclSimulationSetupMeshMap {
    struct SectionIndex {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SectionIndex);
        SectionIndex();
        SectionIndex(int, int);
        int m_section;
        int m_index;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclSimulationSetupMeshMap);
    hclSimulationSetupMeshMap(const hclSimulationSetupMeshMap &);
    hclSimulationSetupMeshMap(const hclSetupMesh *, const hclSimulationSetupMeshMapOptions &);
    hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_originalToSimulationVertexIndexMap;
    hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_originalToSimulationTriangleIndexMap;
    hkArray<SectionIndex, hkContainerHeapAllocator> m_simulationToOriginalVertexIndexMap;
    hkArray<SectionIndex, hkContainerHeapAllocator> m_simulationToOriginalTriangleIndexMap;
};
