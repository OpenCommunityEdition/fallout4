#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"

class hkpVelocityAccumulator;

struct hkpConstraintChainTriple {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float m_lower;  // 0x0
    float m_diagonal;  // 0x4
    float m_upper;  // 0x8
};

struct hkpConstraintChainMatrixTriple {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMatrix3f m_lower;  // 0x0
    hkMatrix3f m_diagonalInv;  // 0x30
    hkMatrix3f m_upper;  // 0x60
};

class hkpVelocityAccumulatorOffset {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpVelocityAccumulatorOffset(const hkpVelocityAccumulator *, const hkpVelocityAccumulator *);
    hkpVelocityAccumulatorOffset();
    const hkpVelocityAccumulator & getAccumulator(const hkpVelocityAccumulator *);
    hkpVelocityAccumulator & getAccumulator(hkpVelocityAccumulator *);
    unsigned int m_offset;  // 0x0
};
