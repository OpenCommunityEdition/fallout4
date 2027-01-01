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

// @f4 0x141fa8530
// hkaQuantizedAnimation::hkaQuantizedAnimation   hkaquantizedanimationctor.cpp:67
namespace f4m_141fa8540 {
// src: PC_PDB_2019 0x141fa8540
// Stand-ins for the Havok types used by hkaQuantizedAnimation's constructor.
class hkaSkeleton;
class hkaAnimationBinding;

// The container allocator's vtable: bufFree is its fifth entry.  src: game vtable
struct hkContainerAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* self, void* block, int size);
};

struct hkContainerHeapAllocator {
    hkContainerAllocatorVtable* vtable;
};

// src: game data: hkContainerHeapAllocator::Allocator singleton
extern "C" hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkContainerAllocatorVtable* vt = hkContainerHeapAllocator_s_alloc.vtable;
            vt->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimation {
public:
    virtual ~hkaAnimation();
protected:
    hkaAnimation(hkaAnimation const& other);
    char m_reserved[48];
};

class hkaAnimationBinding {
public:
    char m_reserved[24];
    hkaAnimation* m_animation;
};

class hkaQuantizedAnimation : public hkaAnimation {
public:
    class TrackCompressionParams {
    public:
        char m_reserved[16];
    };
    hkaQuantizedAnimation(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> transformParamsPerTrack,
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> floatParamsPerTrack);

    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

class hkaQuantizedAnimationBuilder {
public:
    hkaQuantizedAnimationBuilder(hkaQuantizedAnimation& animation);
    void initialize(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
        hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> const& transformParamsPerTrack,
        hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> const& floatParamsPerTrack);
    char m_reserved[32];
};

hkaQuantizedAnimation::hkaQuantizedAnimation(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
    hkArray<TrackCompressionParams, hkContainerHeapAllocator> transformParamsPerTrack,
    hkArray<TrackCompressionParams, hkContainerHeapAllocator> floatParamsPerTrack)
    : hkaAnimation(*binding.m_animation)
{
    hkaQuantizedAnimationBuilder builder(*this);
    builder.initialize(binding, skeleton, transformParamsPerTrack, floatParamsPerTrack);
}
}   // namespace f4m_141fa8540
