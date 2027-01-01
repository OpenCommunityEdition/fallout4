#pragma once

class hkVector8f;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;
struct hkp3dAngularMotorSolverInfo;
struct hkpConstraintChainMatrix6Triple;

class hkpJacobianPoweredChainSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initPoweredChainSchema(int, hkpVelocityAccumulatorOffset *, float, float, hkp3dAngularMotorSolverInfo *, unsigned char *);
    static hkp1Lin2AngJacobian * getLinearJacobians(hkpJacobianSchema *);
    static hkp2AngJacobian * getAngularJacobians(hkpJacobianSchema *, int);
    hkpConstraintChainMatrix6Triple * getMatrixBuffer();
    hkVector8f * getTempBuffer();
    hkVector8f * getVelocityBuffer();
    hkpVelocityAccumulatorOffset * getAccumulatorOffsetsBase();
    hkp3dAngularMotorSolverInfo * getChildConstraintStatusBase();
    void * getEnd();
    float m_typeBuffer;  // 0x0
    unsigned short m_numConstraints;  // 0x4
    union {
        unsigned char * m_statusFlagsOutput;  // 0x8
        unsigned __int64 m_padding1;  // 0x8
    };
    unsigned int m_size;  // 0x10
    float m_maxTorqueHysterisys;  // 0x14
    float m_tau;  // 0x18
    float m_damping;  // 0x1c
};
