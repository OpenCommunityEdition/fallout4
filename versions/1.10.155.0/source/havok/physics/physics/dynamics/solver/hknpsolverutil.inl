#pragma once

class hknpCsJacGridSchedulerInfo;

namespace {

struct JacGridPrioritySorter {
    JacGridPrioritySorter(const hknpCsJacGridSchedulerInfo *gridInfos) : m_gridInfos(gridInfos) {}
    bool operator()(int a, int b) const { return m_gridInfos[a].m_priority < m_gridInfos[b].m_priority; }
    const hknpCsJacGridSchedulerInfo *m_gridInfos;
};

}  // namespace

template <class T>
inline void hknpSolverUtil::sortJacGrids(const hknpCsJacGridSchedulerInfo *gridInfos, int numGrids, T &sortedGridIndices) {
    for (unsigned char i = 0; i < numGrids; ++i) {
        sortedGridIndices[i] = i;
    }
    hkAlgorithm::quickSort(sortedGridIndices.begin(), numGrids, JacGridPrioritySorter(gridInfos));
}
