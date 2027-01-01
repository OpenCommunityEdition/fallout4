#pragma once

template <int DECREASING>
__forceinline hkVector4fComparison hkVectorSort::vectorCompareT(const hkVector4f &a, const hkVector4f &b) {
    return DECREASING ? a.less(b) : a.greater(b);
}

template <int DECREASING, class KEY, class VALUE>
__forceinline void hkVectorSort::sort(const KEY &keysIn, const VALUE &valuesIn, KEY *__restrict keysOut, VALUE *__restrict valuesOut) {
    KEY left;
    KEY right;
    hkVector4fComparison swap;
    KEY keys0;
    VALUE values0;
    KEY keys1;
    VALUE values1;
    KEY keys2;
    VALUE values2;

    // 0 with 1 and 2 with 3, 0 with 2 and 1 with 3, then 1 with 2
    left.setPermutation<hkVectorPermutation::XXZZ>(keysIn);
    right.setPermutation<hkVectorPermutation::YYWW>(keysIn);
    swap = vectorCompareT<DECREASING>(left, right);
    keys0.setPermutation<hkVectorPermutation::YXWZ>(keysIn);
    keys0.setSelect(swap, keys0, keysIn);
    values0.setPermutation<hkVectorPermutation::YXWZ>(valuesIn);
    values0.setSelect(swap, values0, valuesIn);
    left.setPermutation<hkVectorPermutation::XYXY>(keys0);
    right.setPermutation<hkVectorPermutation::ZWZW>(keys0);
    swap = vectorCompareT<DECREASING>(left, right);
    keys1.setPermutation<hkVectorPermutation::ZWXY>(keys0);
    keys1.setSelect(swap, keys1, keys0);
    values1.setPermutation<hkVectorPermutation::ZWXY>(values0);
    values1.setSelect(swap, values1, values0);
    left.setPermutation<hkVectorPermutation::XYYW>(keys1);
    right.setPermutation<hkVectorPermutation::XZZW>(keys1);
    swap = vectorCompareT<DECREASING>(left, right);
    keys2.setPermutation<hkVectorPermutation::XZYW>(keys1);
    keys2.setSelect(swap, keys2, keys1);
    values2.setPermutation<hkVectorPermutation::XZYW>(values1);
    values2.setSelect(swap, values2, values1);
    *keysOut = keys2;
    *valuesOut = values2;
}
