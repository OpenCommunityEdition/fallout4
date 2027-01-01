#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"

class hknpCsJacGridSchedulerInfo;

namespace {

struct CellInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CellInfo);
    CellInfo(int, int);
    CellInfo();
    int m_numElements;
    int m_cellIndex;
};

struct JacGridGroupSorter {
    JacGridGroupSorter(const hknpCsJacGridSchedulerInfo *);
    bool operator()(int, int) const;
    const hknpCsJacGridSchedulerInfo *m_gridInfos;
};

struct SortByLinkCost {
    SortByLinkCost(int *, hknpSpaceSplitter *);
    bool operator()(const hknpSpaceSplitter::Link &, const hknpSpaceSplitter::Link &);
    int *m_costs;
    hknpSpaceSplitter *m_split;
};

}  // namespace
