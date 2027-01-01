#pragma once

class hkSimdFloat32;
class hkVector4f;
class hknpBody;
class hknpMotion;
class hknpShape;
class hknpSolverSumVelocity;
struct hknpSolverInfo;

class hknpInternalMotionUtil {
public:
    static void _integrateMotionTransform(const hkVector4f & linVel, const hkVector4f & angVelLocal, const hkSimdFloat32 & deltaTime, hkVector4f * massCenterOut, hknpMotion * motionsInOut);
    static void integrateBodyAndMotionfterSolverAfterSubStep(hknpBody * body, const hknpShape * shape, hknpMotion * motion, const hknpSolverInfo * solverInfo, const hkSimdFloat32 & sumVelFactor, const hknpSolverSumVelocity * solverSumVel);
};
