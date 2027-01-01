#pragma once
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaSkeleton;
struct hkInternalClassMember;

class hkaReferencePoseAnimation : public hkaAnimation {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaReferencePoseAnimation);
    static const hkClass & staticClass();
    hkaReferencePoseAnimation(hkFinishLoadedObjectFlag flag) : hkaAnimation(flag), m_skeleton(flag) {}
    hkaReferencePoseAnimation(const hkaSkeleton &, int, int);
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const { return 1; }
    virtual int getSizeInBytes() const { return 64; }
    virtual bool requiresSkeleton() const { return true; }
    virtual const hkaSkeleton * getSkeleton() const { return m_skeleton; }
    virtual void setSkeleton(const hkaSkeleton *apHkaSkeleton) { m_skeleton = apHkaSkeleton; }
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
