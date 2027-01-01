#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"

class hkpJacobianShiftSolverResultsPointerSchema : public hkpJacobianSchemaInfo::ShiftSolverResults {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianShiftSolverResultsPointerSchema);
    void initShiftSolverResultsPointer(unsigned char numSolverResultsToSkip) {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema *>(this), hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER);
        m_numSolverResultsToSkip = numSolverResultsToSkip;
    }
    int getNumSolverResults() const { return m_numSolverResultsToSkip; }
private:
    unsigned int m_padding_1;
    unsigned char m_numSolverResultsToSkip;
    unsigned int m_padding2[2];
};
