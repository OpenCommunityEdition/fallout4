#pragma once
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"

class hkQsTransformf;

class hkaAdditiveAnimationUtility {
public:
    struct Input {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_numberOfTransformTracks;  // 0x0
        int m_numberOfPoses;  // 0x4
        const hkQsTransformf * m_baseData;  // 0x8
        const hkQsTransformf * m_originalData;  // 0x10
    };
    struct ReferencePoseInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_numberOfTransformTracks;  // 0x0
        int m_numberOfPoses;  // 0x4
        const hkQsTransformf * m_originalData;  // 0x8
        hkQsTransformf * m_referencePose;  // 0x10
        int m_numReferencePose;  // 0x18
        short * m_transformTrackToBoneIndices;  // 0x20
        int m_numTransformTrackToBoneIndices;  // 0x28
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void createAdditiveFromPose(const hkaAdditiveAnimationUtility::Input &, hkQsTransformf *);
    static void createAdditiveFromAnimation(const hkaAdditiveAnimationUtility::Input &, hkQsTransformf *);
    static void createAdditiveFromReferencePose(const hkaAdditiveAnimationUtility::ReferencePoseInput &, hkQsTransformf *);
    static void computeDefaultAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &);
    static void applyAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, hkaAnimationBinding::BlendHint, hkQsTransformf &);
};
