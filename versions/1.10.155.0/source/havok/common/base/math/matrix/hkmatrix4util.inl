#pragma once

namespace __hkMatrix4UtilAlgo {

hkResult invert(hkMatrix4d &m, const hkSimdDouble64 &epsilon);
hkResult invert(hkMatrix4f &m, const hkSimdFloat32 &epsilon);
hkResult setInverse(const hkMatrix4d &m, hkMatrix4d &out, const hkSimdDouble64 &epsilon);
hkResult setInverse(const hkMatrix4f &m, hkMatrix4f &out, const hkSimdFloat32 &epsilon);

}  // namespace __hkMatrix4UtilAlgo

template <class T>
__forceinline hkResult hkMatrix4UtilImpl<T>::invert(Matrix4 &m, const Scalar &epsilon) {
    return __hkMatrix4UtilAlgo::invert(m, epsilon);
}

template <class T>
__forceinline hkResult hkMatrix4UtilImpl<T>::setInverse(const Matrix4 &m, Matrix4 &out, const Scalar &epsilon) {
    return __hkMatrix4UtilAlgo::setInverse(m, out, epsilon);
}
