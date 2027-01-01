#pragma once
#include "shared/ai/packagedata.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;

class TESAmbushPackageData : public TESPackageData {
public:
    TESAmbushPackageData();
    virtual ~TESAmbushPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    PackageLocation * pAmbushLocation;  // 0x8
};
