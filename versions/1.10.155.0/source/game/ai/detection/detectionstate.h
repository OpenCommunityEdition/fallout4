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
    int QDetectionLevel() const;
    int QVisualDetectionLevel() const;
    int QSoundDetectionLevel() const;
    DetectionLevels QDetectionLevels() const;
    DETECTION_TYPE QDetectionType() const;
    bool QLOS() const;
    bool Q360LOS() const;
    ACTOR_LOS_LOCATION QLOSLocation() const;
    AITimeStamp QLast360LOSTimeStamp() const;
    const NiPoint3 & QLast360LOSLocation() const { return Last360LOSLocation; }
    const NiPoint3 & QLastVisibleLocation() const { return LastVisibleLocation; }
    AITimeStamp QLastDetectedTimeStamp() const;
    const NiPoint3 & QLastDetectedLocation() const { return LastDetectedLocation; }
    AITimeStamp QDetectionRunTimeStamp() const;
    NiPoint3 QDetectedEventLocation() const;
    void SetDetectionData(DetectionLevels aDetectionLevel, DETECTION_TYPE aeDetectionType, bool abLOS, bool ab360LOS, ACTOR_LOS_LOCATION aeLOSLocation, const NiPoint3 & arTargetLocation, const NiPoint3 & arDetectedLocation, const NiPoint3 & arVisibleLocation);
    void SetDetectionTime(float afTime);
    void Clear();
    void Copy(const DetectionState * apState);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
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
