#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaInterleavedUncompressedAnimation(hkFinishLoadedObjectFlag);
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
