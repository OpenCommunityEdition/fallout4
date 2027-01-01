#pragma once

inline hknpCsJacRange::hknpCsJacRange(unsigned char solverId) : m_solverId(solverId) {}

inline hknpCsJacAndTempsRange::hknpCsJacAndTempsRange(unsigned char solverId) : hknpCsJacRange(solverId) {}

template <class GRID>
inline void hknpCsAbstractJacGrid::init(GRID &grid) {
    m_stride = sizeof(*grid.m_entries.begin());
    m_size = grid.m_entries.getSize();
    m_ranges = reinterpret_cast<unsigned char *>(grid.m_entries.begin());
}

inline hknpCsJacRange *hknpCsAbstractJacGrid::at(int index) {
    return reinterpret_cast<hknpCsJacRange *>(m_ranges + m_stride * index);
}

// All jacobian ranges of the same solver that follow each other.
template <class JAC_RANGE, class FUNCTION>
inline hknpCsJacRange *hknpConstraintSolver::iterateAllocateTemps(FUNCTION impl, hknpCsJacRange *jacRange_, hknpCsUint8Writer *writer) {
    JAC_RANGE *jacRange = static_cast<JAC_RANGE *>(jacRange_);
    const unsigned char solverId = jacRange->m_solverId;
    do {
        if (impl) {
            impl(jacRange, writer);
        }
        jacRange = static_cast<JAC_RANGE *>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

template <class JAC_RANGE, class FUNCTION>
inline const hknpCsJacRange *hknpConstraintSolver::iterateSolveJacobians(FUNCTION impl, const hknpSimulationThreadContext &tl, const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep, const hknpCsJacRange *jacRange_, hknpSolverVelocity *__restrict solverVelA, hknpSolverVelocity *__restrict solverVelB, const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB) {
    const JAC_RANGE *jacRange = static_cast<const JAC_RANGE *>(jacRange_);
    const unsigned char solverId = jacRange->m_solverId;
    do {
        if (impl) {
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        }
        jacRange = static_cast<const JAC_RANGE *>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

inline hknpCsAtomJacRange::hknpCsAtomJacRange() : hknpCsJacAndTempsRange(hknpConstraintSolverType::ATOM_CONSTRAINT_SOLVER) {}

inline hknpCsAtomJacRange::hknpCsAtomJacRange(unsigned char solverId) : hknpCsJacAndTempsRange(solverId) {}

inline hknpCsJacGridSchedulerInfo::hknpCsJacGridSchedulerInfo() {}

inline void hknpCsJacGridSchedulerInfo::setIsLinkGrid() {
    m_flags.clear(CELL_ARRAY);
    m_flags.orWith(LINK_GRID);
}

inline bool hknpCsJacGridSchedulerInfo::isLinkGrid() const {
    return m_flags.anyIsSet(LINK_GRID);
}

inline void hknpCsJacGridSchedulerInfo::setIsCellArray() {
    m_flags.clear(LINK_GRID);
    m_flags.orWith(CELL_ARRAY);
}

inline bool hknpCsJacGridSchedulerInfo::isCellArray() const {
    return m_flags.anyIsSet(CELL_ARRAY);
}
