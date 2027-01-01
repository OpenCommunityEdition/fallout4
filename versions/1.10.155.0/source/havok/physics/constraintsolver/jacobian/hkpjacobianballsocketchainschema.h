#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
class hkp1Lin2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;
struct hkpConstraintChainMatrixTriple;

class __declspec(align(16)) hkpJacobianBallSocketChainSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianBallSocketChainSchema);
    void initBallSocketChainSchema(int, hkpVelocityAccumulatorOffset *, float, float);
    static hkp1Lin2AngJacobian *getJacobians(hkpJacobianSchema *);
    hkpConstraintChainMatrixTriple *getMatrixBuffer();
    hkVector4f *getTempBuffer();
    hkpVelocityAccumulatorOffset *getAccumulatorOffsetsBase();
    void *getEnd();
    float m_typeBuffer;
    unsigned short m_numConstraints;
    unsigned int m_size;
    float m_tau;
    float m_damping;
};
