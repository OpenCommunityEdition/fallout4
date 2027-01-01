#pragma once
#include "shared/ai/packagedata.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;
class TESTopic;
struct PACK_DIALOGUE_DATA;

struct PACK_DIALOGUE_DATA {
    float fFov;  // 0x0
    unsigned int iTopicID;  // 0x4
    bool bNOHeadtracking;  // 0x8
    bool bDoNotControlTarget;  // 0x9
    bool bSpeakerMoveTalk;  // 0xa
    float fDistanceStartTalking;  // 0xc
    bool bSayTo;  // 0x10
    PDIAL_TRIGGER_TYPE eTriggerType;  // 0x14
};

class TESDialoguePackageData : public TESPackageData {
public:
    TESDialoguePackageData(PACK_DIALOGUE_DATA eDialData);
    TESDialoguePackageData();
    virtual ~TESDialoguePackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm * apOwner);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    float fFov;  // 0x8
    TESTopic * ptopic;  // 0x10
    PackageLocation * pTargetLocation;  // 0x18
    bool bNOHeadtracking;  // 0x20
    bool bDoNotControlTarget;  // 0x21
    bool bSpeakerMoveTalk;  // 0x22
    float fDistanceStartTalking;  // 0x24
    bool bSayTo;  // 0x28
    PDIAL_TRIGGER_TYPE eTriggerType;  // 0x2c
};
