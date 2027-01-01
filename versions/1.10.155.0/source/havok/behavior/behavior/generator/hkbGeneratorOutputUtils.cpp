#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbGeneratorOutputUtils::normalizeTracksOnFraction(float afValue, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (afValue != 0.0f)
        scaleTracksOnFraction(1.0f / afValue, arHkbGeneratorOutput);
}

void hkbGeneratorOutputUtils::copyGeneratorOutput(const hkbGeneratorOutput &arHkbGeneratorOutput,
                                                  hkbGeneratorOutput &arHkbGeneratorOutput2) {
    copyTrackData(arHkbGeneratorOutput, arHkbGeneratorOutput2, true);
}

int hkbGeneratorOutputUtils::getSizeOfBoneWeightsBuffer(int aiValue) {
    return static_cast<__int64>(aiValue + 1) * 4 + 15 & ~0xF;
}

int hkbGeneratorOutputUtils::getSizeOfPartitionInfoBuffer() {
    return 48;
}
