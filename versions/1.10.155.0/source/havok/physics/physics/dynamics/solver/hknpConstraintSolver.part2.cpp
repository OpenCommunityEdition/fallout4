#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764bc0
// hknpSolverStep::init   hknpconstraintsolver.cpp:16
namespace f4m_141764bd0 {
struct hknpSolverStep
{
    // Flag values; the names are guesses from how init sets them.
    enum
    {
        FIRST_STEP = 1,
        LAST_STEP = 2
    };

    void init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep);

    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

// src: PC_PDB_2019 0x141764bd0
void hknpSolverStep::init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep)
{
    hkSimdFloat32 step;
    step.setFromInt32(iStep);
    m_currentStep = iStep;
    m_intregratePositionFactor = solverInfo.m_integrateVelocityFactor.getComponent<0>() * step + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    m_flags = 0;
    m_flags |= (iStep == 0 && iMicroStep == 0) ? FIRST_STEP : 0;
    m_flags |= (iStep == solverInfo.m_numSteps - 1 && iMicroStep == solverInfo.m_numMicroSteps - 1) ? LAST_STEP : 0;
}
}   // namespace f4m_141764bd0

// @f4 0x141764c40
// hknpConstraintSolver::allocateTemps   hknpconstraintsolver.cpp:28
namespace f4m_141764c50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsUint8Writer;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpConstraintSolver_allocateTemps(hknpConstraintSolver* object, hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    uint8_t value = jacRange->unknown020;
    hknpCsJacRange* next = jacRange;
    do
    {
        next = next->unknown010;
    } while (next != NULL && next->unknown020 == value);
    return next;
}
}   // namespace f4m_141764c50

// @f4 0x141764c60
// hknpConstraintSolver::solveJacobians   hknpconstraintsolver.cpp:39
namespace f4m_141764c70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpSimulationThreadContext;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpSolverVelocity;
struct hknpIdxRange;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    const hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    uint8_t unknown000[0x10];
};

const hknpCsJacRange* hknpConstraintSolver_solveJacobians(hknpConstraintSolver* object, const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange, hknpSolverVelocity* solverVelA, hknpSolverVelocity* solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    uint8_t type = jacRange->unknown020;
    const hknpCsJacRange* current = jacRange;
    do
    {
        current = current->unknown010;
    } while (current != nullptr && current->unknown020 == type);
    return current;
}
}   // namespace f4m_141764c70
