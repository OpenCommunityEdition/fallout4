#pragma once

class hknpCsJacGridSchedulerInfo;

namespace {

struct JacGridPrioritySorter {
    JacGridPrioritySorter(const hknpCsJacGridSchedulerInfo *);
    bool operator()(int, int) const;
    const hknpCsJacGridSchedulerInfo *m_gridInfos;
};

}  // namespace
