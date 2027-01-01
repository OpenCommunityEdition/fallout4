#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkQuaternionf;
class hkaAnimationBinding;
class hkaQuantizedAnimation;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;
template <class T, class U> class hkEnum;

class hkaQuantizedAnimation : public hkaAnimation {
public:
    class TrackCompressionParams {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        TrackCompressionParams();
        static const hkInternalClassMember Members[0];
        float m_rotationTolerance;  // 0x0
        float m_translationTolerance;  // 0x4
        float m_scaleTolerance;  // 0x8
        float m_floatingTolerance;  // 0xc
    };
    struct PerTrackCompressionParams {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> m_parameterPalette;  // 0x0
        hkArray<unsigned int, hkContainerHeapAllocator> m_trackIndexToPaletteIndex;  // 0x10
        hkArray<unsigned int, hkContainerHeapAllocator> m_floatTrackIndexToPaletteIndex;  // 0x20
    };
    struct QuantizedAnimationHeader {
        void swizzleEndian();
        unsigned short m_headerSize;  // 0x0
        unsigned short m_numBones;  // 0x2
        unsigned short m_numFloats;  // 0x4
        unsigned short m_numFrames;  // 0x6
        float m_duration;  // 0x8
        unsigned short m_numStaticTranslations;  // 0xc
        unsigned short m_numStaticRotations;  // 0xe
        unsigned short m_numStaticScales;  // 0x10
        unsigned short m_numStaticFloats;  // 0x12
        unsigned short m_numDynamicTranslations;  // 0x14
        unsigned short m_numDynamicRotations;  // 0x16
        unsigned short m_numDynamicScales;  // 0x18
        unsigned short m_numDynamicFloats;  // 0x1a
        unsigned short m_frameSize;  // 0x1c
        unsigned short m_staticElementsOffset;  // 0x1e
        unsigned short m_dynamicElementsOffset;  // 0x20
        unsigned short m_staticValuesOffset;  // 0x22
        unsigned short m_dynamicRangeMinimumsOffset;  // 0x24
        unsigned short m_dynamicRangeSpansOffset;  // 0x26
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaQuantizedAnimation(hkFinishLoadedObjectFlag);
    hkaQuantizedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>, const hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>);
    hkaQuantizedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const hkaQuantizedAnimation::PerTrackCompressionParams &);
    hkaQuantizedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const hkaQuantizedAnimation::TrackCompressionParams &);
    virtual ~hkaQuantizedAnimation();
    virtual int getSizeInBytes() const;
    static void sampleFullPose(const unsigned char *, const unsigned char *, const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float);
    static void sampleFullPose(const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float);
    static void sampleFullPose(const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, float, bool, float);
    void sampleFullPose(int, int, hkQsTransformf *, float *, float *, float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float) const;
    void sampleFullPose(int, int, hkQsTransformf *, float *, float *, float *, float, bool, float) const;
    void sampleFullPose(hkQsTransformf *, float *, float *, float *, float, bool, float) const;
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    const unsigned char * getData() const;
    static int getFrameOffset(const unsigned char *, int);
    static int getFrameSize(const unsigned char *);
    static void getFrameAndDelta(const unsigned char *, float, unsigned int &, float &);
    static unsigned int getNumFrames(const unsigned char *);
    static unsigned int getNumBones(const unsigned char *);
    static unsigned int getNumFloats(const unsigned char *);
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, unsigned int, const hkQsTransformf *, const float *, const hkaAnimation::DataChunk *, int, hkQsTransformf *, float *);
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
private:
    void handleEndian();
    static void swizzleEndian16(void *, int);
    static void swizzleEndian32(void *, int);
    static void sampleStaticScalars(float *, int, const unsigned short *, const float *, int);
    static void sampleDynamicScalars(float *, int, const unsigned short *, const float *, const float *, const unsigned short *, int);
    static void sampleRotations(hkQuaternionf *, int, const unsigned short *, const unsigned short *, int);
    const hkaQuantizedAnimation::QuantizedAnimationHeader * getHeader() const;
public:
    static const hkInternalClassMember Members[0];
private:
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;  // 0x38
    unsigned int m_endian;  // 0x48
    const hkaSkeleton * m_skeleton;  // 0x50
};

class hkaQuantizedAnimationBuilder {
public:
    struct Range {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkSimdFloat32 m_minimum;  // 0x0
        hkSimdFloat32 m_span;  // 0x10
    };
    struct StaticScalar {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkSimdFloat32 m_value;  // 0x0
        unsigned short m_boneElement;  // 0x10
    };
    struct DynamicScalar {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkaQuantizedAnimationBuilder::Range m_range;  // 0x0
        unsigned short m_trackElement;  // 0x20
        unsigned short m_boneElement;  // 0x22
    };
    struct StaticRotation {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkQuaternionf m_value;  // 0x0
        unsigned short m_boneElement;  // 0x10
    };
    struct DynamicRotation {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned short m_trackElement;  // 0x0
        unsigned short m_boneElement;  // 0x2
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaQuantizedAnimationBuilder(hkaQuantizedAnimation &);
    void initialize(const hkaAnimationBinding &, const hkaSkeleton &, const hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> &, const hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> &);
    static bool isBindingMonotonic(const hkaAnimationBinding &);
    static void getRange(hkSimdFloat32 &, hkSimdFloat32 &, const float *, int, int);
    static void getRange(hkaQuantizedAnimationBuilder::Range &, const float *, int, int);
    static void identifyScalarElements(unsigned short, unsigned short, const hkaQuantizedAnimationBuilder::Range *, const float *, float, hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator> &, hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator> &);
    static void identifyRotations(unsigned short, unsigned short, const hkaQuantizedAnimationBuilder::Range *, const float *, float, hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator> &, hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator> &);
    void align(const int);
    static void align(unsigned int &, int);
    void appendData(const hkArray<unsigned char, hkContainerHeapAllocator> &);
    void appendData(const float &);
    void appendData(const unsigned int &);
    void appendData(const unsigned short &);
    void appendData(const void *, int);
    void appendElements(const hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator> &);
    void appendElements(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator> &);
    void appendElements(const hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator> &);
    void appendElements(const hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator> &);
    void appendValues(const hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator> &, const hkQuaternionf *);
    void appendValues(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator> &, const float *);
    void appendValues(const hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator> &);
    void appendValues(const hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator> &);
    void appendRangeMinimums(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator> &);
    void appendRangeSpans(const hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator> &);
    static unsigned short quantize16(float, const hkaQuantizedAnimationBuilder::Range &);
    static void quantizeQuaternion(unsigned short *, const hkQuaternionf &);
    hkArray<unsigned char, hkContainerHeapAllocator> & m_data;  // 0x0
    unsigned int & m_endian;  // 0x8
    const hkaSkeleton *& m_skeleton;  // 0x10
    hkEnum<hkaAnimation::AnimationType, int> & m_type;  // 0x18
};
