#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector8f;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;
struct hkp3dAngularMotorSolverInfo;
struct hkpConstraintChainMatrix6Triple;

class hkpJacobianPoweredChainSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianPoweredChainSchema);
    void initPoweredChainSchema(int, hkpVelocityAccumulatorOffset *, float, float, hkp3dAngularMotorSolverInfo *, unsigned char *);
    static hkp1Lin2AngJacobian *getLinearJacobians(hkpJacobianSchema *);
    static hkp2AngJacobian *getAngularJacobians(hkpJacobianSchema *, int);
    hkpConstraintChainMatrix6Triple *getMatrixBuffer();
    hkVector8f *getTempBuffer();
    hkVector8f *getVelocityBuffer();
    hkpVelocityAccumulatorOffset *getAccumulatorOffsetsBase();
    hkp3dAngularMotorSolverInfo *getChildConstraintStatusBase();
    void *getEnd();
    float m_typeBuffer;
    unsigned short m_numConstraints;
    union {
        unsigned char *m_statusFlagsOutput;
        unsigned __int64 m_padding1;
    };
    unsigned int m_size;
    float m_maxTorqueHysterisys;
    float m_tau;
    float m_damping;
};
