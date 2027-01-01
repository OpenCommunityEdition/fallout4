#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaInterleavedUncompressedAnimation;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaInterleavedUncompressedAnimation);
    static const hkClass & staticClass();
    hkaInterleavedUncompressedAnimation(hkFinishLoadedObjectFlag flag) : hkaAnimation(flag), m_transforms(flag), m_floats(flag) {}
    hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation &);
    hkaInterleavedUncompressedAnimation(const hkaAnimation &);
    hkaInterleavedUncompressedAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    void transformTrack(int, const hkQsTransformf &);
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, hkQsTransformf *, unsigned int, float *, const hkaAnimation::DataChunk *, int);
    static const hkInternalClassMember Members[0];
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_transforms;  // 0x38
    hkArray<float, hkContainerHeapAllocator> m_floats;  // 0x48
};
