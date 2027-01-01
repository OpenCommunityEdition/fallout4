#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
class hkaInterleavedUncompressedAnimation;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
    enum LosslessTrackType {
        TRACK_TYPE_CLEAR,
        TRACK_TYPE_STATIC,
        TRACK_TYPE_DYNAMIC,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaLosslessCompressedAnimation);
    static const hkClass & staticClass();

    hkaLosslessCompressedAnimation(hkFinishLoadedObjectFlag flag)
        : hkaAnimation(flag), m_dynamicTranslations(flag), m_staticTranslations(flag), m_translationTypeAndOffsets(flag),
          m_dynamicRotations(flag), m_staticRotations(flag), m_rotationTypeAndOffsets(flag), m_dynamicScales(flag), m_staticScales(flag),
          m_scaleTypeAndOffsets(flag), m_floats(flag) {}

    hkaLosslessCompressedAnimation(const hkaInterleavedUncompressedAnimation &, float, float, float);
    hkaLosslessCompressedAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
private:
    void getFrameTransform(int, int, hkQsTransformf &) const;
    hkaLosslessCompressedAnimation::LosslessTrackType compare(const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &, float);
    hkaLosslessCompressedAnimation::LosslessTrackType compare(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, float);
public:
    static const hkInternalClassMember Members[0];
    static const unsigned __int64 s_shift;
    static const unsigned __int64 s_typeShift;
    static const unsigned __int64 s_offsetMask;
    static const unsigned __int64 s_typeMask;
    hkArray<float, hkContainerHeapAllocator> m_dynamicTranslations;  // 0x38
    hkArray<float, hkContainerHeapAllocator> m_staticTranslations;  // 0x48
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_translationTypeAndOffsets;  // 0x58
    hkArray<hkQuaternionf, hkContainerHeapAllocator> m_dynamicRotations;  // 0x68
    hkArray<hkQuaternionf, hkContainerHeapAllocator> m_staticRotations;  // 0x78
    hkArray<unsigned short, hkContainerHeapAllocator> m_rotationTypeAndOffsets;  // 0x88
    hkArray<float, hkContainerHeapAllocator> m_dynamicScales;  // 0x98
    hkArray<float, hkContainerHeapAllocator> m_staticScales;  // 0xa8
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_scaleTypeAndOffsets;  // 0xb8
    hkArray<float, hkContainerHeapAllocator> m_floats;  // 0xc8
    int m_numFrames;  // 0xd8
};
