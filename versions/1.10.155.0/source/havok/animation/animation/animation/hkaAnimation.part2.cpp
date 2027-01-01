#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141a61120
// hkaAnimation::samplePartialTracks   hkaanimation.cpp:125
namespace f4m_141a61130 {
// Havok hkLocalBuffer (Common/Base/Container/LocalArray/hkLocalBuffer.h): a stack (LIFO) allocated scratch buffer.
template <typename T>
class hkLocalBuffer
{
public:
    inline hkLocalBuffer(int capacity) : m_capacity(capacity)
    {
        m_p = hkAllocateStack<T>(capacity, "hkLocalBuffer");
    }
    inline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(m_p, m_capacity);
    }

    inline T& operator[](int i) { return m_p[i]; }
    inline T* begin() { return m_p; }

protected:
    T* m_p;
    int m_capacity;
};

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;

    int m_type;                                     // 0x10
    hkReal m_duration;                              // 0x14
    int m_numberOfTransformTracks;                  // 0x18
    int m_numberOfFloatTracks;                      // 0x1c
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;    // 0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks; // 0x28
};

// src: PC_PDB_2019 0x141a61130
void hkaAnimation::samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const
{
    hkLocalBuffer<hkQsTransformf> allTransforms(m_numberOfTransformTracks);
    hkLocalBuffer<hkReal> allFloats(m_numberOfFloatTracks);

    sampleTracks(time, allTransforms.begin(), allFloats.begin());

    hkString::memCpy16(transformTracksOut, allTransforms.begin(), maxNumTransformTracks * (sizeof(hkQsTransformf) / 16));
    hkString::memCpy4(floatTracksOut, allFloats.begin(), maxNumFloatTracks);
}
}   // namespace f4m_141a61130
