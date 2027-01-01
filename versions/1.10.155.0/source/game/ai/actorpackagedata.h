#pragma once
#include "shared/ai/packagedefs.h"

class ActorPackageData;
class ActorPackageLoadFormBuffer;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IProcedureTreeExecState;
class TESPackage;

class ActorPackageData {
public:
    virtual ~ActorPackageData();
    virtual PTYPE GetPackageType() = 0;
    virtual IProcedureTreeExecState * GetProcedureExecState() { return 0; }
    virtual void SetProcedureExecState(IProcedureTreeExecState &) {}
    virtual void ClearProcedureExecState() {}
    virtual void SaveGame(BGSSaveFormBuffer *) = 0;
    virtual void LoadGame(ActorPackageLoadFormBuffer *) = 0;
    virtual void InitLoadGame(ActorPackageLoadFormBuffer *) {}
    virtual void ResetPackData(TESPackage *) {}
protected:
    ActorPackageData() {}
public:
    static ActorPackageData * CreateActorPackageData(TESPackage * apPack);
    static ActorPackageData * CreateActorPackageDataFromType(PTYPE aeType);
};

class ActorPackageLoadFormBuffer {
    ActorPackageLoadFormBuffer();
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer * apBuffer, TESPackage * apPackage);
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer * apBuffer);
    operator BGSLoadFormBuffer *();
    BGSLoadFormBuffer * pBuffer;  // 0x0
    TESPackage * pPackage;  // 0x8
};
