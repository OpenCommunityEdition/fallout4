#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;
class hkaInterleavedUncompressedAnimation;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    struct TrackCompressionParams {
        enum RotationQuantization {
            POLAR32,
            THREECOMP40,
            THREECOMP48,
            THREECOMP24,
            STRAIGHT16,
            UNCOMPRESSED,
        };
        enum ScalarQuantization {
            BITS8,
            BITS16,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static hkBool validQuantization(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
        static hkBool validQuantization(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization);
        hkBool isOk() const;
        static float approximateQuantizationAccuracy(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
        static float approximateQuantizationAccuracy(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization);
        TrackCompressionParams();
        static const hkInternalClassMember Members[0];
        float m_rotationTolerance;  // 0x0
        float m_translationTolerance;  // 0x4
        float m_scaleTolerance;  // 0x8
        float m_floatingTolerance;  // 0xc
        unsigned short m_rotationDegree;  // 0x10
        unsigned short m_translationDegree;  // 0x12
        unsigned short m_scaleDegree;  // 0x14
        unsigned short m_floatingDegree;  // 0x16
        hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char> m_rotationQuantizationType;  // 0x18
        hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char> m_translationQuantizationType;  // 0x19
        hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char> m_scaleQuantizationType;  // 0x1a
        hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char> m_floatQuantizationType;  // 0x1b
    };
    struct AnimationCompressionParams {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        AnimationCompressionParams();
        static const hkInternalClassMember Members[0];
        unsigned short m_maxFramesPerBlock;  // 0x0
        hkBool m_enableSampleSingleTracks;  // 0x2
    };
    struct PerTrackCompressionParams {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool isOk() const;
        hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator> m_parameterPalette;  // 0x0
        hkArray<int, hkContainerHeapAllocator> m_trackIndexToPaletteIndex;  // 0x10
        hkArray<int, hkContainerHeapAllocator> m_floatTrackIndexToPaletteIndex;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaSplineCompressedAnimation(hkFinishLoadedObjectFlag);
    hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &, const hkaSplineCompressedAnimation::PerTrackCompressionParams &, const hkaSplineCompressedAnimation::AnimationCompressionParams &);
    hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &, const hkaSplineCompressedAnimation::TrackCompressionParams &, const hkaSplineCompressedAnimation::AnimationCompressionParams &);
    hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation &);
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, hkQsTransformf *, unsigned int, float *, const hkaAnimation::DataChunk *, int);
    virtual int getSizeInBytes() const;
    virtual ~hkaSplineCompressedAnimation();
private:
    static void write8(unsigned char, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void write16(unsigned short, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void writeReal(float, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void writeZeros(int, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void writeAlign(int, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void writeAlignQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static unsigned char read8(const unsigned char *&);
    static unsigned short read16(const unsigned char *&);
    static float readReal(const unsigned char *&);
    static void readAlignQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, const unsigned char *&);
    static int bytesPerQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization);
    void writeKnots(int, int, const hkArray<float, hkContainerHeapAllocator> &);
    void writeRotation(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, const hkVector4f &, int, const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    void writePoints(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, const hkVector4f &, const hkVector4f &, const hkVector4f &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static int readKnots(const unsigned char *&, int *, int *, unsigned char, float, float *);
    static int findSpan(int, int, unsigned char, const unsigned char *);
    static void evaluate(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple1(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple2(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple3(float, int, const float *, const hkVector4f *, hkVector4f &);
    void getBlockAndTime(unsigned int, float, int &, float &, unsigned char &) const;
    void initialize(const hkaInterleavedUncompressedAnimation &, const hkaSplineCompressedAnimation::PerTrackCompressionParams &, const hkaSplineCompressedAnimation::AnimationCompressionParams &);
    void initialize(const hkaInterleavedUncompressedAnimation &, const hkaSplineCompressedAnimation::TrackCompressionParams &, const hkaSplineCompressedAnimation::AnimationCompressionParams &);
    static void deinterleaveTransform(const hkQsTransformf *, int, int, int, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void deinterleaveFloat(const float *, int, int, int, int, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static unsigned char packQuantizationTypes(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
    static void unpackQuantizationTypes(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization &, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization &, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization &);
    static unsigned char packMaskAndQuantizationType(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
    static void unpackMaskAndQuantizationType(unsigned char, unsigned char &, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization &);
    static unsigned char pack8(float, float, float);
    static hkSimdFloat32 unpack8(const hkSimdFloat32 &, const hkSimdFloat32 &, unsigned char);
    static void unpack8vec(const hkVector4f &, const hkVector4f &, const unsigned char *, hkVector4f &);
    static unsigned short pack16(float, float, float);
    static hkSimdFloat32 unpack16(const hkSimdFloat32 &, const hkSimdFloat32 &, unsigned short);
    static void unpack16vec(const hkVector4f &, const hkVector4f &, const unsigned short *, hkVector4f &);
    static void packQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, const hkQuaternionf *, unsigned char *);
    static void handleEndianQuaternion(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char *);
    static unsigned char isStatic(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, const hkVector4f &);
    static hkVector4f getMean(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkVector4f getMin(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkVector4f getMax(const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void recompose(const hkVector4fComparison &, const hkVector4fComparison &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    void handleEndian();
    static void reverseEndian(int, unsigned char *&);
    static void handleEndianScalar(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char *&);
    static void handleEndianRotation(unsigned char, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char *&);
    static int handleEndianKnots(unsigned char, unsigned char *&);
    static void handleEndianScalarControlPoints(unsigned char, int, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char *&);
    static void handleEndianRotationControlPoints(unsigned char, int, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char *&);
    static void Linspace(int, hkArray<float, hkContainerHeapAllocator> &, float, float);
public:
    static const hkInternalClassMember Members[0];
    static const int MAX_DEGREE;
    static const int MAX_ORDER;
private:
    int m_numFrames;  // 0x38
    int m_numBlocks;  // 0x3c
    int m_maxFramesPerBlock;  // 0x40
    int m_maskAndQuantizationSize;  // 0x44
    float m_blockDuration;  // 0x48
    float m_blockInverseDuration;  // 0x4c
    float m_frameDuration;  // 0x50
    hkArray<unsigned int, hkContainerHeapAllocator> m_blockOffsets;  // 0x58
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatBlockOffsets;  // 0x68
    hkArray<unsigned int, hkContainerHeapAllocator> m_transformOffsets;  // 0x78
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatOffsets;  // 0x88
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;  // 0x98
    int m_endian;  // 0xa8
};
