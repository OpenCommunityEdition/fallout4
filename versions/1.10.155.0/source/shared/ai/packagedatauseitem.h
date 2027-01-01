#pragma once
#include "shared/ai/packagedata.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;

class TESUseItemPackageData : public TESPackageData {
public:
    TESUseItemPackageData();
    virtual ~TESUseItemPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    PackageLocation * pSearchLocation;  // 0x8
};
