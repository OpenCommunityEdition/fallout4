#pragma once

inline void hkpSolverResults::init() {
    m_impulseApplied = 0.0f;
    m_internalSolverData = 0.0f;
}

inline hkpSolverResults::hkpSolverResults() {
    init();
}
