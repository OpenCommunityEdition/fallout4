#pragma once

class hkIntSpaceUtil;
class hknpBodyQuality;
class hknpSimulationThreadContext;
class hkSimdFloat32;
class hkVector4f;
class hknpBody;
class hknpMotion;
class hknpShape;
class hknpSolverSumVelocity;
struct hknpSolverInfo;

class hknpInternalMotionUtil {
public:
    template <int N>
    static void _updateBodies(const hknpSimulationThreadContext *, const int *, hknpBody *__restrict *const, const hknpShape *__restrict *const, const hknpMotion *__restrict *const, const hknpBodyQuality *__restrict *const, const hknpSolverInfo &, const hkIntSpaceUtil &);
    template <int N>
    static void _clearBodyTempFlags(hknpBody *__restrict *const, const hknpShape *__restrict *const);
    static void _integrateMotionTransform(const hkVector4f &linVel, const hkVector4f &angVelLocal, const hkSimdFloat32 &deltaTime, hkVector4f *massCenterOut, hknpMotion *motionsInOut);
    static void integrateBodyAndMotionfterSolverAfterSubStep(hknpBody *body, const hknpShape *shape, hknpMotion *motion, const hknpSolverInfo *solverInfo, const hkSimdFloat32 &sumVelFactor, const hknpSolverSumVelocity *solverSumVel);
};
