#pragma once

class hknpMotion;
class hknpMotionProperties;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hknpDeactivationState;
struct hknpSolverInfo;
struct hknpSolverStep;
struct hknpSpaceSplitterData;

class hknpSolverIntegrator {
public:
    static void subIntegrate(const hknpSimulationThreadContext & tl, const hknpSolverStep & solverStep, hknpSolverVelocity * solverVels, hknpSolverSumVelocity * sumVels, int numSolverVel, const hknpSolverInfo & solverInfo, const hknpMotionProperties * motionProperties);
    static void subIntegrateBatch(const hknpSimulationThreadContext * tl, const hknpSolverStep & solverStep, hknpSolverVelocity * solverVels, hknpSolverSumVelocity * sumVels, int numSolverVel, const hknpSolverInfo & solverInfo, const hknpMotionProperties * motionProperties);
    static void subIntegrateLastStep(const hknpSolverStep & solverStep, hknpSolverVelocity * solverVels, hknpSolverSumVelocity * sumVels, int numSolverVel, hknpMotion * motions, hknpDeactivationState * deactivationState, const hknpMotionProperties * motionProperties, hknpSolverStepInfo * solverStepInfo, const hknpSimulationThreadContext & tl, hknpSpaceSplitterData * spaceSplitterData, unsigned int * solverVelOkToDeactivateBits, int solverVelOkToDeactivateBitOffset, int bitCapacity);
    static void integrateMotions(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, hknpMotion *, hknpDeactivationState *, const int *, const hknpMotionProperties *, hknpSolverStepInfo *, const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned int *);
};
