#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaAnimationBinding;
struct hkContainerHeapAllocator;

class hkaPoseMatchingUtility {
public:
    struct CandidatePoseInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkQuaternionf m_reference;  // 0x0
        const hkaAnimationBinding * m_binding;  // 0x10
        float m_time;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
