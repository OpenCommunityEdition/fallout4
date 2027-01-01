#pragma once
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclClothSetupExecution;
class hclOperator;
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class DependencyMap {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DependencyMap);
    DependencyMap(hclClothSetupExecution &, hkArray<const hclOperator *, hkContainerHeapAllocator> &);
    unsigned int splitClothSetup(hkPointerMultiMap<unsigned int, const hclOperator *> &);
private:
    void _addDependencies(const hclOperator *, const hkArray<const hkReferencedObject *, hkContainerHeapAllocator> &);
    void _getDependencies(const hclOperator *, hkArray<const hkReferencedObject *, hkContainerHeapAllocator> &);
    void _getDependants(const hkReferencedObject *, hkArray<const hclOperator *, hkContainerHeapAllocator> &);
    void _findAssociatedOperatorsRecursive(const hclOperator *, hkArray<const hclOperator *, hkContainerHeapAllocator> &);
    hclClothSetupExecution &m_executionData;
    hkArray<const hclOperator *, hkContainerHeapAllocator> &m_operators;
    hkPointerMultiMap<const hclOperator *, const hkReferencedObject *> m_sourceToTargets;
    hkPointerMultiMap<const hkReferencedObject *, const hclOperator *> m_targetToSource;
};
