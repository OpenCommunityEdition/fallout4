#pragma once

class hkMatrix4f;
class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;

template <class T>
struct hkQuaternionUtilImpl {
    static void _computeShortestRotation(const hkVector4f &, const hkVector4f &, hkQuaternionf &);
    static void _computeShortestRotationDamped(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkQuaternionf &);
    static void _computePostMultiplyOperator(const hkQuaternionf &, hkMatrix4f &);
    static void _computePreMultiplyOperator(const hkQuaternionf &q, hkMatrix4f &opOut);
    static void _computeInversePostMultiplyOperator(const hkQuaternionf &, hkMatrix4f &);
    static void _computeInversePreMultiplyOperator(const hkQuaternionf &, hkMatrix4f &);
    static void _computeTransposeMul(const hkMatrix4f &, const hkQuaternionf &, hkQuaternionf &);
    static void _computeLog(const hkQuaternionf &, hkVector4f &);
    static void _computeExp(const hkVector4f &, hkQuaternionf &);
    static void _computeExp_Approximate(const hkVector4f &, hkQuaternionf &);
    static void _computeNlerp(const hkQuaternionf &q0, const hkQuaternionf &q1, const hkSimdFloat32 &t, hkQuaternionf &qOut);
    static unsigned int _computeClampedRotation(const hkQuaternionf &, const hkSimdFloat32 &, hkQuaternionf &);
    static const hkSimdFloat32 _computeMaximumAllowedVelocity(const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, const hkSimdFloat32 &);
    static void _increment(const hkQuaternionf &, const hkVector4f &, hkQuaternionf &);
    static const hkSimdFloat32 _computeCosRotationAngle(const hkQuaternionf &);
};
