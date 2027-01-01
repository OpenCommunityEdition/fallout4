#pragma once

class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;

template <class T>
struct hkQuaternionUtilImpl {
    // TODO _computeShortestRotation: DEPENDENT _computeShortestRotation(const hkVector4f &, const hkVector4f &, hkQuaternionf &)
    // TODO _computeShortestRotationDamped: DEPENDENT _computeShortestRotationDamped(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkQuaternionf &)
    // TODO _computePostMultiplyOperator: DEPENDENT _computePostMultiplyOperator(const hkQuaternionf &, hkMatrix4f &)
    // TODO _computePreMultiplyOperator: DEPENDENT _computePreMultiplyOperator(const hkQuaternionf &, hkMatrix4f &)
    // TODO _computeInversePostMultiplyOperator: DEPENDENT _computeInversePostMultiplyOperator(const hkQuaternionf &, hkMatrix4f &)
    // TODO _computeInversePreMultiplyOperator: DEPENDENT _computeInversePreMultiplyOperator(const hkQuaternionf &, hkMatrix4f &)
    // TODO _computeTransposeMul: DEPENDENT _computeTransposeMul(const hkMatrix4f &, const hkQuaternionf &, hkQuaternionf &)
    // TODO _computeLog: DEPENDENT _computeLog(const hkQuaternionf &, hkVector4f &)
    // TODO _computeExp: DEPENDENT _computeExp(const hkVector4f &, hkQuaternionf &)
    // TODO _computeExp_Approximate: DEPENDENT _computeExp_Approximate(const hkVector4f &, hkQuaternionf &)
    // TODO _computeNlerp: DEPENDENT _computeNlerp(const hkQuaternionf &, const hkQuaternionf &, const hkSimdFloat32 &, hkQuaternionf &)
    // TODO _computeClampedRotation: DEPENDENT _computeClampedRotation(const hkQuaternionf &, const hkSimdFloat32 &, hkQuaternionf &)
    static const hkSimdFloat32 _computeMaximumAllowedVelocity(const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, const hkSimdFloat32 &);
    // TODO _increment: DEPENDENT _increment(const hkQuaternionf &, const hkVector4f &, hkQuaternionf &)
    static const hkSimdFloat32 _computeCosRotationAngle(const hkQuaternionf &);
};
