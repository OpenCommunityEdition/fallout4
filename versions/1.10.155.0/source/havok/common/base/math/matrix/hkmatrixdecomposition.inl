#pragma once

template <class T>
__forceinline void hkMatrixDecompositionImpl<T>::decompose4x4ColTransform(const T *a, Decomposition &decomposition) {
    hkMatrix4f m;
    m.set4x4ColumnMajor(a);
    decomposeMatrix(m, decomposition);
}
