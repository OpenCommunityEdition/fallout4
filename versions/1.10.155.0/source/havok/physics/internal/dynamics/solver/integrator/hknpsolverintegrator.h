#pragma once
#include "havok/common/base/math/header/hkmathheadermxclasses.h"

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
    template <int N>
    static void _integrateMotions(const hknpSolverStep &, hknpSolverVelocity *__restrict, hknpSolverSumVelocity *__restrict, hknpMotion *__restrict, hknpDeactivationState *__restrict, const int *__restrict, const hknpMotionProperties *__restrict, hknpSolverStepInfo *__restrict, const hknpSimulationThreadContext &, hknpSpaceSplitterData *__restrict, unsigned int *const);
    template <int N>
    static void _fixupNansAndClipVelocities(const hknpSolverInfo &, const hknpMotionProperties *__restrict *const, hkMxVector<4> &, hkMxVector<4> &);
    template <int N>
    static void _stabilize(const hknpSolverInfo &, const hknpMotionProperties *__restrict *const, hkMxVector<4> &);
    static void subIntegrate(const hknpSimulationThreadContext &tl, const hknpSolverStep &solverStep, hknpSolverVelocity *solverVels, hknpSolverSumVelocity *sumVels, int numSolverVel, const hknpSolverInfo &solverInfo, const hknpMotionProperties *motionProperties);
    static void subIntegrateBatch(const hknpSimulationThreadContext *tl, const hknpSolverStep &solverStep, hknpSolverVelocity *solverVels, hknpSolverSumVelocity *sumVels, int numSolverVel, const hknpSolverInfo &solverInfo, const hknpMotionProperties *motionProperties);
    static void subIntegrateLastStep(const hknpSolverStep &solverStep, hknpSolverVelocity *solverVels, hknpSolverSumVelocity *sumVels, int numSolverVel, hknpMotion *motions, hknpDeactivationState *deactivationState, const hknpMotionProperties *motionProperties, hknpSolverStepInfo *solverStepInfo, const hknpSimulationThreadContext &tl, hknpSpaceSplitterData *spaceSplitterData, unsigned int *solverVelOkToDeactivateBits, int solverVelOkToDeactivateBitOffset, int bitCapacity);
    static void integrateMotions(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, hknpMotion *, hknpDeactivationState *, const int *, const hknpMotionProperties *, hknpSolverStepInfo *, const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned int *);
};
