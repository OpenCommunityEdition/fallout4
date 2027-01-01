#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpVelocityAccumulator;

struct hkpConstraintChainTriple {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintChainTriple);
    float m_lower;
    float m_diagonal;
    float m_upper;
};

struct hkpConstraintChainMatrixTriple {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintChainMatrixTriple);
    hkMatrix3f m_lower;
    hkMatrix3f m_diagonalInv;
    hkMatrix3f m_upper;
};

class hkpVelocityAccumulatorOffset {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVelocityAccumulatorOffset);
    hkpVelocityAccumulatorOffset(const hkpVelocityAccumulator *, const hkpVelocityAccumulator *);
    hkpVelocityAccumulatorOffset() {}
    const hkpVelocityAccumulator &getAccumulator(const hkpVelocityAccumulator *);
    hkpVelocityAccumulator &getAccumulator(hkpVelocityAccumulator *);
    unsigned int m_offset;
};
