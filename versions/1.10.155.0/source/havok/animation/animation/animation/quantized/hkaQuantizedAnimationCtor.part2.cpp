#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa8260
// hkaQuantizedAnimation::hkaQuantizedAnimation   hkaquantizedanimationctor.cpp:34
namespace f4m_141fa8270 {
class hkaAnimation : public hkReferencedObject {
  protected:
    hkaAnimation(const hkaAnimation &);

  public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    void *m_extractedMotion;
    hkArray<void *> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject {
  public:
    const char *m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkaSkeleton;

class hkaQuantizedAnimation : public hkaAnimation {
  public:
    class TrackCompressionParams {
      public:
        TrackCompressionParams();
        float m_rotationTolerance, m_translationTolerance, m_scaleTolerance, m_floatingTolerance;
    };
    struct PerTrackCompressionParams {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex, m_floatTrackIndexToPaletteIndex;
    };
    hkArray<hkUint8> m_data;
    unsigned m_endian;
    const hkaSkeleton *m_skeleton;
    hkaQuantizedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const PerTrackCompressionParams &);
};

class hkaQuantizedAnimationBuilder {
  public:
    hkaQuantizedAnimationBuilder(hkaQuantizedAnimation &);
    hkArray<hkUint8> *m_data;
    unsigned *m_endian;
    const hkaSkeleton **m_skeleton;
    int *m_type;
};

// initialize reads the array headers by reference. Use the base views here because
// the caller frees each buffer using its original capacity after the call.
extern void hkaQuantizedAnimationBuilder_initialize(hkaQuantizedAnimationBuilder *, const hkaAnimationBinding &, const hkaSkeleton &,
                          const hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams> &,
                          const hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams> &);

// src: PC_PDB_2019 0x141fa8270
hkaQuantizedAnimation::hkaQuantizedAnimation(const hkaAnimationBinding &binding, const hkaSkeleton &skeleton,
                                             const PerTrackCompressionParams &perTrackParams)
    : hkaAnimation(*binding.m_animation) {

    typedef hkArrayBase<TrackCompressionParams> ParamArray;
    int bytes;
    int transformCapacity = binding.m_animation->m_numberOfTransformTracks;
    const int numTransforms = transformCapacity;
    TrackCompressionParams *transformData;
    if (transformCapacity) {
        bytes = transformCapacity * static_cast<int>(sizeof(TrackCompressionParams));
        transformData = static_cast<TrackCompressionParams *>(hkContainerHeapAllocator().get(0).bufAlloc(bytes));
        transformCapacity = bytes / static_cast<int>(sizeof(TrackCompressionParams));
    } else
        transformData = 0;
    int transformFlags = transformCapacity ? transformCapacity : ParamArray::DONT_DEALLOCATE_FLAG;
    ParamArray transformParams;
    transformParams._setDataUnchecked(transformData, numTransforms, transformFlags);
    hkArrayUtil::construct(transformData, numTransforms, hkTrait::IsPodType<TrackCompressionParams>::type());

    int floatCapacity = binding.m_animation->m_numberOfFloatTracks;
    const int numFloats = floatCapacity;
    TrackCompressionParams *floatData;
    if (floatCapacity) {
        bytes = floatCapacity * static_cast<int>(sizeof(TrackCompressionParams));
        floatData = static_cast<TrackCompressionParams *>(hkContainerHeapAllocator().get(0).bufAlloc(bytes));
        floatCapacity = bytes / static_cast<int>(sizeof(TrackCompressionParams));
    } else
        floatData = 0;
    int floatFlags = floatCapacity ? floatCapacity : ParamArray::DONT_DEALLOCATE_FLAG;
    ParamArray floatParams;
    floatParams._setDataUnchecked(floatData, numFloats, floatFlags);
    hkArrayUtil::construct(floatData, numFloats, hkTrait::IsPodType<TrackCompressionParams>::type());

    if (numTransforms > 0)
        for (unsigned i = 0; i < static_cast<unsigned>(numTransforms); ++i)
            transformData[i] = perTrackParams.m_parameterPalette[perTrackParams.m_trackIndexToPaletteIndex[i]];
    if (numFloats > 0)
        for (unsigned i = 0; i < static_cast<unsigned>(numFloats); ++i)
            floatData[i] = perTrackParams.m_parameterPalette[perTrackParams.m_floatTrackIndexToPaletteIndex[i]];

    hkaQuantizedAnimationBuilder builder(*this);
    hkaQuantizedAnimationBuilder_initialize(&builder, binding, skeleton, transformParams, floatParams);

    if (!(floatFlags & ParamArray::DONT_DEALLOCATE_FLAG))
        hkContainerHeapAllocator().get(0).bufFree(floatData,
                                                  (floatFlags & ParamArray::CAPACITY_MASK) *
                                                      static_cast<int>(sizeof(TrackCompressionParams)));
    if (!(transformFlags & ParamArray::DONT_DEALLOCATE_FLAG))
        hkContainerHeapAllocator().get(0).bufFree(transformData,
                                                  (transformFlags & ParamArray::CAPACITY_MASK) *
                                                      static_cast<int>(sizeof(TrackCompressionParams)));
}
}   // namespace f4m_141fa8270
