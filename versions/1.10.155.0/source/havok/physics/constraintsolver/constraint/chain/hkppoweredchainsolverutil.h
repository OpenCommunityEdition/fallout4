#pragma once
#include "havok/common/base/math/matrix/hkmatrix6f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkVector8f;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpVelocityAccumulator;
class hkpVelocityAccumulatorOffset;
struct hkp3dAngularMotorSolverInfo;
struct hkpConstraintChainMatrix6Triple;
struct hkpSolverInfo;

struct hkpConstraintChainMatrix6Triple {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMatrix6f m_lower;  // 0x0
    hkMatrix6f m_diagonalInv;  // 0xc0
    hkMatrix6f m_upper;  // 0x180
    hkMatrix6f m_mtxDiag;  // 0x240
    hkMatrix6f m_mtxNextOffdiag;  // 0x300
};

struct hkpChainSolverInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpChainSolverInfo(const hkpSolverInfo &);
    const hkpSolverInfo & m_solverInfo;  // 0x0
    hkPadSpu<int> m_numConstraints;  // 0x8
    hkSimdFloat32 m_schemaTau;  // 0x10
    hkSimdFloat32 m_schemaDamping;  // 0x20
    hkPadSpu<hkp1Lin2AngJacobian *> m_j;  // 0x30
    hkPadSpu<hkp2AngJacobian *> m_jAng;  // 0x38
    hkPadSpu<hkpVelocityAccumulatorOffset *> m_va;  // 0x40
    hkPadSpu<hkpVelocityAccumulator *> m_accumsBase;  // 0x48
    hkPadSpu<hkpConstraintChainMatrix6Triple *> m_triples;  // 0x50
    hkPadSpu<hkp3dAngularMotorSolverInfo *> m_motorsState;  // 0x58
    hkPadSpu<hkVector8f *> m_gTempBuffer;  // 0x60
    hkPadSpu<hkVector8f *> m_velocitiesBuffer;  // 0x68
};

struct hkpCfmParam {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float m_linAdd;  // 0x0
    float m_linMul;  // 0x4
    float m_angAdd;  // 0x8
    float m_angMul;  // 0xc
};

struct hkpPoweredChainBuildJacobianParams {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int m_numConstraints;  // 0x0
    float m_chainTau;  // 0x4
    float m_chainDamping;  // 0x8
    hkpCfmParam m_cfm;  // 0xc
    hkpVelocityAccumulatorOffset * m_accumulators;  // 0x20
    const hkpVelocityAccumulator * m_accumsBase;  // 0x28
    hkp3dAngularMotorSolverInfo * m_motorsState;  // 0x30
    float m_maxTorqueHysterisys;  // 0x38
    unsigned char * m_childConstraintStatusWriteBackBuffer;  // 0x40
    hkp2AngJacobian * m_jacobiansEnd;  // 0x48
};
