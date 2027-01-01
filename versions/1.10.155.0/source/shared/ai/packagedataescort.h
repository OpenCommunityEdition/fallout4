#pragma once
#include "shared/ai/packagedata.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;
struct PACK_ESCORT_DATA;

struct PACK_ESCORT_DATA {
    int iFollowPackRadius;  // 0x0
};

class TESEscortPackageData : public TESPackageData {
public:
    TESEscortPackageData(PACK_ESCORT_DATA & aEscData);
    TESEscortPackageData();
    virtual ~TESEscortPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    PackageLocation * pSearchLocation;  // 0x8
    int iFollowPackRadius;  // 0x10
};
