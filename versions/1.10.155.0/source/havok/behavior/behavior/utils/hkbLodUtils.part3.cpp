#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a6610
// hkbLodUtils::initPoseFromPartialPoseLocal   hkblodutils.cpp:110
namespace f4m_1418a6620 {
class hkaSkeleton;
class hkbGeneratorPartitionInfo;

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbGeneratorOutput
{
public:
    enum { TRACK_POSE = 2 };
    enum { TRACK_FLAG_SPARSE = 1 << 4 };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
        TrackHeader m_trackHeaders[1];
    };

    bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
    const TrackHeader& getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }
    const hkQsTransform* getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransform*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }
    int getNumPoseLocal() const { return m_tracks->m_trackHeaders[TRACK_POSE].m_numData; }
    const hkReal* getBoneWeights() const
    {
        const TrackHeader& header = m_tracks->m_trackHeaders[TRACK_POSE];
        const hkQsTransform* data = reinterpret_cast<const hkQsTransform*>(reinterpret_cast<const char*>(m_tracks) + header.m_dataOffset);
        return reinterpret_cast<const hkReal*>(data + header.m_numData);
    }

    Tracks* m_tracks;
};

class hkbLodUtils
{
public:
    static void __cdecl initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal,
                                                     const hkReal* boneWeightsIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut);
    static void __cdecl initPoseFromPartialPoseLocal(const hkbGeneratorOutput& outputIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut);
    static void __cdecl initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal,
                                                     const hkReal* boneWeightsIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut,
                                                     hkReal* boneWeightsOut, bool fillInMissingBones);
};

// src: PC_PDB_2019 0x1418a6620
void hkbLodUtils::initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal, const hkReal* boneWeightsIn,
                                               const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo,
                                               hkQsTransform* poseLocalOut, int numPoseLocalOut)
{
    hkLocalArray<hkReal> boneWeightsOut(numPoseLocalOut + 1);
    boneWeightsOut.setSize(numPoseLocalOut + 1);

    initPoseFromPartialPoseLocal(poseLocalIn, numPoseLocal, boneWeightsIn, skeleton, partitionInfo, poseLocalOut,
                                 numPoseLocalOut, boneWeightsOut.begin(), true);
}
}   // namespace f4m_1418a6620
