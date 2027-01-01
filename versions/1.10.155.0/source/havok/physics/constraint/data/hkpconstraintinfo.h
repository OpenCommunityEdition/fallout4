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
    enum {
        SIZE = 0x30,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct BilateralUserTau1D {
    enum {
        SIZE = 0x40,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct LinearLimits1D {
    enum {
        SIZE = 0x40,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct Friction1D {
    enum {
        SIZE = 0x40,
        NUM_SOLVER_RESULTS = 2,
        NUM_SOLVER_ELEM_TEMPS = 2,
    };
};

struct LinearMotor1D {
    enum {
        SIZE = 0x50,
        NUM_SOLVER_RESULTS = 2,
        NUM_SOLVER_ELEM_TEMPS = 2,
    };
};

struct StableBallSocket {
};

struct NpStableBallSocket {
};

struct StableAngular3D {
    enum {
        SIZE = 0x30,
        NUM_SOLVER_RESULTS = 3,
        NUM_SOLVER_ELEM_TEMPS = 3,
    };
};

struct NpStableAngular3D {
};

struct Pulley1D {
    enum {
        SIZE = 0x40,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct Angular1D {
};

struct AngularLimits1D {
    enum {
        SIZE = 0x30,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct AngularFriction1D {
    enum {
        SIZE = 0x30,
        NUM_SOLVER_RESULTS = 2,
        NUM_SOLVER_ELEM_TEMPS = 2,
    };
};

struct AngularMotor1D {
    enum {
        SIZE = 0x40,
        NUM_SOLVER_RESULTS = 2,
        NUM_SOLVER_ELEM_TEMPS = 2,
    };
};

struct SingleContact {
};

struct PairContact {
};

struct WheelFriction {
    enum {
        SIZE = 0x70,
        NUM_SOLVER_RESULTS = 0,
        NUM_SOLVER_ELEM_TEMPS = 2,
    };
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
    enum {
        SIZE = 0x30,
        NUM_SOLVER_RESULTS = 1,
        NUM_SOLVER_ELEM_TEMPS = 1,
    };
};

struct NpStableStiffSpring {
};

struct DeformableLinear3D {
    enum {
        SIZE = 0x80,
        NUM_SOLVER_RESULTS = 3,
        NUM_SOLVER_ELEM_TEMPS = 3,
    };
};

struct NpDeformableLinear3D {
};

struct DeformableAngular3D {
    enum {
        SIZE = 0x80,
        NUM_SOLVER_RESULTS = 3,
        NUM_SOLVER_ELEM_TEMPS = 3,
    };
};

struct NpDeformableAngular3D {
};

}  // namespace hkpJacobianSchemaInfo

struct hkpConstraintInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintInfo);
    template <class T>
    void addMultiple(int);
    void clear() {
        m_maxSizeOfSchema = 0;
        m_sizeOfSchemas = 0;
        m_numSolverResults = 0;
        m_numSolverElemTemps = 0;
    }
    void addHeader() { m_sizeOfSchemas += 0x20; }
    void add(const hkpConstraintInfo &);
    void add(int schemaSize, int numSolverResults, int numSolverElemTemps) {
        m_sizeOfSchemas += schemaSize;
        m_numSolverResults += numSolverResults;
        m_numSolverElemTemps += numSolverElemTemps;
    }
    template <class T>
    void add() {
        add(T::SIZE, T::NUM_SOLVER_RESULTS, T::NUM_SOLVER_ELEM_TEMPS);
    }
    void sub(const hkpConstraintInfo &);
    void merge(const hkpConstraintInfo &);
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};
