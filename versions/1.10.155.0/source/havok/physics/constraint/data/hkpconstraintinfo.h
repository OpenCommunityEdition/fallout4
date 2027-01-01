#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpConstraintInfo;

namespace hkpJacobianSchemaInfo {

struct End {
};

struct Header {
};

struct Goto {
};

struct ShiftSolverResults {
};

struct Bilateral1D {
};

struct BilateralUserTau1D {
};

struct LinearLimits1D {
};

struct Friction1D {
};

struct LinearMotor1D {
};

struct StableBallSocket {
};

struct NpStableBallSocket {
};

struct StableAngular3D {
};

struct NpStableAngular3D {
};

struct Pulley1D {
};

struct Angular1D {
};

struct AngularLimits1D {
};

struct AngularFriction1D {
};

struct AngularMotor1D {
};

struct SingleContact {
};

struct PairContact {
};

struct WheelFriction {
};

struct Friction2D {
};

struct Friction3D {
};

struct RollingFriction2D {
};

struct SetMass {
};

struct AddVelocity {
};

struct SetCenterOfMass {
};

struct StiffSpringChain {
};

struct BallSocketChain {
};

struct StabilizedBallSocketChain {
};

struct PoweredChain {
};

struct StableStiffSpring {
};

struct NpStableStiffSpring {
};

struct DeformableLinear3D {
};

struct NpDeformableLinear3D {
};

struct DeformableAngular3D {
};

struct NpDeformableAngular3D {
};

}  // namespace hkpJacobianSchemaInfo

struct hkpConstraintInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintInfo);
    template <class T>
    void addMultiple(int);
    void clear();
    void addHeader() { m_sizeOfSchemas += 0x20; }
    void add(const hkpConstraintInfo &);
    void add(int schemaSize, int numSolverResults, int numSolverElemTemps) {
        m_sizeOfSchemas += schemaSize;
        m_numSolverResults += numSolverResults;
        m_numSolverElemTemps += numSolverElemTemps;
    }
    void sub(const hkpConstraintInfo &);
    void merge(const hkpConstraintInfo &);
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};
