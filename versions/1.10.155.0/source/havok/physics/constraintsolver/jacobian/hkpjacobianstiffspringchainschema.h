#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkp1Lin2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;
struct hkpConstraintChainTriple;

class __declspec(align(16)) hkpJacobianStiffSpringChainSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianStiffSpringChainSchema);
    void initStiffSpringChainSchema(int, hkpVelocityAccumulatorOffset *, float, float);
    static hkp1Lin2AngJacobian *getJacobians(hkpJacobianSchema *);
    hkpConstraintChainTriple *getMatrixBuffer();
    float *getTempBuffer();
    hkpVelocityAccumulatorOffset *getAccumulatorOffsetsBase();
    void *getEnd();
    float m_typeBuffer;
    unsigned short m_numConstraints;
    unsigned int m_size;
    float m_tau;
    float m_damping;
};
