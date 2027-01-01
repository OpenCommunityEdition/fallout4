#pragma once

template <class T> class hkSymmetricMatrix3Impl;

template <class T>
struct hkRealTypes {
    // TODO typedef DEPENDENT Vector
    // TODO typedef const DEPENDENT & VectorParameter
    // TODO typedef DEPENDENT Quaternion
    // TODO typedef const DEPENDENT & QuaternionParameter
    // TODO typedef DEPENDENT Scalar
    // TODO typedef const DEPENDENT & ScalarParameter
    // TODO typedef DEPENDENT Comparison
    // TODO typedef const DEPENDENT & ComparisonParameter
    typedef T Pod;
    // TODO typedef DEPENDENT Matrix3
    typedef hkSymmetricMatrix3Impl<T> SymmetricMatrix3;
    // TODO typedef DEPENDENT Matrix4
    // TODO typedef DEPENDENT Rotation
    // TODO typedef DEPENDENT Transform
    // TODO typedef DEPENDENT QTransform
    // TODO typedef DEPENDENT QsTransform
};
