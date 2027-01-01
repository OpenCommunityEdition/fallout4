#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasedefs.h"

class hkBool;
class hkUnionFind;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class Allocator> class hkArray;
template <class T> class hkFixedArray;

class hkUnionFind {
public:
    typedef hkFixedArray<int> IntArray;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkUnionFind);
    hkUnionFind(hkFixedArray<int> &, int);
    ~hkUnionFind() {}
    void clear();
    void beginAddEdges() { m_isCollapsed = 0; }
    void addEdge(int, int);
    void endAddEdges() {}
    hkResult assignGroups(hkArray<int, hkContainerHeapAllocator> &);
    hkBool isOneGroup();
    hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
    void reindex(const hkFixedArray<int> &, int, hkArray<int, hkContainerHeapAllocator> &);
    int moveBiggestGroupToIndexZero(hkArray<int, hkContainerHeapAllocator> &);
    int findRootOfNode(int);
    void unionRoots(int, int);
    void merge(const hkUnionFind &);
    int collapseTree();
private:
    int _findRootOfNode(int);
    void _unionRoots(int, int);
public:
    hkFixedArray<int> &m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    hkDebugOnlyMember<unsigned int> m_isAddingEdges;
};
