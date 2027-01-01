#pragma once

class hkMatrix3f;
class hkMatrix4f;
class hkQTransformf;
class hkQsTransformf;
class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkVector4fComparison;
template <class T> class hkSymmetricMatrix3Impl;

template <class T>
struct hkRealTypes {
    typedef hkVector4f Vector;
    typedef const hkVector4f &VectorParameter;
    typedef hkQuaternionf Quaternion;
    typedef const hkQuaternionf &QuaternionParameter;
    typedef hkSimdFloat32 Scalar;
    typedef const hkSimdFloat32 &ScalarParameter;
    typedef hkVector4fComparison Comparison;
    typedef const hkVector4fComparison &ComparisonParameter;
    typedef T Pod;
    typedef hkMatrix3f Matrix3;
    typedef hkSymmetricMatrix3Impl<T> SymmetricMatrix3;
    typedef hkMatrix4f Matrix4;
    typedef hkRotationf Rotation;
    typedef hkTransformf Transform;
    typedef hkQTransformf QTransform;
    typedef hkQsTransformf QsTransform;
};
