#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DataChunk);
        void setRaw(const unsigned char *apValue, unsigned int auiValue) {
            m_data = apValue;
            m_size = auiValue;
        }
        template <class T>
        const T * getPtr() const { return reinterpret_cast<const T *>(m_data); }
        template <class T>
        void setObject(const T * object) {
            m_data = reinterpret_cast<const unsigned char *>(object);
            m_size = sizeof(T);
        }
        template <class T>
        void setArray(const T * array, unsigned int size) {
            m_data = reinterpret_cast<const unsigned char *>(array);
            m_size = sizeof(T) * size;
        }
        template <class T>
        void setArray(const hkArray<T, hkContainerHeapAllocator> & array) {
            setArray<T>(array.isEmpty() ? 0 : array.begin(), array.getSize());
        }
        template <class T>
        void getArray(hkArray<T, hkContainerHeapAllocator> & array) const {
            int size = m_size / sizeof(T);
            array.setDataUserFree(const_cast<T *>(getPtr<T>()), size, size);
        }
        void * getDMAStart() const;
        int getDMASize() const;
        void setDMAStart(void *);
        const unsigned char * m_data;  // 0x0
        unsigned int m_size;  // 0x8
    };
    struct TrackAnnotation {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TrackAnnotation);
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
    virtual void getExtractedMotionReferenceFrame(float afValue, hkQsTransformf &arQsTransformf) const {
        m_extractedMotion->getReferenceFrame(afValue, arQsTransformf);
    }
    virtual void getExtractedMotionDeltaReferenceFrame(float afValue, float afValue2, int aiValue, hkQsTransformf &arQsTransformf, float afValue3, float afValue4) const {
        m_extractedMotion->getDeltaReferenceFrame(afValue, afValue2, aiValue, arQsTransformf, afValue3, afValue4);
    }
    virtual unsigned int getNumAnnotations(float, float) const;
    virtual unsigned int getAnnotations(float, float, hkaAnimation::TrackAnnotation *, unsigned int) const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
    HK_DECLARE_CLASS_ALLOCATOR(hkaAnimation);
    static const hkClass & staticClass();
    hkaAnimation(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_extractedMotion(flag), m_annotationTracks(flag) {}
protected:
    hkaAnimation(const hkaAnimation &);
public:
    hkaAnimation();
    hkaAnimation::AnimationType getType() const { return m_type; }
    void sampleSingleTransformTrack(float, short, hkQsTransformf *) const;
    void sampleSingleFloatTrack(float, short, float *) const;
    hkBool hasExtractedMotion() const { return hkBool(m_extractedMotion != 0); }
    void setExtractedMotion(const hkaAnimatedReferenceFrame *);
    const hkaAnimatedReferenceFrame * getExtractedMotion() const { return m_extractedMotion; }
    void getFrameAndDelta(float, unsigned int &, float &) const;
    const hkRefPtr<const hkaAnimatedReferenceFrame> & QExtractedMotion() const { return m_extractedMotion; }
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
