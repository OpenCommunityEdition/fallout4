#pragma once

class hkp1Lin2AngJacobian;
class hkpJacobianSchema;
class hkpVelocityAccumulatorOffset;
struct hkpConstraintChainTriple;

class hkpJacobianStiffSpringChainSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initStiffSpringChainSchema(int, hkpVelocityAccumulatorOffset *, float, float);
    static hkp1Lin2AngJacobian * getJacobians(hkpJacobianSchema *);
    hkpConstraintChainTriple * getMatrixBuffer();
    float * getTempBuffer();
    hkpVelocityAccumulatorOffset * getAccumulatorOffsetsBase();
    void * getEnd();
    float m_typeBuffer;  // 0x0
    unsigned short m_numConstraints;  // 0x4
    unsigned int m_size;  // 0x8
    float m_tau;  // 0xc
    float m_damping;  // 0x10
};
