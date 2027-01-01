#pragma once
#include "havok/source/common/base/types/hkbasedefs.h"

class hkBool;
class hkUnionFind;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkFixedArray;

class hkUnionFind {
public:
    typedef hkFixedArray<int> IntArray;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkUnionFind(hkFixedArray<int> &, int);
    ~hkUnionFind();
    void clear();
    void beginAddEdges();
    void addEdge(int, int);
    void endAddEdges();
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
    hkFixedArray<int> & m_parents;  // 0x0
    int m_numNodes;  // 0x8
    unsigned int m_isCollapsed;  // 0xc
    int m_numRoots;  // 0x10
    hkDebugOnlyMember<unsigned int> m_isAddingEdges;  // 0x14
};
