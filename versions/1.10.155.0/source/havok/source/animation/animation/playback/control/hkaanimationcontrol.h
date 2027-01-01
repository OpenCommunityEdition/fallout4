#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkQsTransformf;
class hkaAnimationControlListener;
class hkaSkeletonMapper;
struct hkContainerHeapAllocator;

class hkaAnimationControl : public hkReferencedObject {
public:
    virtual void update(float) = 0;
    virtual void getFutureTime(float, float &, int &) const = 0;
    virtual void sampleTracks(hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, hkQsTransformf &) const;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short * getTransformTrackToBoneIndices() const;
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short * getFloatTrackToFloatSlotIndices() const;
    virtual int getNumPartitionIndices() const;
    virtual const short * getPartitionIndices() const;
    virtual const hkaSkeletonMapper * getSkeletonMapper() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaAnimationControl(const hkaAnimationBinding *);
    virtual ~hkaAnimationControl();
    float getLocalTime() const;
    void setLocalTime(float lTime);
    float getWeight() const;
    unsigned char getTransformTrackWeight(unsigned int) const;
    unsigned char getFloatTrackWeight(unsigned int) const;
    void setTransformTrackWeight(unsigned int, unsigned char);
    void setFloatTrackWeight(unsigned int, unsigned char);
    float getMotionTrackWeight() const;
    void setMotionTrackWeight(float);
    const hkArray<unsigned char, hkContainerHeapAllocator> & getTransformTracksWeights() const;
    const hkArray<unsigned char, hkContainerHeapAllocator> & getFloatTracksWeights() const;
    const hkaAnimationBinding * getAnimationBinding() const;
    hkaAnimationBinding::BlendHint getBlendHint() const;
    void setAnimationBinding(const hkaAnimationBinding *);
    void addAnimationControlListener(hkaAnimationControlListener *);
    void removeAnimationControlListener(hkaAnimationControlListener *);
    bool hasExtractedMotion() const;
protected:
    void getExtractedMotionDeltaReferenceFrameInternal(float, hkQsTransformf &, float, float) const;
    void initWeights();
    float m_localTime;  // 0x10
    float m_weight;  // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights;  // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;  // 0x28
    hkRefPtr<const hkaAnimationBinding> m_binding;  // 0x38
    hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator> m_listeners;  // 0x40
    float m_motionTrackWeight;  // 0x50
};
