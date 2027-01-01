#pragma once

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkxSkinUtils {
public:
    static void quantizeWeights(const hkArray<float, hkContainerHeapAllocator> &, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void quantizeWeights(const float *, unsigned char *);
};
