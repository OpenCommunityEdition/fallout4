#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaAnimation : public hkReferencedObject {
public:
    enum AnimationType {
        HK_UNKNOWN_ANIMATION,
        HK_INTERLEAVED_ANIMATION,
        HK_MIRRORED_ANIMATION,
        HK_SPLINE_COMPRESSED_ANIMATION,
        HK_QUANTIZED_COMPRESSED_ANIMATION,
        HK_PREDICTIVE_COMPRESSED_ANIMATION,
        HK_REFERENCE_POSE_ANIMATION,
    };
    struct DataChunk {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setRaw(const unsigned char *, unsigned int);
        void * getDMAStart() const;
        int getDMASize() const;
        void setDMAStart(void *);
        const unsigned char * m_data;  // 0x0
        unsigned int m_size;  // 0x8
    };
    struct TrackAnnotation {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned short m_trackID;  // 0x0
        hkaAnnotationTrack::Annotation m_annotation;  // 0x8
    };
    virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual void getExtractedMotionReferenceFrame(float, hkQsTransformf &) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual unsigned int getNumAnnotations(float, float) const;
    virtual unsigned int getAnnotations(float, float, hkaAnimation::TrackAnnotation *, unsigned int) const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAnimation(hkFinishLoadedObjectFlag);
protected:
    hkaAnimation(const hkaAnimation &);
public:
    hkaAnimation();
    hkaAnimation::AnimationType getType() const;
    void sampleSingleTransformTrack(float, short, hkQsTransformf *) const;
    void sampleSingleFloatTrack(float, short, float *) const;
    hkBool hasExtractedMotion() const;
    void setExtractedMotion(const hkaAnimatedReferenceFrame *);
    const hkaAnimatedReferenceFrame * getExtractedMotion() const;
    void getFrameAndDelta(float, unsigned int &, float &) const;
    static const hkInternalClassMember Members[0];
protected:
    hkEnum<hkaAnimation::AnimationType, int> m_type;  // 0x10
public:
    float m_duration;  // 0x14
    int m_numberOfTransformTracks;  // 0x18
    int m_numberOfFloatTracks;  // 0x1c
protected:
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;  // 0x20
public:
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;  // 0x28
};
