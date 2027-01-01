#pragma once
#include "havok/common/base/math/matrix/hkmatrix6f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkVector8f;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpVelocityAccumulator;
class hkpVelocityAccumulatorOffset;
struct hkp3dAngularMotorSolverInfo;
struct hkpConstraintChainMatrix6Triple;
struct hkpSolverInfo;

struct hkpConstraintChainMatrix6Triple {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintChainMatrix6Triple);
    hkMatrix6f m_lower;
    hkMatrix6f m_diagonalInv;
    hkMatrix6f m_upper;
    hkMatrix6f m_mtxDiag;
    hkMatrix6f m_mtxNextOffdiag;
};

struct hkpChainSolverInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpChainSolverInfo);
    hkpChainSolverInfo(const hkpSolverInfo &);
    const hkpSolverInfo &m_solverInfo;
    hkPadSpu<int> m_numConstraints;
    hkSimdFloat32 m_schemaTau;
    hkSimdFloat32 m_schemaDamping;
    hkPadSpu<hkp1Lin2AngJacobian *> m_j;
    hkPadSpu<hkp2AngJacobian *> m_jAng;
    hkPadSpu<hkpVelocityAccumulatorOffset *> m_va;
    hkPadSpu<hkpVelocityAccumulator *> m_accumsBase;
    hkPadSpu<hkpConstraintChainMatrix6Triple *> m_triples;
    hkPadSpu<hkp3dAngularMotorSolverInfo *> m_motorsState;
    hkPadSpu<hkVector8f *> m_gTempBuffer;
    hkPadSpu<hkVector8f *> m_velocitiesBuffer;
};

struct hkpCfmParam {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCfmParam);
    float m_linAdd;
    float m_linMul;
    float m_angAdd;
    float m_angMul;
};

struct hkpPoweredChainBuildJacobianParams {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPoweredChainBuildJacobianParams);
    int m_numConstraints;
    float m_chainTau;
    float m_chainDamping;
    hkpCfmParam m_cfm;
    hkpVelocityAccumulatorOffset *m_accumulators;
    const hkpVelocityAccumulator *m_accumsBase;
    hkp3dAngularMotorSolverInfo *m_motorsState;
    float m_maxTorqueHysterisys;
    unsigned char *m_childConstraintStatusWriteBackBuffer;
    hkp2AngJacobian *m_jacobiansEnd;
};
