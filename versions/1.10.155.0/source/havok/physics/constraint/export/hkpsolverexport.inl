#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkSpuDmaSparseWriter;

inline void hkSolverExportWriteOneResult(const hkVector4f &value, hkpSolverResults *resultsOut, hkSpuDmaSparseWriter *writer) {
    value.store<2, HK_IO_NATIVE_ALIGNED>(&resultsOut->m_impulseApplied);
}

inline void hkSolverExportWriteOneResult(const hkSimdFloat32 &impulseApplied, const hkSimdFloat32 &internalSolverData, hkpSolverResults *resultsOut, hkSpuDmaSparseWriter *writer) {
    impulseApplied.store<1>(&resultsOut->m_impulseApplied);
    internalSolverData.store<1>(&resultsOut->m_internalSolverData);
}

inline void hkSolverExportWriteTwoResults(const hkVector4f &value, hkpSolverResults *resultsOut, hkSpuDmaSparseWriter *writer) {
    value.store<4, HK_IO_NATIVE_ALIGNED>(&resultsOut->m_impulseApplied);
}
