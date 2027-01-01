#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141fab880
// hkaQuantizedAnimation::sampleFullPose   hkaquantizedanimation.cpp:155
namespace f4m_141fab890 {
class hkQsTransformf;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;     // 0x38
    hkArray<float> m_referenceFloats;            // 0x48 (pointer field read at +0x48)
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
    char pad08[0x30];
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(const unsigned char* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* refPose, const float* refFloats, float time, bool useSlerp, float frameSteppingTolerance);
    void sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;

    hkArray<unsigned char> m_data;   // 0x38
    unsigned int m_endian;           // 0x48
    int pad4c;
    const hkaSkeleton* m_skeleton;   // 0x50
};

// src: PC_PDB_2019 0x141fab890
void hkaQuantizedAnimation::sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, *(const unsigned short*)(m_data.m_data + 2), *(const unsigned short*)(m_data.m_data + 4), bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab890

// @f4 0x141fab910
// hkaQuantizedAnimation::sampleFullPose   hkaquantizedanimation.cpp:163
namespace f4m_141fab920 {
class hkQsTransformf;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T* data() const { return m_data; }
    T* data() { return m_data; }
};

class hkaSkeleton {
public:
    char m_pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
};

class hkaQuantizedAnimation {
public:
    char m_pad[0x38];
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    char m_pad2[4];
    const hkaSkeleton* m_skeleton;

    static void sampleFullPose(unsigned char const* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf const* referencePose, float const* referenceFloats, float time, bool useSlerp, float frameSteppingTolerance);

    // src: PC_PDB_2019 0x141fab920
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.data(), numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.data(), m_skeleton->m_referenceFloats.data(), time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab920

// @f4 0x141fab990
// hkaQuantizedAnimation::sampleFullPose   hkaquantizedanimation.cpp:169
namespace f4m_141fab9a0 {
// src: PC_PDB_2019 0x141fab9a0 (Havok/Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.cpp)
// hkaQuantizedAnimation::sampleFullPose (member): forwards to the static sampler with this animation's data and the
// skeleton's reference pose.

typedef unsigned char hkUint8;
typedef float hkReal;

class hkQsTransformf;
class hkaAnnotationTrack;
class hkaAnimatedReferenceFrame;

// src: Havok SDK (hkArray)
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

// src: Havok SDK (hkaSkeleton, fields up to the reference floats)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                          // +0x10
    hkArray<short> m_parentIndices;              // +0x18
    hkArray<void*> m_bones;                      // +0x28
    hkArray<hkQsTransformf> m_referencePose;     // +0x38
    hkArray<hkReal> m_referenceFloats;           // +0x48
};

// src: Havok SDK (hkaAnimation)
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                                         // +0x10
    hkReal m_duration;                                  // +0x14
    int m_numberOfTransformTracks;                      // +0x18
    int m_numberOfFloatTracks;                          // +0x1c
    hkaAnimatedReferenceFrame* m_extractedMotion;       // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;     // +0x28
};

// src: PC_PDB_2019 (hkaQuantizedAnimation)
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut,
                        float* floatWeightsOut, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                        float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                        float frameSteppingTolerance) const;

    static void sampleFullPose(const hkUint8* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                               float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose,
                               const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                               float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                               float frameSteppingTolerance);

    hkArray<hkUint8> m_data;            // +0x38
    unsigned int m_endian;              // +0x48
    const hkaSkeleton* m_skeleton;      // +0x50
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                                           float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf* bonesScratch0,
                                           hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1,
                                           float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut,
                   m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, bonesScratch0, bonesScratch1,
                   floatsScratch0, floatsScratch1, time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab9a0

// @f4 0x141fac3e0
// hkaQuantizedAnimation::sampleIndividualTransformTracks   hkaquantizedanimation.cpp:24
namespace f4m_141fac3f0 {
// Empty stub: returns immediately without touching any state.
void hkaQuantizedAnimation_sampleIndividualTransformTracks() {
}
}   // namespace f4m_141fac3f0

// @f4 0x141fac3f0
// hkaQuantizedAnimation::sampleIndividualFloatTracks   hkaquantizedanimation.cpp:29
namespace f4m_141fac400 {
// Empty stub: returns immediately without touching any state.
void hkaQuantizedAnimation_sampleIndividualFloatTracks() {
}
}   // namespace f4m_141fac400

// @f4 0x141fac400
// hkaQuantizedAnimation::getNumOriginalFrames   hkaquantizedanimation.cpp:34
namespace f4m_141fac410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x6];
    unsigned short m6; // +0x6
};


int hkaQuantizedAnimation_getNumOriginalFrames(Object* apArg1)
{
    return apArg1->m38->m6;
}
}   // namespace f4m_141fac410

// @f4 0x141facf60
// hkaQuantizedAnimation::getNumDataChunks   hkaquantizedanimation.cpp:612
namespace f4m_141facf70 {
// Fixed result: always reports four.
int hkaQuantizedAnimation_getNumDataChunks()
{
    return 4;
}
}   // namespace f4m_141facf70

// @f4 0x141facf70
// hkaQuantizedAnimation::getDataChunks   hkaquantizedanimation.cpp:617
namespace f4m_141facf80 {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaSkeleton;

// The animation and skeleton members follow the executable's class reflection.
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk
    {
        void set(const void* data, int size)
        {
            m_data = data;
            m_size = size;
        }

        const void* m_data;
        int m_size;
    };

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual void getDataChunks(unsigned int frame, float delta, DataChunk* chunks, int numChunks) const;

private:
    // The builder emits twenty 16-bit header words before the static payload.
    struct QuantizedAnimationHeader
    {
        unsigned short m_staticBytes;
        unsigned short m_numBones;
        unsigned short m_numFloats;
        unsigned short m_numFrames;
        unsigned short m_staticHeaderWords[10];
        unsigned short m_frameBytes;
        unsigned short m_frameHeaderWords[5];
    };

    static_assert(sizeof(QuantizedAnimationHeader) == 0x28, "Quantized data header size");
    static_assert(offsetof(QuantizedAnimationHeader, m_frameBytes) == 0x1c, "Quantized frame byte count");

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation::DataChunk) == 0x10, "Animation data chunk size");
static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");

// src: PC_PDB_2019 0x141facf80
void hkaQuantizedAnimation::getDataChunks(unsigned int frame, float, DataChunk* chunks, int) const
{
    const unsigned char* const data = m_data.begin();
    const QuantizedAnimationHeader& header = *reinterpret_cast<const QuantizedAnimationHeader*>(data);
    const unsigned char* const frames = data + header.m_staticBytes;
    const unsigned int frameBytes = header.m_frameBytes;

    chunks[0].set(this, sizeof(*this));
    chunks[1].set(data, header.m_staticBytes);
    chunks[2].set(frames + frame * frameBytes, frameBytes);
    chunks[3].set(frames + (frame + 1) * frameBytes, frameBytes);
}
}   // namespace f4m_141facf80

// @f4 0x141facfd0
// hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks   hkaquantizedanimation.cpp:634
namespace f4m_141facfe0 {
// src: PC_PDB_2019 0x141facfe0
// hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks

class hkaQuantizedAnimation
{
public:
    virtual void reservedSlot();
    virtual int getMaxSizeOfCombinedDataChunks() const;

private:
    unsigned char m_state[0x30];    // 0x08
    unsigned char* m_data;          // 0x38
};

int hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    const unsigned int chunkCount = *reinterpret_cast<const unsigned short*>(m_data);
    const unsigned int chunkSize = *reinterpret_cast<const unsigned short*>(m_data + 0x1C);
    return static_cast<int>(((chunkCount + 0x0F) & ~static_cast<unsigned __int64>(0x0F)) + 0x60 + ((chunkSize + 0x0F) & ~0x0F) * 2);
}
}   // namespace f4m_141facfe0

// @f4 0x141fad000
// hkaQuantizedAnimation::getMaxDecompressionTempBytes   hkaquantizedanimation.cpp:644
namespace f4m_141fad010 {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaBone;

// Object member names and extents come from the executable's class reflection.
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getMaxDecompressionTempBytes() const;

private:
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");
static_assert(sizeof(hkaSkeleton) == 0x88, "Skeleton size");
static_assert(offsetof(hkaSkeleton, m_bones) == 0x28, "Skeleton bone array");
static_assert(offsetof(hkaSkeleton, m_floatSlots) == 0x58, "Skeleton float-slot array");

static inline unsigned int roundUpToVectorWidth(unsigned int count)
{
    const unsigned int mask = sizeof(hkVector4f) / sizeof(float) - 1;
    return (count + mask) & ~mask;
}

// src: PC_PDB_2019 0x141fad010
int hkaQuantizedAnimation::getMaxDecompressionTempBytes() const
{
    const hkaSkeleton& skeleton = *m_skeleton;
    const unsigned int alignedBones = roundUpToVectorWidth(skeleton.m_bones.getSize());
    const unsigned int alignedFloats = roundUpToVectorWidth(skeleton.m_floatSlots.getSize());

    // Scratch stores three pose arrays, one bone-weight array, and four float arrays.
    const unsigned int poseBufferBytes = alignedBones * sizeof(hkQsTransformf);
    const unsigned int boneWeightBytes = alignedBones * sizeof(float);
    const unsigned int floatBufferBytes = alignedFloats * sizeof(float);
    return static_cast<int>(3 * poseBufferBytes + boneWeightBytes + 4 * static_cast<hk_size_t>(floatBufferBytes));
}
}   // namespace f4m_141fad010

// @f4 0x141fad800
// hkaQuantizedAnimation::requiresSkeleton   hkaquantizedanimation.cpp:716
namespace f4m_141fad810 {
// Constant affirmative answer for the interior-cell world location query.
bool hkaQuantizedAnimation_requiresSkeleton()
{
    return true;
}
}   // namespace f4m_141fad810

// @f4 0x141fad810
// hkaQuantizedAnimation::getSkeleton   hkaquantizedanimation.cpp:721
namespace f4m_141fad820 {
struct Record_141fad820
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 hkaQuantizedAnimation_getSkeleton(const Record_141fad820* record)
{
    return record->value;
}
}   // namespace f4m_141fad820

// @f4 0x141fad820
// hkaQuantizedAnimation::setSkeleton   hkaquantizedanimation.cpp:726
namespace f4m_141fad830 {
class hkaSkeleton;
class hkaQuantizedAnimation { public: unsigned __int64 prefix[9]; const hkaSkeleton* m_skeleton; virtual void setSkeleton(const hkaSkeleton* skeleton); };
// src: PC_PDB_2019 0x141fad830
void hkaQuantizedAnimation::setSkeleton(const hkaSkeleton* skeleton) { m_skeleton = skeleton; }
}   // namespace f4m_141fad830

// @f4 0x141fad830
// hkaQuantizedAnimation::sampleStaticScalars   hkaquantizedanimation.cpp:40
namespace f4m_141fad840 {
void hkaQuantizedAnimation_sampleStaticScalars(uint32_t* dest, int limit, const uint16_t* indices, const uint32_t* values, int count)
{
    if (count <= 0)
        return;

    uint16_t index = indices[0];
    int valueIndex = 0;
    int i = 0;
    int last = count - 1;

    while (i < last)
    {
        if ((int)index >= limit)
            break;
        dest[index] = values[valueIndex];
        ++valueIndex;
        ++i;
        index = indices[i];
    }

    if ((int)index < limit)
        dest[index] = values[valueIndex];
}
}   // namespace f4m_141fad840

// @f4 0x141fad8b0
// hkaQuantizedAnimation::sampleDynamicScalars   hkaquantizedanimation.cpp:69
namespace f4m_141fad8c0 {
// src: PC_PDB_2019 0x141fad8c0
class hkaCompression
{
public:
    static void sampleDynamicScalarsInternal(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

class hkaQuantizedAnimation
{
private:
    static void sampleDynamicScalars(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

// src: PC_PDB_2019 0x141fad8c0
void hkaQuantizedAnimation::sampleDynamicScalars(float* poseOut, int numPoseOut,
    const unsigned short* elements, const float* minimums, const float* spans,
    const unsigned short* values, int n)
{
    hkaCompression::sampleDynamicScalarsInternal(
        poseOut, numPoseOut, elements, minimums, spans, values, n);
}
}   // namespace f4m_141fad8c0

// @f4 0x141fad8c0
// hkaQuantizedAnimation::sampleRotations   hkaquantizedanimation.cpp:77
namespace f4m_141fad8d0 {
class hkaQuantizedQuaternion
{
public:
    static void unpackQuaternions48(hkVector4f& a, hkVector4f& b, hkVector4f& c, hkVector4f& d, unsigned short const* const in);
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(unsigned char const* in, hkQuaternionf* out);
};

class hkaQuantizedAnimation
{
private:
    static void sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n);
};

// src: PC_PDB_2019 0x141fad8d0
void hkaQuantizedAnimation::sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n)
{
    if (n <= 0)
    {
        return;
    }
    int i = 0;
    int k = 0;
    // static version: blocks of four whose last track is still wanted
    {
        hkVector4f b, c, d;
        const int n4 = (n & ~3) - 4;
        if (n4 > 0)
        {
            unsigned short e3 = elements[i + 3];
            for (; i < n4; i += 4, k += 12, e3 = elements[i + 3])
            {
                if (e3 >= numPoseOut)
                {
                    break;
                }
                const unsigned short e0 = elements[i + 0];
                const unsigned short e1 = elements[i + 1];
                const unsigned short e2 = elements[i + 2];
                hkVector4f a;
                hkaQuantizedQuaternion::unpackQuaternions48(a, b, c, d, values + k);
                // Q14: each quaternion is read with load<4> into the pose; a plain copy (poseOut[e].m_vec = a) compiles to
                // the same instructions with xmm0 for all four, where the original alternates xmm0 and xmm1.
                poseOut[e0].m_vec.load<4>((const float*)&a);
                poseOut[e1].m_vec.load<4>((const float*)&b);
                poseOut[e2].m_vec.load<4>((const float*)&c);
                poseOut[e3].m_vec.load<4>((const float*)&d);
            }
        }
    }
    // dynamic version: the remaining tracks one at a time
    while (i < n)
    {
        for (int j = 0; j < 12; j += 3)
        {
            if (i >= n)
            {
                break;
            }
            const unsigned short indexNeeded = elements[i];
            if (indexNeeded >= numPoseOut)
            {
                return;
            }
            hkaSignedQuaternion::unpackSignedQuaternion48((unsigned char const*)(values + k + j), poseOut + indexNeeded);
            i++;
        }
        k += 12;
    }
}
}   // namespace f4m_141fad8d0

// @f4 0x141fadae0
// hkArray<hkQsTransformf,hkContainerTempAllocator>::hkArray<hkQsTransformf,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_141fadaf0 {
// hkQsTransformf: 48 bytes (3 × hkVector4f) // src: reasoned
struct hkQsTransformf {
    char pad[48];
};

// hkContainerTempAllocator singleton // src: PDB 1.10.155
struct hkContainerTempAllocator {
    void* vtable;
};

extern "C" hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

// hkArray layout: m_data (ptr), m_size (int), m_capacityAndFlags (int) // src: PDB 1.10.155
template <class T, class Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<hkQsTransformf, hkContainerTempAllocator> constructor // src: PDB 1.10.155
hkArray<hkQsTransformf, hkContainerTempAllocator>* hkArray_ctor(
    hkArray<hkQsTransformf, hkContainerTempAllocator>* pThis, int n)
{
    hkQsTransformf* pData = nullptr;
    int capacity = 0x80000000;
    int originalN = n;

    pThis->m_data = nullptr;
    pThis->m_size = 0;
    pThis->m_capacityAndFlags = 0x80000000;

    if (n != 0)
    {
        int byteSize = n * 48;
        void** pVtbl = (void**)hkContainerTempAllocator_s_alloc.vtable;
        pData = (hkQsTransformf*)((void*(*) (hkContainerTempAllocator*, int*))(pVtbl[3]))(&hkContainerTempAllocator_s_alloc, &byteSize);
        n = byteSize / 48;
    }

    pThis->m_size = originalN;
    if (n != 0)
        capacity = n;

    pThis->m_data = pData;
    pThis->m_capacityAndFlags = capacity;
    return pThis;
}
}   // namespace f4m_141fadaf0

// @f4 0x141fadb70
// hkArray<hkQsTransformf,hkContainerTempAllocator>::~hkArray<hkQsTransformf,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141fadb80 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fadb80

// @f4 0x141fadbd0
// hkArray<hkQsTransformf,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fadbe0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fadbe0
