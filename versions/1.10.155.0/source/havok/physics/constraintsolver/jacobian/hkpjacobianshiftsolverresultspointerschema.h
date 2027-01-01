#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianShiftSolverResultsPointerSchema : public hkpJacobianSchemaInfo::ShiftSolverResults {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianShiftSolverResultsPointerSchema);
    void initShiftSolverResultsPointer(unsigned char numSolverResultsToSkip);
    int getNumSolverResults() const { return m_numSolverResultsToSkip; }
private:
    unsigned int m_padding_1;
    unsigned char m_numSolverResultsToSkip;
    unsigned int m_padding2[2];
};
