#pragma once

class hknpCsJacGridSchedulerInfo;

namespace `anonymous-namespace' {

struct JacGridPrioritySorter {
    JacGridPrioritySorter(const hknpCsJacGridSchedulerInfo *);
    bool operator()(int, int) const;
    const hknpCsJacGridSchedulerInfo * m_gridInfos;  // 0x0
};

}  // namespace `anonymous-namespace'
