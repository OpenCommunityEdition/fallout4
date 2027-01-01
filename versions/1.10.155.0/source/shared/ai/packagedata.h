#pragma once

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
class TESPackageData;

class TESPackageData {
public:
    virtual ~TESPackageData() {}
    virtual void Copy(TESPackageData *, TESForm *) {}
    virtual bool Compare(TESPackageData *) { return true; }
    virtual void InitItem(TESForm *) {}
    virtual void SaveGame(BGSSaveFormBuffer *) {}
    virtual void LoadGame(BGSLoadFormBuffer *) {}
    TESPackageData() {}
};
