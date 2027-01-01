#pragma once
#include "shared/ai/packagedata.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;
struct PACK_FOLLOW_DATA;

struct PACK_FOLLOW_DATA {
    float fTriggerRadius;  // 0x0
};

class TESFollowPackageData : public TESPackageData {
public:
    TESFollowPackageData(PACK_FOLLOW_DATA eFolData);
    TESFollowPackageData();
    virtual ~TESFollowPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    PackageLocation * pStartLocation;  // 0x8
    float fTriggerRadius;  // 0x10
};
