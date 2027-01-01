#pragma once
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

class hknpCdPairWriter;
class hknpCsAtomJacRange;
class hknpCsAtomJacWriter;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hknpIdxRange;
struct hknpSolverInfo;
struct hknpSolverStep;
namespace hkBlockStreamBase { class Range; }

class hknpConstraintAtomSolver : public hknpConstraintSolver {
public:
    void setupConstraints(hknpSimulationThreadContext * tl, hknpCsAtomJacWriter & schemaWriter, hknpCsUint8Writer & solverTempsWriter, hknpCdPairWriter * activePairWriter);
    virtual const hknpCsJacRange * solveJacobians(const hknpSimulationThreadContext & tl, const hknpSolverStepInfo & stepInfo, const hknpSolverStep & solverStep, const hknpCsJacRange * jacRange, hknpSolverVelocity * solverVelA, hknpSolverVelocity * solverVelB, const hknpIdxRange & motionEntryA, const hknpIdxRange & motionEntryB);
protected:
    static void solveJacobiansImpl(const hknpSimulationThreadContext * tl, const hknpSolverInfo & npInfo, const hknpSolverStep & solverStepIn, const hknpCsAtomJacRange * jacobians, const hkBlockStreamBase::Range * tempsRange, const hknpSolverSumVelocity * solverSumVelAStream, hknpSolverVelocity * solverVelAStream, const hknpSolverSumVelocity * solverSumVelBStream, hknpSolverVelocity * solverVelBStream);
    static void exportImpl(const hknpSimulationThreadContext * tl, const hknpSolverInfo & npInfo, const hknpCsAtomJacRange & jacobians, const hkBlockStreamBase::Range & tempsRange, const hknpSolverSumVelocity * solverSumVelAStream, hknpSolverVelocity * solverVelAStream, const hknpSolverSumVelocity * solverSumVelBStream, hknpSolverVelocity * solverVelBStream);
};
