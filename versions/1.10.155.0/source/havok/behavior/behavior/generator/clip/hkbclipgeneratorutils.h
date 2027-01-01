#pragma once
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"

class hkQsTransformf;
class hkaDefaultAnimationControlMapperData;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbClipGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbClipGeneratorUtils {
public:
    static void convertTrackPoseToBonePose(int, hkQsTransformf *, hkbGeneratorOutput &, const hkArray<short, hkContainerHeapAllocator> &, const short *, const short, const hkaDefaultAnimationControlMapperData *, const hkQsTransformf *, bool, const hkaSkeleton *, const hkaMirroredSkeleton *, const hkbGeneratorPartitionInfo &, bool);
    static void generateWeightedFloatSlots(int, float *, int, const hkaAnimationBinding &, float, float *);
    static void blendInFloatSlots(int, float *, int, const hkaAnimationBinding &, float, float *);
    static void initializeFloatSlots(hkbGeneratorOutput &, int, const float *, int &, float *&);
    static void generateInternal(const hkbClipGenerator &, const hkaAnimationBinding &, float, const hkQsTransformf &, const hkaMirroredSkeleton *, float, const hkaSkeleton *, int, int, hkaAnimationBinding::BlendHint, hkbGeneratorOutput &);
    static void decompressAnimation(const hkbClipGenerator &, int, float, const hkQsTransformf *, const float *, int, int, hkQsTransformf *, float *);
    static void applyUserPartitions(const hkbClipGenerator &, const hkaSkeleton *, hkbGeneratorOutput &);
};
