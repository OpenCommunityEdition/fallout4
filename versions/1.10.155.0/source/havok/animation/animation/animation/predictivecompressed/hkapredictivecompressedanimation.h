#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaAnimationBinding;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkArrayBase;

class hkaPredictiveCompressedAnimation : public hkaAnimation {
public:
    struct TrackCompressionParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TrackCompressionParams);
        static const hkClass & staticClass();

        TrackCompressionParams();

        static const hkInternalClassMember Members[0];
        float m_staticTranslationTolerance;  // 0x0
        float m_staticRotationTolerance;  // 0x4
        float m_staticScaleTolerance;  // 0x8
        float m_staticFloatTolerance;  // 0xc
        float m_dynamicTranslationTolerance;  // 0x10
        float m_dynamicRotationTolerance;  // 0x14
        float m_dynamicScaleTolerance;  // 0x18
        float m_dynamicFloatTolerance;  // 0x1c
    };
    struct CompressionParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CompressionParams);
    private:
        CompressionParams(const hkaPredictiveCompressedAnimation::CompressionParams &);
    public:
        CompressionParams(float, float, float, float, float, float, float, float);
        CompressionParams();
        float getStaticTranslationTolerance(int) const;
        float getStaticRotationTolerance(int) const;
        float getStaticScaleTolerance(int) const;
        float getStaticFloatTolerance(int) const;
        float getDynamicTranslationTolerance(int) const;
        float getDynamicRotationTolerance(int) const;
        float getDynamicScaleTolerance(int) const;
        float getDynamicFloatTolerance(int) const;
    private:
        unsigned int getTransformTrackPaletteIndex(int aiValue) const {
            if (m_trackIndexToPaletteIndex.getSize() > aiValue)
                return m_trackIndexToPaletteIndex[aiValue];
            return 0;
        }
        unsigned int getFloatTrackPaletteIndex(int aiValue) const {
            if (m_floatTrackIndexToPaletteIndex.getSize() > aiValue)
                return m_floatTrackIndexToPaletteIndex[aiValue];
            return 0;
        }
    public:
        hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator> m_parameterPalette;  // 0x0
        hkArray<unsigned int, hkContainerHeapAllocator> m_trackIndexToPaletteIndex;  // 0x10
        hkArray<unsigned int, hkContainerHeapAllocator> m_floatTrackIndexToPaletteIndex;  // 0x20
    };
    enum StorageClass {
        STORAGE_STATIC,
        STORAGE_REFERENCE,
        STORAGE_DYNAMIC_RANGE,
        STORAGE_DYNAMIC_FIXED,
    };
    enum IntArrayID {
        BLOCK_OFFSETS,
        FIRST_FLOAT_BLOCK_OFFSETS,
        IS_ANIMATED_BITMAP,
        IS_FIXED_RANGE_BITMAP,
        DYNAMIC_BONE_TRACK_INDEX,
        DYNAMIC_FLOAT_TRACK_INDEX,
        STATIC_BONE_TRACK_INDEX,
        STATIC_FLOAT_TRACK_INDEX,
        RENORM_QUATERNION_INDEX,
        NUM_INT_ARRAYS,
    };
    enum FloatArrayID {
        STATIC_VALUES,
        DYNAMIC_SCALES,
        DYNAMIC_OFFSETS,
        NUM_FLOAT_ARRAYS,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaPredictiveCompressedAnimation);
    static const hkClass & staticClass();

    hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag flag);

    hkaPredictiveCompressedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const hkaPredictiveCompressedAnimation::CompressionParams &);
    hkaPredictiveCompressedAnimation(const hkaAnimationBinding &, const hkaSkeleton &);
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, hkaAnimation::DataChunk *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
    void recoverChunkData(const hkaAnimation::DataChunk *, int);
    void sampleFullPose(unsigned int, float, const unsigned char *, const hkQsTransformf *, const float *, int, int, hkQsTransformf *, float *, unsigned char *, unsigned char *) const;
    void sampleFullPose(hkQsTransformf *, float *, float) const;
    virtual int getSizeInBytes() const;
    static void samplePartialWithDataChunks(int, float, int, int, const hkQsTransformf *, const float *, const hkaAnimation::DataChunk *, int, hkQsTransformf *, float *);
    int getNumBones() const { return m_numBones; }
    int getNumFloatSlots() const { return m_numFloatSlots; }
private:
    void build(const hkaAnimationBinding &, const hkaSkeleton &, const hkaPredictiveCompressedAnimation::CompressionParams &);
    void computeMaxCompressedBytesPerFrame();
    static int storageIsDynamic(hkaPredictiveCompressedAnimation::StorageClass aeStorageClass) {
        return static_cast<unsigned int>(aeStorageClass - 2) <= 1 ? 1 : 0;
    }
    void getCompressedDataOffset(unsigned int, unsigned int &, unsigned int &) const;
    unsigned int getCompressedDataOffsetForFirstFloatBlock(unsigned int) const;
    const float *getArray(hkaPredictiveCompressedAnimation::FloatArrayID aeFloatArrayID) const {
        return &m_floatData[m_floatArrayOffsets[aeFloatArrayID]];
    }
    const unsigned short *getArray(hkaPredictiveCompressedAnimation::IntArrayID aeIntArrayID) const {
        return &m_intData[m_intArrayOffsets[aeIntArrayID]];
    }
    int getArrayLength(hkaPredictiveCompressedAnimation::FloatArrayID) const;
    int getArrayLength(hkaPredictiveCompressedAnimation::IntArrayID) const;
    void addArray(const hkArrayBase<float> &, hkaPredictiveCompressedAnimation::FloatArrayID);
    void addArray(const hkArrayBase<unsigned short> &, hkaPredictiveCompressedAnimation::IntArrayID);
public:
    static const hkInternalClassMember Members[0];
private:
    hkArray<unsigned char, hkContainerHeapAllocator> m_compressedData;  // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_intData;  // 0x48
    int m_intArrayOffsets[9];  // 0x58
    hkArray<float, hkContainerHeapAllocator> m_floatData;  // 0x80
    int m_floatArrayOffsets[3];  // 0x90
    int m_numBones;  // 0x9c
    int m_numFloatSlots;  // 0xa0
    int m_numFrames;  // 0xa4
    int m_firstFloatBlockScaleAndOffsetIndex;  // 0xa8
    const hkaSkeleton * m_skeleton;  // 0xb0
    int m_maxCompressedBytesPerFrame;  // 0xb8
};
