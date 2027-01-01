#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
struct BSTObjectArenaScrapAlloc;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BShkbUtils { struct ClipGeneratorSaveData; struct DataToLoad; struct DataToSave; struct SavedActiveTransitionInfo; struct SavedDirectAtModifierData; struct SavedIntervalTransitionInfo; struct SavedLayerData; struct SavedLayerGeneratorData; struct SavedLookAtModifierBoneData; struct SavedLookAtModifierData; struct SavedManualSelectorGeneratorData; struct SavedPoseMatchingGenData; struct SavedStateMachineData; struct SavedSyncClipGenData; struct SavedTweenerModifierData; }

namespace BShkbUtils {

struct SavedActiveTransitionInfo {
    SavedActiveTransitionInfo();
    SubgraphIdentifier StateMachineTransitionHeldIdentifier;  // 0x0
    BSFixedString FromStateName;  // 0x8
    SubgraphIdentifier FromStateIdentifier;  // 0x10
    BSFixedString ToStateName;  // 0x18
    SubgraphIdentifier ToStateIdentifier;  // 0x20
    BSFixedString StateMachineTransitionHeldName;  // 0x28
    BSFixedString EventName;  // 0x30
    int iToStateID;  // 0x38
    float TimeInTransition;  // 0x3c
    short sStateMachineTransitionHeldID;  // 0x40
    unsigned short usTransitionIndex;  // 0x42
    short sFromStateIndex;  // 0x44
    bool bGlobalTransition;  // 0x46
    bool bApplySelfTransition;  // 0x47
};

struct SavedIntervalTransitionInfo {
    BSFixedString ToStateName;  // 0x0
    BSFixedString EventName;  // 0x8
    bool bWildcardTransition;  // 0x10
    bool bInsideInitiateInterval;  // 0x11
    bool bInsideTriggerInterval;  // 0x12
};

struct SavedStateMachineData {
    SavedStateMachineData(const char * apActiveStateName, const SubgraphIdentifier & arIdentifierC, int aiActiveStateID, unsigned int auiActiveTransitionInfoArrayIndex, unsigned int auiNumActiveTransitions, unsigned int auiIntervalTransitionInfoArrayIndex, unsigned int auiNumIntervalTransitions);
    SavedStateMachineData();
    BSFixedString ActiveStateName;  // 0x0
    SubgraphIdentifier ActiveSubgraphIdentifier;  // 0x8
    int iActiveStateID;  // 0x10
    unsigned short usActiveTransitionInfoArrayIndex;  // 0x14
    unsigned short usNumActiveTransitions;  // 0x16
    unsigned short usIntervalTransitionInfoArrayIndex;  // 0x18
    unsigned short usNumIntervalTransitions;  // 0x1a
};

struct ClipGeneratorSaveData {
    ClipGeneratorSaveData(const BSFixedString & arAnimationFilename, float afClipLocalTime);
    ClipGeneratorSaveData();
    BSFixedString sAnimationFileName;  // 0x0
    float fClipLocalTime;  // 0x8
};

struct SavedHavokVectorData {
    SavedHavokVectorData(const hkVector4f & arVector);
    SavedHavokVectorData();
    void SetVector(const hkVector4f & arSource);
    void GetVector(hkVector4f & arDest) const;
    char VectorData[16];  // 0x0
};

struct SavedHavokQuaternionData {
    SavedHavokQuaternionData(const hkQuaternionf & arQuaternion);
    SavedHavokQuaternionData();
    void SetQuaternion(const hkQuaternionf & arSource);
    void GetQuaternion(hkQuaternionf & arDest) const;
    char QuaternionData[16];  // 0x0
};

struct SavedHavokQsTransformData {
    SavedHavokQsTransformData(const hkQsTransformf & arTransform);
    SavedHavokQsTransformData();
    void SetTransform(const hkQsTransformf & arSource);
    void GetTransform(hkQsTransformf & arDest) const;
    char TransformData[48];  // 0x0
};

struct SavedLookAtModifierBoneData {
    SavedLookAtModifierBoneData(const hkVector4f & arCurrentFwdAxisLSC, const hkQuaternionf & arCurrentRotMSC, const float afCurrentGainC, const float afDefaultOffsetFwdC, const float afDefaultOffsetVertC, const hkQsTransformf & arCustomRefTransformMSC, const hkQsTransformf & arCustomRefTransformLSC, const float afCustomOffsetFwdC, const float afCustomOffsetVertC, const hkQsTransformf & arCurrentRefTransformMSC, const hkQsTransformf & arCurrentRefTransformLSC, const float afCurrentOffsetFwdC, const float afCurrentOffsetVertC);
    SavedLookAtModifierBoneData();
    BShkbUtils::SavedHavokVectorData CurrentFwdAxisLS;  // 0x0
    BShkbUtils::SavedHavokQuaternionData CurrentRotMS;  // 0x10
    float fCurrentGain;  // 0x20
    float fDefaultOffsetFwd;  // 0x24
    float fDefaultOffsetVert;  // 0x28
    BShkbUtils::SavedHavokQsTransformData CustomRefTransformMS;  // 0x2c
    BShkbUtils::SavedHavokQsTransformData CustomRefTransformLS;  // 0x5c
    float fCustomOffsetFwd;  // 0x8c
    float fCustomOffsetVert;  // 0x90
    BShkbUtils::SavedHavokQsTransformData CurrentRefTransformMS;  // 0x94
    BShkbUtils::SavedHavokQsTransformData CurrentRefTransformLS;  // 0xc4
    float fCurrentOffsetFwd;  // 0xf4
    float fCurrentOffsetVert;  // 0xf8
};

struct SavedLookAtModifierData {
    SavedLookAtModifierData(const bool abPrevLookAtTargetC, const bool abTargetOutsideLimitsPrevC, const bool abUseCustomRefPoseC, const float afRefPoseGainC, const bool abSnapToTargetC, const BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData> & arBonesArray, const BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData> & arEyeBonesArray);
    SavedLookAtModifierData();
    const BShkbUtils::SavedLookAtModifierData & operator=(const BShkbUtils::SavedLookAtModifierData & arSaved);
    bool bPrevLookAtTarget;  // 0x0
    bool bTargetOutsideLimitsPrev;  // 0x1
    bool bUseCustomRefPose;  // 0x2
    float fRefPoseGain;  // 0x4
    bool bSnapToTarget;  // 0x8
    BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData> bonesA;  // 0x10
    BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData> eyeBonesA;  // 0x30
};

struct SavedTweenerModifierData {
    SavedTweenerModifierData(hkQsTransformf &, float, float);
    SavedTweenerModifierData();
    BShkbUtils::SavedHavokQsTransformData CurrentTransform;  // 0x0
    BShkbUtils::SavedHavokQsTransformData StartTransform;  // 0x30
    float fDuration;  // 0x60
    float fTime;  // 0x64
};

struct SavedSyncClipGenData {
    SavedSyncClipGenData(const hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &, float, bool, bool);
    SavedSyncClipGenData();
    BShkbUtils::SavedHavokQsTransformData StartWS;  // 0x0
    BShkbUtils::SavedHavokQsTransformData StartMS;  // 0x30
    BShkbUtils::SavedHavokQsTransformData EndWS;  // 0x60
    float fCurrentLerp;  // 0x90
    bool bLeadChar;  // 0x94
    bool bAtMark;  // 0x95
};

struct SavedPoseMatchingGenData {
    SavedPoseMatchingGenData(int aiCurrentMatch, int aiBestMatch, float afTimeSinceBetterMatch, float afError, short asMode, bool abResetCurrentMatchLocalTime);
    SavedPoseMatchingGenData();
    int iCurrentMatch;  // 0x0
    int iBestMatch;  // 0x4
    float fTimeSinceBetterMatch;  // 0x8
    float fError;  // 0xc
    short sMode;  // 0x10
    bool bResetCurrentMatchLocalTime;  // 0x12
};

struct SavedDirectAtModifierData {
    SavedDirectAtModifierData(const bool abFirstModifyC, const float afHeadingOffsetC, const float afPitchOffsetC, const bool abUseSourceBonePoseCaptureC, const float afSourceBonePoseGainC, const hkQsTransformf & arSourceBonePoseCaptureC, const hkQsTransformf & arSourceBonePoseC, const hkVector4f & arSourceBoneDirWSC, const bool aSnapToTarget);
    SavedDirectAtModifierData();
    bool bFirstModify;  // 0x0
    float fHeadingOffset;  // 0x4
    float fPitchOffset;  // 0x8
    bool bUseSourceBonePoseCapture;  // 0xc
    float fSourceBonePoseGain;  // 0x10
    BShkbUtils::SavedHavokQsTransformData SourceBonePoseCapture;  // 0x14
    BShkbUtils::SavedHavokQsTransformData SourceBonePose;  // 0x44
    BShkbUtils::SavedHavokVectorData SourceBoneDirWS;  // 0x74
    bool SnapToTarget;  // 0x84
};

struct SavedLayerData {
    SavedLayerData(const BSFixedString & arLayersGeneratorName, float aOnFraction, unsigned char aFadingState);
    SavedLayerData();
    BSFixedString LayersGeneratorName;  // 0x0
    float OnFraction;  // 0x8
    unsigned char FadingState;  // 0xc
};

struct SavedLayerGeneratorData {
    SavedLayerGeneratorData(unsigned int aLayerStartIndex, unsigned int aNumberOfLayers);
    SavedLayerGeneratorData();
    unsigned int LayerStartIndex;  // 0x0
    unsigned int NumberOfLayers;  // 0x4
};

struct SavedManualSelectorGeneratorData {
    SavedManualSelectorGeneratorData(const BSFixedString & arCurrentGeneratorName, short aCurrentGeneratorIndex, unsigned int aActiveTransitionInfoArrayIndex, unsigned int aNumActiveTransitions);
    SavedManualSelectorGeneratorData();
    BSFixedString CurrentGeneratorName;  // 0x0
    short CurrentGeneratorIndex;  // 0x8
    unsigned short ActiveTransitionInfoArrayIndex;  // 0xa
    unsigned short NumActiveTransitions;  // 0xc
};

struct DataToSave {
    DataToSave(const BShkbUtils::DataToSave &);
    DataToSave();
    BShkbUtils::DataToSave & operator=(const BShkbUtils::DataToSave &);
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32> StateMachineData;  // 0x0
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32> ClipData;  // 0x40
    BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> GamebryoSequenceData;  // 0x80
    BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> EventDrivenModifierData;  // 0xc0
    BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32> ActiveTransitionDataA;  // 0x100
    BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32> IntervalTransitionDataA;  // 0x140
    BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> TimerModifierData;  // 0x180
    BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> LimbIKModifierData;  // 0x1c0
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32> LookAtModifierData;  // 0x200
    BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> PassByTargetTriggerModifierData;  // 0x240
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32> TweenerModifierData;  // 0x280
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedSyncClipGenData>, BSTObjectArenaScrapAlloc, 32> SyncClipGeneratorData;  // 0x2c0
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32> PoseMatchGeneratorData;  // 0x300
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32> DirectAtModifierData;  // 0x340
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32> LayerGeneratorData;  // 0x380
    BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32> LayerData;  // 0x3c0
    BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32> LimbCycleModifierData;  // 0x400
    BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32> ManualSelectorGeneratorData;  // 0x440
};

struct DataToLoad {
    DataToLoad(const BShkbUtils::DataToLoad &);
    DataToLoad(const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedStateMachineData> & arStateMachineData, const BSTScrapHashMap<BSFixedString, BShkbUtils::ClipGeneratorSaveData> & arClipData, const BSTScrapHashMap<BSFixedString, float> & arSequenceData, const BSTScrapHashMap<BSFixedString, bool> & arEventDrivenModifierData, const BSScrapArray<BShkbUtils::SavedActiveTransitionInfo> & arActiveTransitionDataA, const BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo> & arIntervalTransitionDataA, const BSTScrapHashMap<BSFixedString, float> & arTimerModifierData, const BSTScrapHashMap<BSFixedString, float> & arLimbIKModifierData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedLookAtModifierData> & arLookAtModifierData, const BSTScrapHashMap<BSFixedString, bool> & arPassByTargetTriggerModifierData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedTweenerModifierData> & arTweenerModifierData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedSyncClipGenData> & arSyncClipGeneratorData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedPoseMatchingGenData> & arPoseMatchGeneratorData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedDirectAtModifierData> & arDirectAtModifierData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedLayerGeneratorData> & arLayerGeneratorData, const BSScrapArray<BShkbUtils::SavedLayerData> & arLayerData, const BSTScrapHashMap<BSFixedString, short> & arLimbCycleData, const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData> & arManualSelectorData);
    BShkbUtils::DataToLoad & operator=(const BShkbUtils::DataToLoad &);
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedStateMachineData> & rStateMachineData;  // 0x0
    const BSTScrapHashMap<BSFixedString, BShkbUtils::ClipGeneratorSaveData> & rClipData;  // 0x8
    const BSTScrapHashMap<BSFixedString, float> & rSequenceData;  // 0x10
    const BSTScrapHashMap<BSFixedString, bool> & rEventDrivenModifierData;  // 0x18
    const BSScrapArray<BShkbUtils::SavedActiveTransitionInfo> & rActiveTransitionDataA;  // 0x20
    const BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo> & rIntervalTransitionDataA;  // 0x28
    const BSTScrapHashMap<BSFixedString, float> & rTimerModifierData;  // 0x30
    const BSTScrapHashMap<BSFixedString, float> & rLimbIKModifierData;  // 0x38
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedLookAtModifierData> & rLookAtModifierData;  // 0x40
    const BSTScrapHashMap<BSFixedString, bool> & rPassByTargetTriggerModifierData;  // 0x48
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedTweenerModifierData> & rTweenerModifierData;  // 0x50
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedSyncClipGenData> & rSyncClipGeneratorData;  // 0x58
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedPoseMatchingGenData> & rPoseMatchGeneratorData;  // 0x60
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedDirectAtModifierData> & rDirectAtModifierData;  // 0x68
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedLayerGeneratorData> & rLayerGeneratorData;  // 0x70
    const BSScrapArray<BShkbUtils::SavedLayerData> & rLayerData;  // 0x78
    const BSTScrapHashMap<BSFixedString, short> & rLimbCycleData;  // 0x80
    const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData> & rManualSelectorData;  // 0x88
};

}  // namespace BShkbUtils
