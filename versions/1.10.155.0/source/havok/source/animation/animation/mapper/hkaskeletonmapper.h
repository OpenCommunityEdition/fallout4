#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaPose;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkaSkeletonMapper : public hkReferencedObject {
public:
    enum ConstraintSource {
        NO_CONSTRAINTS,
        REFERENCE_POSE,
        CURRENT_POSE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaSkeletonMapper(hkFinishLoadedObjectFlag);
    hkaSkeletonMapper(const hkaSkeletonMapperData &);
    virtual ~hkaSkeletonMapper();
    void mapPose(const hkaPose &, hkaPose &, hkaSkeletonMapper::ConstraintSource) const;
    void mapPose(const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf *, hkaSkeletonMapper::ConstraintSource) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, const short *, const short *, const hkArray<short, hkContainerHeapAllocator> &, hkaAnimationBinding::BlendHint, bool, const float *, float *) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, const hkArray<short, hkContainerHeapAllocator> &, hkaAnimationBinding::BlendHint, bool, const float *, float *) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, const short *, const short *, hkaAnimationBinding::BlendHint, const float *, float *) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, hkaAnimationBinding::BlendHint) const;
    void mapExtractedMotion(const hkQsTransformf &, hkQsTransformf &) const;
    void initializeBindingMaps(const hkaAnimationBinding *, hkArray<short, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &) const;
    static void combinedPoseFromAdditivePoseAndReferencePose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, hkaAnimationBinding::BlendHint, hkQsTransformf *);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, hkaAnimationBinding::BlendHint, hkQsTransformf *);
    static void combineSparsePoseWithFullPose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, hkaAnimationBinding::BlendHint, hkQsTransformf *);
    static void checkMapping(const hkaSkeletonMapperData &);
    static void checkMappingLocalSpace(const hkaSkeletonMapperData &);
    static bool checkTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf &);
private:
    static void mapPoseLocalSpaceInternal(const hkaSkeletonMapperData &, const hkQsTransformf *, hkQsTransformf *, const short *, const short *, const hkArray<short, hkContainerHeapAllocator> &, hkaAnimationBinding::BlendHint, bool, const float *, float *);
    static void setMulWithScaling(hkaSkeletonMapperData::MappingType, hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &);
public:
    static const hkInternalClassMember Members[0];
    hkaSkeletonMapperData m_mapping;  // 0x10
};
