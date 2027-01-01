#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"

namespace AnimationGraphData { struct WeightedClipData; }

namespace AnimationGraphData {

struct WeightedClipData {
    WeightedClipData(const AnimationGraphData::WeightedClipData & arCopyClip) :
        ulIdentifier(arCopyClip.ulIdentifier),
        ClipGeneratorName(arCopyClip.ClipGeneratorName),
        AnimationFilename(arCopyClip.AnimationFilename),
        fPlaybackSpeed(arCopyClip.fPlaybackSpeed),
        fWeight(arCopyClip.fWeight),
        fMotionWeight(arCopyClip.fMotionWeight),
        fTime(arCopyClip.fTime),
        bMirroredAnimation(arCopyClip.bMirroredAnimation),
        bClipInvalid(arCopyClip.bClipInvalid),
        bDynamicallyLoaded(arCopyClip.bDynamicallyLoaded) {
    }
    WeightedClipData(const SubgraphIdentifier & arulIdentifier, const char * apClipGeneratorName, const char * apAnimationFilename, float afPlaybackSpeed, float afWeight, float afMotionWeight, float afTime, bool abMirrored, bool abClipInvalid, bool abDynamicallyLoaded) :
        ulIdentifier(arulIdentifier),
        ClipGeneratorName(apClipGeneratorName),
        AnimationFilename(apAnimationFilename),
        fPlaybackSpeed(afPlaybackSpeed),
        fWeight(afWeight),
        fMotionWeight(afMotionWeight),
        fTime(afTime),
        bMirroredAnimation(abMirrored),
        bClipInvalid(abClipInvalid),
        bDynamicallyLoaded(abDynamicallyLoaded) {
    }
    WeightedClipData();
    AnimationGraphData::WeightedClipData & operator=(const AnimationGraphData::WeightedClipData &);
    SubgraphIdentifier ulIdentifier;  // 0x0
    BSFixedString ClipGeneratorName;  // 0x8
    BSFixedString AnimationFilename;  // 0x10
    float fPlaybackSpeed;  // 0x18
    float fWeight;  // 0x1c
    float fMotionWeight;  // 0x20
    float fTime;  // 0x24
    bool bMirroredAnimation;  // 0x28
    bool bClipInvalid;  // 0x29
    bool bDynamicallyLoaded;  // 0x2a
};

}  // namespace AnimationGraphData
