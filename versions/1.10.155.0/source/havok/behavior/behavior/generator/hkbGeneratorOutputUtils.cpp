#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkbGeneratorOutputUtils::normalizeTracksOnFraction(float afValue, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (afValue != 0.0f)
        scaleTracksOnFraction(1.0f / afValue, arHkbGeneratorOutput);
}

void hkbGeneratorOutputUtils::copyGeneratorOutput(const hkbGeneratorOutput &arHkbGeneratorOutput,
                                                  hkbGeneratorOutput &arHkbGeneratorOutput2) {
    copyTrackData(arHkbGeneratorOutput, arHkbGeneratorOutput2, true);
}

void hkbGeneratorOutputUtils::initTrackInfos(int numBones, int numRagdollBones, int numAttributes, int numHands, int numFloatSlots,
    int numTracks, hkbGeneratorOutputUtils::TrackInfo *trackInfos, const hkBitField &enabledTracks) {
    hkString::memCpy(trackInfos, m_defaultTrackInfos, numTracks * 6);
    if (numTracks > 2)
        trackInfos[2].m_capacity = numBones;
    if (numTracks > 5)
        trackInfos[5].m_capacity = numFloatSlots;
    if (numTracks > 13)
        trackInfos[13].m_capacity = numRagdollBones;
    if (numTracks > 15)
        trackInfos[15].m_capacity = numRagdollBones;
    if (numTracks > 17)
        trackInfos[17].m_capacity = numRagdollBones;
    if (numTracks > 18)
        trackInfos[18].m_capacity = numRagdollBones;
    if (numTracks > 6)
        trackInfos[6].m_capacity = numAttributes;
    if (numTracks > 3)
        trackInfos[3].m_capacity = numBones * 2;
    if (numTracks > 4)
        trackInfos[4].m_capacity = numBones;
    if (enabledTracks.getSize()) {
        for (int i = 0; i < numTracks; ++i) {
            if (!(enabledTracks.getWords()[static_cast<__int64>(i) >> 5] >> (i & 0x1F) & 1)) {
                trackInfos[i].m_flags.orWith(0x10);
                trackInfos[i].m_capacity = 0;
            }
        }
    }
}

int hkbGeneratorOutputUtils::adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut) {
    int delta = numBonesIn - numBonesOut;
    int iValue = trackBufferSizeBytesIn;
    if (delta) {
        iValue -= delta * 48 + 15 & -16;
        iValue -= getSizeOfBoneWeightsBuffer(numBonesIn);
        iValue += getSizeOfBoneWeightsBuffer(numBonesOut);
    }
    return iValue;
}

bool hkbGeneratorOutputUtils::isOutputPoseDense(float *output, int count) {
    for (int index = 0; index < count; ++index) {
        if (output[index] == 0.0f)
            return false;
    }
    return true;
}

void hkbGeneratorOutputUtils::fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal, const float *boneWeights,
    const hkQsTransformf *referencePose) {
    if (boneWeights[numPoseLocal] != 0.0f)
        return;
    if (!referencePose) {
        for (__int64 i = 0; i < numPoseLocal; ++i) {
            if (boneWeights[i] == 0.0f)
                poseLocal[i].setIdentity();
        }
    } else {
        for (__int64 j = 0; j < numPoseLocal; ++j) {
            if (boneWeights[j] == 0.0f)
                poseLocal[j] = referencePose[j];
        }
    }
}

int hkbGeneratorOutputUtils::getSizeOfBoneWeightsBuffer(int aiValue) {
    return static_cast<__int64>(aiValue + 1) * 4 + 15 & ~0xF;
}

int hkbGeneratorOutputUtils::getSizeOfPartitionInfoBuffer() {
    return 48;
}
