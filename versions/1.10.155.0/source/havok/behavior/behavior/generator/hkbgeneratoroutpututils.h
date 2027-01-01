#pragma once
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkBitField;
class hkQsTransformf;
class hkaSkeleton;
class hkbGeneratorPartitionInfo;

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        short m_capacity;  // 0x0
        short m_elementSizeBytes;  // 0x2
        hkFlags<hkbGeneratorOutput::TrackFlags, signed char> m_flags;  // 0x4
        hkEnum<hkbGeneratorOutput::TrackTypes, signed char> m_type;  // 0x5
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void replicateTrackStructure(const hkbGeneratorOutput &, hkbGeneratorOutput &);
    static void copyTrackData(const hkbGeneratorOutput &, hkbGeneratorOutput &, bool);
    static void zeroTracks(hkbGeneratorOutput &);
    static void blendInTracks(const hkbGeneratorOutput &, float, hkbGeneratorOutput &, float *, float *, unsigned int);
    static void overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack &, hkbGeneratorOutput::Track &);
    static void overlaySparseTrack(const hkbGeneratorOutput::ConstTrack &, hkbGeneratorOutput::Track &);
    static void scaleTracks(float, hkbGeneratorOutput &);
    static void scaleTracksOnFraction(float, hkbGeneratorOutput &);
    static void normalizeTracks(float *, float *, hkbGeneratorOutput &);
    static void normalizeTracksOnFraction(float, hkbGeneratorOutput &);
    static void copyGeneratorOutput(const hkbGeneratorOutput &, hkbGeneratorOutput &);
    static void copyDataToRootGeneratorOutput(const hkbGeneratorOutput &, const hkaSkeleton *, hkbGeneratorOutput &);
    static void initTrackInfos(int, int, int, int, int, int, hkbGeneratorOutputUtils::TrackInfo *, const hkBitField &);
    static int computeTrackBufferSizeBytes(int, hkbGeneratorOutputUtils::TrackInfo *);
    static int adjustTrackBufferSizeBytes(int, int, int);
    static void initTracks(int, int, const hkbGeneratorOutputUtils::TrackInfo *, hkbGeneratorOutput::Tracks *);
    static void initOffsets(hkbGeneratorOutput::Tracks *);
    static bool isOutputPoseDense(float *, int);
    static void fillInMissingBones(int, hkQsTransformf *, const float *, const hkQsTransformf *);
    static void fillInMissingBone(hkbGeneratorOutput &, short, const hkQsTransformf *);
    static void forceDensePose(hkbGeneratorOutput &, const hkQsTransformf *);
    static void blendPoses(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, const int, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, const int, float, hkQsTransformf *, float *, const hkbGeneratorPartitionInfo &, const int);
    static void blendPose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, float *, const hkbGeneratorPartitionInfo &);
    static void blendAdditivePose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, signed char, hkQsTransformf *, const hkbGeneratorPartitionInfo &);
    static void subtractPose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, const hkbGeneratorPartitionInfo &);
    static void blendOutputs(const hkaSkeleton *, const hkbGeneratorOutput &, const hkbGeneratorOutput &, float, hkbGeneratorOutput &);
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput &);
    static int getSizeOfBoneWeightsBuffer(int);
    static int getSizeOfPartitionInfoBuffer();
    static bool isBoneWithinRange(const hkbGeneratorOutput &, const hkaSkeleton &, short, short);
    static bool hasBoneIndex(const hkbGeneratorPartitionInfo &, int, short);
private:
    static void blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &, float, hkbGeneratorOutput::Track, float *, bool);
    static void blendInSparseTrack(const hkbGeneratorOutput::ConstTrack &, float, hkbGeneratorOutput::Track, float *, bool);
    static void blendOutput(const hkaSkeleton *, const hkbGeneratorOutput &, float, hkbGeneratorOutput &);
    static hkbGeneratorOutputUtils::TrackInfo m_defaultTrackInfos[21];
};
