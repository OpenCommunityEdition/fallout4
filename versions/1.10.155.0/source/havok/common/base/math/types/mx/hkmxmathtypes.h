#pragma once
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template <int T>
struct hkMxVectorfStorage {
    hkVector4f v[T];
};

template <int T>
struct hkMxVectordStorage {
    hkVector4d v[T];
};

template <int T>
struct hkMxSinglefStorage {
    hkVector4f s;
};

template <int T>
struct hkMxRealfStorage {
    hkSimdFloat32 r[T];
};

template <int T>
struct hkMxRealdStorage {
    hkSimdDouble64 r[T];
};

template <int T>
struct hkMxMaskfStorage {
    hkVector4fComparison c[T];
};

template <int T>
struct hkMxMaskdStorage {
    hkVector4dComparison c[T];
};

template <int T>
struct hkMxHalf8Storage {
    // TODO h: its type differs between instantiations, such as hkHalf[8]
};
