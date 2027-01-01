#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hkSimdFloat32;
class hknpJacobianHeaderSchema;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hknpSolverInfo;

struct hknpAtomSolverStep : public hknpSolverStep {
    hkPadSpu<const hknpJacobianHeaderSchema *> m_headerSchema;  // 0x30
};

namespace `anonymous-namespace' {

class hknpVelocityAccumulator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const hkVector4f & getSumLinearVel() const;
    const hkVector4f & getSumAngularVel() const;
    void load(const hknpSolverSumVelocity *, const hknpSolverVelocity *);
    void store(hknpSolverVelocity *);
    void simpleLastIntegrate(const hknpSolverInfo &, const hkSimdFloat32 &);
    hkVector4f m_linearVel;  // 0x0
    hkVector4f m_angularVel;  // 0x10
    hkVector4f m_invMasses;  // 0x20
    hkVector4f m_sumLinearVel;  // 0x30
    hkVector4f m_sumAngularVel;  // 0x40
};

struct ExportAccumulators {
    void reset(hknpSolverVelocity *, hknpSolverVelocity *, const hknpSolverSumVelocity *, const hknpSolverSumVelocity *);
    void use(const hknpSolverInfo &, const hkSimdFloat32 &);
    hknpSolverVelocity * solverVelA;  // 0x0
    hknpSolverVelocity * solverVelB;  // 0x8
    const hknpSolverSumVelocity * solverSumVelA;  // 0x10
    const hknpSolverSumVelocity * solverSumVelB;  // 0x18
    `anonymous-namespace'::hknpVelocityAccumulator acc[2];  // 0x20
    bool isLoaded;  // 0xc0
};

}  // namespace `anonymous-namespace'
