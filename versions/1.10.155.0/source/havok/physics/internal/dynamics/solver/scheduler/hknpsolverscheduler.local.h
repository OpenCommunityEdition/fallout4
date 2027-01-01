#pragma once
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"

class hknpCsJacGridSchedulerInfo;

namespace `anonymous-namespace' {

struct CellInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CellInfo(int, int);
    CellInfo();
    int m_numElements;  // 0x0
    int m_cellIndex;  // 0x4
};

struct JacGridGroupSorter {
    JacGridGroupSorter(const hknpCsJacGridSchedulerInfo *);
    bool operator()(int, int) const;
    const hknpCsJacGridSchedulerInfo * m_gridInfos;  // 0x0
};

struct SortByLinkCost {
    SortByLinkCost(int *, hknpSpaceSplitter *);
    bool operator()(const hknpSpaceSplitter::Link &, const hknpSpaceSplitter::Link &);
    int * m_costs;  // 0x0
    hknpSpaceSplitter * m_split;  // 0x8
};

}  // namespace `anonymous-namespace'
