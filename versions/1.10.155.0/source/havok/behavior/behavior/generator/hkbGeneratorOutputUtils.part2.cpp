#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188ab10
// hkbGeneratorOutputUtils::scaleTracks   hkbgeneratoroutpututils.cpp:564
namespace f4m_14188ab20 {
// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool trackExists(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  bool isValid(int id) const {
    if (trackExists(id))
      return m_tracks->m_trackHeaders[id].m_onFraction > 0.0f;
    return false;
  }
  bool m_deleteTracks;

  struct Track {
    TrackHeader *m_header;
    char *m_data;
  };
  Track accessTrack(int id) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[id]);
    char *data = reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void scaleTracks(hkReal scalar, hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188ab20
void hkbGeneratorOutputUtils::scaleTracks(hkReal scalar, hkbGeneratorOutput &output)
{
  for (int i = 3; i < output.m_tracks->m_numTracks; ++i) {
    if (i != 3 && i != 4 && output.isValid(i)) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      if (track.m_header->m_type == 0) {
        float *data = reinterpret_cast<float *>(track.m_data);
        const int numFloats = (track.m_header->m_elementSizeBytes * track.m_header->m_numData) >> 2;
        for (int k = 0; k < numFloats; ++k)
          data[k] *= scalar;
      }
    }
  }
}
}   // namespace f4m_14188ab20

// @f4 0x14188b7f0
// hkbGeneratorOutputUtils::isOutputPoseDense   hkbgeneratoroutpututils.cpp:1089
namespace f4m_14188b800 {
bool hkbGeneratorOutputUtils_isOutputPoseDense(float* output, int count)
{
    for (int index = 0; index < count; ++index)
    {
        if (output[index] == 0.0f)
            return false;
    }
    return true;
}
}   // namespace f4m_14188b800

// @f4 0x14188b820
// hkbGeneratorOutputUtils::fillInMissingBones   hkbgeneratoroutpututils.cpp:1102
#pragma push_macro("g_vectorfConstants")
namespace f4m_14188b830 {
#define g_vectorfConstants g_vectorfConstants_f

class hkbGeneratorOutputUtils {
public:
  static void fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                 const float *boneWeights, const hkQsTransformf *referencePose);
};

// src: PC_PDB_2019 0x14188b830
void hkbGeneratorOutputUtils::fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                                 const float *boneWeights,
                                                 const hkQsTransformf *referencePose) {
  if (boneWeights[numPoseLocal] != 0.0f)
    return;
  if (!referencePose) {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i].setIdentity();
    }
  } else {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i] = referencePose[i];
    }
  }
}
}   // namespace f4m_14188b830
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188bac0
// hkbGeneratorOutputUtils::forceDensePose   hkbgeneratoroutpututils.cpp:1157
namespace f4m_14188bad0 {
class hkbGeneratorOutput
{
public:
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        int m_unused0;
        int m_unused1;
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static void fillInMissingBones(int numPoseLocal, hkQsTransformf* poseLocal, const float* boneWeights, const hkQsTransformf* referencePose);
    static void forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose);
};

// src: PC_PDB_2019 0x14188bad0
void hkbGeneratorOutputUtils::forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose)
{
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    if (tracks->m_masterHeader.m_numTracks > 2 && !(tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        int numData = tracks->m_trackHeaders[2].m_numData;
        hkQsTransformf* pose = (hkQsTransformf*)((char*)tracks + tracks->m_trackHeaders[2].m_dataOffset);
        float* weights = (float*)((char*)tracks + (tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf) + tracks->m_trackHeaders[2].m_dataOffset));

        fillInMissingBones(numData, pose, weights, referencePose);

        hkbGeneratorOutput::Tracks* t2 = inOut.m_tracks;
        int numWeights = (t2->m_masterHeader.m_numTracks > 2 && !(t2->m_trackHeaders[2].m_flags & 0x10)) ? t2->m_trackHeaders[2].m_numData + 1 : 0;

        if (weights[numData] == 0.0f)
        {
            for (int i = 0; i < numWeights; ++i) weights[i] = 1.0f;
        }
    }
}
}   // namespace f4m_14188bad0

// @f4 0x14188bb70
// hkbGeneratorOutputUtils::blendPoses   hkbgeneratoroutpututils.cpp:1227
#pragma push_macro("g_vectorfConstants")
namespace f4m_14188bb80 {
#define g_vectorfConstants g_vectorfConstants_f

class hkaSkeleton;
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutputUtils {
public:
  static void blendPose(const hkaSkeleton *, const hkQsTransformf *, const float *,
                        const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, float *,
                        const hkbGeneratorPartitionInfo &);
  static void blendPoses(const hkaSkeleton *skeleton, const hkQsTransformf *poseA,
                         const float *boneWeightsA, const hkbGeneratorPartitionInfo &partitionInfoA,
                         const int numPoseLocalA, const hkQsTransformf *poseB,
                         const float *boneWeightsB, const hkbGeneratorPartitionInfo &partitionInfoB,
                         const int numPoseLocalB, float weightB, hkQsTransformf *poseOut,
                         float *boneWeights, const hkbGeneratorPartitionInfo &outputPartitionInfo,
                         const int numPoseLocal);
};

// src: PC_PDB_2019 0x14188bb80
void hkbGeneratorOutputUtils::blendPoses(
    const hkaSkeleton *skeleton, const hkQsTransformf *poseA, const float *boneWeightsA,
    const hkbGeneratorPartitionInfo &partitionInfoA, const int numPoseLocalA,
    const hkQsTransformf *poseB, const float *boneWeightsB,
    const hkbGeneratorPartitionInfo &partitionInfoB, const int numPoseLocalB, float weightB,
    hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo &outputPartitionInfo, const int numPoseLocal) {
  if (numPoseLocal <= 0)
    return;
  hkString::memSet16(poseOut, &hkVector4f::getConstant<HK_QUADREAL_0>(), (numPoseLocal * sizeof(hkQsTransformf)) / 16);
  hkString::memSet4(boneWeights, 0, (numPoseLocal * sizeof(float) + 1) / 4);
  blendPose(skeleton, poseA, boneWeightsA, partitionInfoA, numPoseLocalA, 1.0f - weightB, poseOut,
            boneWeights, outputPartitionInfo);
  blendPose(skeleton, poseB, boneWeightsB, partitionInfoB, numPoseLocalB, weightB, poseOut,
            boneWeights, outputPartitionInfo);
  bool dense = true;
  for (long long i = 0; i < numPoseLocal; ++i) {
    if (boneWeights[i] == 0.0f) {
      dense = false;
      break;
    }
  }
  boneWeights[numPoseLocal] = static_cast<float>(dense);
}
}   // namespace f4m_14188bb80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188d1a0
// hkbGeneratorOutputUtils::blendInPaletteTrack   hkbgeneratoroutpututils.cpp:31
namespace f4m_14188d1b0 {
extern void hkString_memCpy(void *dst, const void *src, int n) throw();

template <typename T> class hkLocalBuffer {
public:
  hkLocalBuffer(int size) throw() : m_size(size) { m_data = hkAllocateStack<T>(size); }
  ~hkLocalBuffer() throw() { hkDeallocateStack<T>(m_data, m_size); }
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }

protected:
  T *m_data;
  int m_size;
};

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  class ConstTrack {
  public:
    const hkReal *getDataReal() const { return m_data; }
    const hkInt8 *getIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<const hkInt8 *>(m_data) + numDataBytes;
    }
    const TrackHeader *getTrackHeader() const { return m_header; }
    int getNumData() const { return m_header->m_numData; }

  protected:
    TrackHeader *m_header;
    hkReal *m_data;
  };
  class Track : public ConstTrack {
  public:
    Track(TrackHeader *header, hkReal *data);
    hkReal *accessDataReal() { return m_data; }
    hkInt8 *accessIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<hkInt8 *>(m_data) + numDataBytes;
    }
    void setNumData(hkInt16 numData) { m_header->m_numData = numData; }
  };
};

class hkbGeneratorOutputUtils {
private:
  static void blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights, bool overlay);
};

extern int hkString_memCmp(const void *buf1, const void *buf2, int n) throw();

static inline bool indicesMatch(int numA, int numB, const hkInt8 *a, const hkInt8 *b, int capacity)
{
  bool match = false;
  if (numA == numB)
    match = hkString_memCmp(a, b, capacity) == 0;
  return match;
}

// src: PC_PDB_2019 0x14188d1b0
void hkbGeneratorOutputUtils::blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights,
                                                  bool overlay)
{
  const int numDataIn = trackIn.getNumData();
  if (numDataIn == 0 || weight == 0.0f)
    return;

  const int numDataInOut = trackInOut.getNumData();
  const int capacity = trackIn.getTrackHeader()->m_capacity;
  const int numReals = trackIn.getTrackHeader()->m_elementSizeBytes >> 2;
  const hkInt8 *indicesIn = trackIn.getIndices();
  hkInt8 *indicesInOut = trackInOut.accessIndices();

    if (numDataInOut != 0 && !indicesMatch(numDataIn, numDataInOut, indicesIn, indicesInOut, capacity)) {
    const int numRealsInOut = numReals * numDataInOut;
    hkLocalBuffer<hkInt8> oldIndices(capacity);
    hkLocalBuffer<hkReal> oldData(numRealsInOut);
    hkLocalBuffer<hkReal> oldWeights(numDataInOut);

    hkString_memCpy(oldIndices.begin(), indicesInOut, capacity);
    hkString::memCpy4(oldData.begin(), trackInOut.accessDataReal(), numRealsInOut);
    hkString::memCpy4(oldWeights.begin(), sparseTrackWeights, numDataInOut);

    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int oldIndex = oldIndices[i];
        if (oldIndex == -1) {
          hkString::memSet4(dataInOut, 0, numReals);
          sparseTrackWeights[i] = 0.0f;
          indicesInOut[i] = -1;
        } else {
          hkString::memCpy4(dataInOut, oldData.begin() + oldIndex * numReals, numReals);
          sparseTrackWeights[i] = oldWeights[oldIndex];
          indicesInOut[i] = (hkInt8)i;
        }
        dataInOut += numReals;
      }
    }
    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int index = indicesIn[i];
        if (index == -1) {
          dataInOut += numReals;
        } else {
          const hkReal *dataIn = trackIn.getDataReal() + index * numReals;
          if (overlay && indicesInOut[i] != -1) {
            hkString::memSet4(dataInOut, 0, numReals);
            sparseTrackWeights[i] = 0.0f;
          }
          for (int j = 0; j < numReals; j++) {
            *dataInOut += weight * *dataIn;
            dataInOut++;
            dataIn++;
          }
          sparseTrackWeights[i] += weight;
          indicesInOut[i] = (hkInt8)i;
        }
      }
    }
    trackInOut.setNumData((hkInt16)capacity);
  } else {
    hkReal *dataInOut = trackInOut.accessDataReal();
    const int numRealsTotal = numReals * numDataIn;
    const hkReal *dataIn = trackIn.getDataReal();
    if (overlay || numDataInOut == 0) {
      hkString_memCpy(indicesInOut, indicesIn, capacity);
      hkString::memSet4(dataInOut, 0, numRealsTotal);
      hkString::memSet4(sparseTrackWeights, 0, numDataIn);
      trackInOut.setNumData((hkInt16)numDataIn);
    }
    for (int i = 0; i < numRealsTotal; i++)
      dataInOut[i] += weight * dataIn[i];
    for (int i = 0; i < numDataIn; i++)
      sparseTrackWeights[i] += weight;
  }
}
}   // namespace f4m_14188d1b0

