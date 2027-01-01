#pragma once
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hkbasetypes.h"

template <int N>
struct hkMxVectorfStorage {
    hkVector4f v[N];
};

template <int N>
struct hkMxVectordStorage {
    hkVector4d v[N];
};

template <int N>
struct hkMxSinglefStorage {
    hkVector4f s;
};

template <int N>
struct hkMxRealfStorage {
    hkSimdFloat32 r[N];
};

template <int N>
struct hkMxRealdStorage {
    hkSimdDouble64 r[N];
};

template <int N>
struct hkMxMaskfStorage {
    hkVector4fComparison c[N];
};

template <int N>
struct hkMxMaskdStorage {
    hkVector4dComparison c[N];
};

template <int N>
struct hkMxHalf8Storage {
    hkHalf h[8];
};
