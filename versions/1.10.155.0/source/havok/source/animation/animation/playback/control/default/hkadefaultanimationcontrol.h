#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkQsTransformf;
class hkaAnimationBinding;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaSkeletonMapper;
struct hkContainerHeapAllocator;

class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    enum EaseStatus {
        EASING_IN,
        EASED_IN,
        EASING_OUT,
        EASED_OUT,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaDefaultAnimationControl(const hkaDefaultAnimationControl &);
    hkaDefaultAnimationControl(const hkaAnimationBinding *, hkBool, int);
    virtual ~hkaDefaultAnimationControl();
    virtual void update(float);
    virtual void getFutureTime(float, float &, int &) const;
    float getMasterWeight() const;
    void setMasterWeight(float);
    float getPlaybackSpeed() const;
    void setPlaybackSpeed(float);
    unsigned int getOverflowCount() const;
    void setOverflowCount(unsigned int);
    unsigned int getUnderflowCount() const;
    void setUnderflowCount(unsigned int);
    void setEaseInCurve(float, float, float, float);
    void setEaseOutCurve(float, float, float, float);
    float easeIn(float);
    float easeOut(float);
    float ease(float, hkBool);
    hkaDefaultAnimationControl::EaseStatus getEaseStatus() const;
    void addDefaultControlListener(hkaDefaultAnimationControlListener *);
    void removeDefaultControlListener(hkaDefaultAnimationControlListener *);
    void setCropStartAmountLocalTime(float);
    void setCropEndAmountLocalTime(float);
    float getCropStartAmountLocalTime();
    float getCropEndAmountLocalTime();
    virtual const hkaSkeletonMapper * getSkeletonMapper() const;
    void setSkeletonMapper(const hkaSkeletonMapper *);
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short * getTransformTrackToBoneIndices() const;
    virtual void sampleTracks(hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, hkQsTransformf &) const;
protected:
    float m_masterWeight;  // 0x58
    float m_playbackSpeed;  // 0x5c
    unsigned int m_overflowCount;  // 0x60
    unsigned int m_underflowCount;  // 0x64
    int m_maxCycles;  // 0x68
    hkVector4f m_easeInCurve;  // 0x70
    hkVector4f m_easeOutCurve;  // 0x80
    float m_easeInvDuration;  // 0x90
    float m_easeT;  // 0x94
    hkaDefaultAnimationControl::EaseStatus m_easeStatus;  // 0x98
    float m_cropStartAmountLocalTime;  // 0x9c
    float m_cropEndAmountLocalTime;  // 0xa0
    hkArray<hkaDefaultAnimationControlListener *, hkContainerHeapAllocator> m_defaultListeners;  // 0xa8
    hkaDefaultAnimationControlMapperData * m_mapper;  // 0xb8
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper *, const hkaAnimationBinding *);
    virtual ~hkaDefaultAnimationControlMapperData();
    const hkaSkeletonMapper * m_mapper;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_srcBoneToTrackIndices;  // 0x18
    hkArray<short, hkContainerHeapAllocator> m_dstBoneToTrackIndices;  // 0x28
    hkArray<short, hkContainerHeapAllocator> m_dstTrackToBoneIndices;  // 0x38
};
