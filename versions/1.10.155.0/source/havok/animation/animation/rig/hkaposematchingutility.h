#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaAnimationBinding;
struct hkContainerHeapAllocator;

class hkaPoseMatchingUtility {
public:
    struct CandidatePoseInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CandidatePoseInfo);
        hkQuaternionf m_reference;  // 0x0
        const hkaAnimationBinding * m_binding;  // 0x10
        float m_time;  // 0x18
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaPoseMatchingUtility);
    hkaPoseMatchingUtility(short, short, short, const hkVector4f &);
    int findBestCandidatePoseIndex(const hkQsTransformf *, float &) const;
    int addCandidatePose(const hkQsTransformf *, const hkaAnimationBinding *, float);
    void computeReferenceFrame(const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf &, hkQsTransformf &) const;
private:
    void computeOrientation(const hkQsTransformf *, hkQuaternionf &) const;
public:
    hkArray<hkaPoseMatchingUtility::CandidatePoseInfo, hkContainerHeapAllocator> m_candidatePoses;  // 0x0
private:
    hkVector4f m_rotationAxis;  // 0x10
    short m_rootBoneIdx;  // 0x20
    short m_otherBoneIdx;  // 0x22
    short m_anotherBoneIdx;  // 0x24
};
