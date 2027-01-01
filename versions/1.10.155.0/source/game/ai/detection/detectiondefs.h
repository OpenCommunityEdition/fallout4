#pragma once
#include "game/ai/aitimer.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class DetectionLevels;

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE,
    DETECTION_PRIORITY_VERY_LOW,
    DETECTION_PRIORITY_LOW,
    DETECTION_PRIORITY_NORMAL,
    DETECTION_PRIORITY_HIGH,
    DETECTION_PRIORITY_CRITICAL,
    DETECTION_PRIORITY_COUNT,
};

class DetectionLevels {
public:
    DetectionLevels(int aiVisualLevel = -1000, int aiSoundLevel = -1000) : sVisualLevel(aiVisualLevel), sSoundLevel(aiSoundLevel) {}
    void Clear() {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }
    int QDetectionLevel() const { return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel; }
    int QVisualDetectionLevel() const { return sVisualLevel; }
    int QSoundDetectionLevel() const { return sSoundLevel; }
    void SetDetectionLevels(int aiVisualLevel, int aiSoundLevel) {
        sVisualLevel = aiVisualLevel;
        sSoundLevel = aiSoundLevel;
    }
    bool Merge(DetectionLevels aDetectionLevel);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    short sVisualLevel;  // 0x0
    short sSoundLevel;  // 0x2
};

struct DetectionFormulaData {
    DetectionFormulaData();
    ACTOR_LOS_LOCATION eLOSLocation;  // 0x0
    AITimeStamp fTimeStamp;  // 0x4
    int iAmbush;  // 0x8
    int iTargetRaceSize;  // 0xc
    int iTargetActionSound;  // 0x10
    float fLightLevel;  // 0x14
    float fModifiedLightLevel;  // 0x18
    float fVisualDetectionDistance;  // 0x1c
    float fSoundDetectionDistance;  // 0x20
    float fPerception;  // 0x24
    float fBasePerception;  // 0x28
    float fBlindness;  // 0x2c
    float fDeafness;  // 0x30
    float fTargetDistance;  // 0x34
    float fTargetAngle;  // 0x38
    float fTargetVerticalAngle;  // 0x3c
    float fTargetAgility;  // 0x40
    float fTargetSneakSkill;  // 0x44
    float fTargetBaseStealth;  // 0x48
    float fTargetEquippedWeight;  // 0x4c
    float fTargetMovementNoiseMult;  // 0x50
    float fTargetStealth;  // 0x54
    float fTargetVisibility;  // 0x58
    float fVisualDetectionLevel;  // 0x5c
    float fSoundDetectionLevel;  // 0x60
    bool bLOS;  // 0x64
    bool b360LOS;  // 0x65
    bool bExterior;  // 0x66
    bool bAlert;  // 0x67
    bool bSleeping;  // 0x68
    bool bNightEye;  // 0x69
    bool bTargetMoving;  // 0x6a
    bool bTargetRunning;  // 0x6b
    bool bTargetSneaking;  // 0x6c
    bool bTargetInvisible;  // 0x6d
    bool bTargetInCover;  // 0x6e
    bool bTargetObserved;  // 0x6f
    bool bCombatTarget;  // 0x70
    bool bFlying;  // 0x71
};

extern float fPriorityThresholds[][2];

inline float GetDetectionPriorityThreshold(DETECTION_PRIORITY aePriority) {
    return fPriorityThresholds[aePriority][1];
}

struct DetectionData : public DetectionFormulaData {
    DetectionData();
    NiPoint3 DetectedLocation;  // 0x74
    DetectionLevels DetectionLevel;  // 0x80
    DETECTION_TYPE eDetectionType;  // 0x84
};
