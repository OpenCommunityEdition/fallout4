#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hkSimdFloat32;
class hknpJacobianHeaderSchema;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hknpSolverInfo;

struct hknpAtomSolverStep : public hknpSolverStep {
    hkPadSpu<const hknpJacobianHeaderSchema *> m_headerSchema;
};

namespace {

class hknpVelocityAccumulator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpVelocityAccumulator);
    const hkVector4f &getSumLinearVel() const;
    const hkVector4f &getSumAngularVel() const;
    void load(const hknpSolverSumVelocity *, const hknpSolverVelocity *);
    void store(hknpSolverVelocity *);
    void simpleLastIntegrate(const hknpSolverInfo &, const hkSimdFloat32 &);
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_sumLinearVel;
    hkVector4f m_sumAngularVel;
};

struct ExportAccumulators {
    void reset(hknpSolverVelocity *, hknpSolverVelocity *, const hknpSolverSumVelocity *, const hknpSolverSumVelocity *);
    void use(const hknpSolverInfo &, const hkSimdFloat32 &);
    hknpSolverVelocity *solverVelA;
    hknpSolverVelocity *solverVelB;
    const hknpSolverSumVelocity *solverSumVelA;
    const hknpSolverSumVelocity *solverSumVelB;
    hknpVelocityAccumulator acc[2];
    bool isLoaded;
};

}  // namespace
