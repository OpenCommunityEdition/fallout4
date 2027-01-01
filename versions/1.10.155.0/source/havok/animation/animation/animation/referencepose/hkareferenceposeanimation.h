#pragma once
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaSkeleton;
struct hkInternalClassMember;

class hkaReferencePoseAnimation : public hkaAnimation {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaReferencePoseAnimation(hkFinishLoadedObjectFlag);
    hkaReferencePoseAnimation(const hkaSkeleton &, int, int);
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    virtual int getSizeInBytes() const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
    int getNumBones() const;
    int getNumFloatSlots() const;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    static void samplePartialWithDataChunks(int, int, const hkQsTransformf *, const float *, const hkaAnimation::DataChunk *, int, hkQsTransformf *, float *);
    static const hkInternalClassMember Members[0];
private:
    hkRefPtr<const hkaSkeleton> m_skeleton;  // 0x38
};
