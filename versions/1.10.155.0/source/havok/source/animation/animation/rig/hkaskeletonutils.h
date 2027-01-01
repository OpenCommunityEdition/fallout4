#pragma once

class hkAabb;
class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkaAnimation;
class hkaAnimationBinding;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkaSkeletonUtils {
public:
    static void transformLocalPoseToModelPose(int, const short *, const hkQsTransformf *, hkQsTransformf *);
    static void transformLocalBoneToModelBone(int, const short *, const hkQsTransformf *, hkQsTransformf &);
    static void transformModelPoseToLocalPose(int, const short *, const hkQsTransformf *, hkQsTransformf *);
    static void transformModelPoseToWorldPose(int, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformWorldPoseToModelPose(int, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformWorldPoseToLocalPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void blendPoses(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void blendPoses(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float *, hkQsTransformf *);
    static void blendPosesNoAlias(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void blendPosesNoAlias(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float *, hkQsTransformf *);
    static void blendPartialPoses(unsigned int, short *, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void enforceSkeletonConstraintsLocalSpace(const hkaSkeleton &, hkQsTransformf *);
    static void enforceSkeletonConstraintsModelSpace(const hkaSkeleton &, hkQsTransformf *);
    static void enforcePoseConstraintsLocalSpace(const hkaSkeleton &, const hkQsTransformf *, hkQsTransformf *);
    static void enforcePoseConstraintsModelSpace(const hkaSkeleton &, const hkQsTransformf *, hkQsTransformf *);
    static short findBoneWithName(const hkaSkeleton &, const char *, int (*)(const char *, const char *));
    static void lockTranslations(hkaSkeleton &, hkBool);
    static void unlockTranslations(hkaSkeleton &);
    static hkBool getBoneChain(const hkaSkeleton &, short, short, hkArray<short, hkContainerHeapAllocator> &);
    static hkBool getBoneChainWithinPartition(const hkaSkeleton &, short, short, hkArray<short, hkContainerHeapAllocator> &);
    static void getDescendants(const hkaSkeleton &, short, hkArray<short, hkContainerHeapAllocator> &, bool);
    static void getAncestors(const hkaSkeleton &, short, hkArray<short, hkContainerHeapAllocator> &);
    static void markDescendants(const hkaSkeleton *, int, bool *, bool);
    static void getLeaves(const hkaSkeleton &, hkArray<short, hkContainerHeapAllocator> &);
    static hkBool isBindingOk(const hkaSkeleton &, const hkaAnimationBinding &);
    static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *, int, hkVector4f &);
    static void normalizeRotations(hkQsTransformf *, int);
    static hkResult bindByName(const hkaSkeleton &, const hkaAnimation &, int (*)(const char *, const char *), hkaAnimationBinding &);
    static void calcAabb(unsigned int, const hkQsTransformf *, const short *, const hkQsTransformf &, hkAabb &);
    static hkBool hasValidPartitions(const hkaSkeleton &);
};
