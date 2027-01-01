#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class DetectionState;

class DetectionState : public NiRefObject {
public:
    DetectionState();
    virtual ~DetectionState();
    int QDetectionLevel() const { return DetectionLevel.QDetectionLevel(); }
    int QVisualDetectionLevel() const { return DetectionLevel.QVisualDetectionLevel(); }
    int QSoundDetectionLevel() const { return DetectionLevel.QSoundDetectionLevel(); }
    DetectionLevels QDetectionLevels() const { return DetectionLevel; }
    DETECTION_TYPE QDetectionType() const { return static_cast<DETECTION_TYPE>(nDetectionType); }
    bool QLOS() const { return bLOS != 0; }
    bool Q360LOS() const { return b360LOS != 0; }
    ACTOR_LOS_LOCATION QLOSLocation() const { return static_cast<ACTOR_LOS_LOCATION>(nLOSLocation); }
    AITimeStamp QLast360LOSTimeStamp() const { return fLast360LOSTimeStamp; }
    const NiPoint3 & QLast360LOSLocation() const { return Last360LOSLocation; }
    const NiPoint3 & QLastVisibleLocation() const { return LastVisibleLocation; }
    AITimeStamp QLastDetectedTimeStamp() const { return fLastDetectedTimeStamp; }
    const NiPoint3 & QLastDetectedLocation() const { return LastDetectedLocation; }
    AITimeStamp QDetectionRunTimeStamp() const { return fDetectionRunTimeStamp; }
    NiPoint3 QDetectedEventLocation() const { return DetectedEventLocation; }
    void SetDetectionData(DetectionLevels aDetectionLevel, DETECTION_TYPE aeDetectionType, bool abLOS, bool ab360LOS, ACTOR_LOS_LOCATION aeLOSLocation, const NiPoint3 & arTargetLocation, const NiPoint3 & arDetectedLocation, const NiPoint3 & arVisibleLocation);
    void SetDetectionTime(float afTime) { fDetectionRunTimeStamp = afTime; }
#ifdef BETAVERSION
    void SetDebugDetectionData(const DetectionFormulaData &arData) { DetectionStats = arData; }
#endif
    void Clear();
    void Copy(const DetectionState * apState);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
#ifdef BETAVERSION
public:
    DetectionFormulaData DetectionStats;  // 0x10
protected:
#endif
    NiPoint3 Last360LOSLocation;  // 0x10
    NiPoint3 LastVisibleLocation;  // 0x1c
    NiPoint3 LastDetectedLocation;  // 0x28
    NiPoint3 DetectedEventLocation;  // 0x34
    AITimeStamp fLast360LOSTimeStamp;  // 0x40
    AITimeStamp fLastDetectedTimeStamp;  // 0x44
    AITimeStamp fDetectionRunTimeStamp;  // 0x48
    DetectionLevels DetectionLevel;  // 0x4c
    unsigned int nDetectionType : 2;  // 0x50
    unsigned int bLOS : 1;  // 0x50
    unsigned int b360LOS : 1;  // 0x50
    unsigned int nLOSLocation : 3;  // 0x50
};
