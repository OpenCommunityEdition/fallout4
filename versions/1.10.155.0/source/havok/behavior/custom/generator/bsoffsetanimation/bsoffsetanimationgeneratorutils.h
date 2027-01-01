#pragma once

class BSOffsetAnimationGenerator;
class hkQsTransformf;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class BSOffsetAnimationGeneratorUtils {
public:
    static void generateInternal(const BSOffsetAnimationGenerator &, const hkArray<hkQsTransformf, hkContainerHeapAllocator> &, const hkArray<short, hkContainerHeapAllocator> &, const hkbGeneratorOutput **, hkbGeneratorOutput &);
};
