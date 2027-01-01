#pragma once
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianShiftSolverResultsPointerSchema : public hkpJacobianSchemaInfo::ShiftSolverResults {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initShiftSolverResultsPointer(unsigned char numSolverResultsToSkip);
    int getNumSolverResults() const;
private:
    unsigned int m_padding_1;  // 0x0
    unsigned char m_numSolverResultsToSkip;  // 0x4
    unsigned int m_padding2[2];  // 0x8
};
