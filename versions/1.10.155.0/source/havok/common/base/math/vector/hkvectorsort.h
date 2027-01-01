#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"

struct hkVectorSort {
    template <int DECREASING> static hkVector4fComparison vectorCompareT(const hkVector4f &a, const hkVector4f &b);
    // Sorts the keys, and the values with them.
    template <int DECREASING, class KEY, class VALUE> static void sort(const KEY &keysIn, const VALUE &valuesIn, KEY *__restrict keysOut, VALUE *__restrict valuesOut);
};

#include "havok/common/base/math/vector/hkvectorsort.inl"
