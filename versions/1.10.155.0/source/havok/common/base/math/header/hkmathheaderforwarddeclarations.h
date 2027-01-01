#pragma once

class hkMatrix3d;
class hkMatrix3f;
class hkMatrix4d;
class hkMatrix4f;
class hkQTransformd;
class hkQTransformf;
class hkQsTransformd;
class hkQsTransformf;
class hkQuaterniond;
class hkQuaternionf;
class hkRotationd;
class hkRotationf;
class hkSimdDouble64;
class hkSimdFloat32;
class hkTransformd;
class hkTransformf;
class hkVector4d;
class hkVector4dComparison;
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

template <>
struct hkRealTypes<double> {
    typedef hkVector4d Vector;
    typedef const hkVector4d &VectorParameter;
    typedef hkQuaterniond Quaternion;
    typedef const hkQuaterniond &QuaternionParameter;
    typedef hkSimdDouble64 Scalar;
    typedef const hkSimdDouble64 &ScalarParameter;
    typedef hkVector4dComparison Comparison;
    typedef const hkVector4dComparison &ComparisonParameter;
    typedef double Pod;
    typedef hkMatrix3d Matrix3;
    typedef hkSymmetricMatrix3Impl<double> SymmetricMatrix3;
    typedef hkMatrix4d Matrix4;
    typedef hkRotationd Rotation;
    typedef hkTransformd Transform;
    typedef hkQTransformd QTransform;
    typedef hkQsTransformd QsTransform;
};
