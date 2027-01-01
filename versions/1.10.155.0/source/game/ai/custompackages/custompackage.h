#pragma once
#include "game/ai/actorpackagedata.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/packagedefs.h"

class ActorPackageLoadFormBuffer;
class BGSSaveFormBuffer;
class IProcedureTreeExecState;
class TESPackage;

class CustomActorPackageData : public ActorPackageData {
public:
    CustomActorPackageData(TESPackage * apPackage);
    virtual ~CustomActorPackageData();
    virtual PTYPE GetPackageType() { return PTYPE_CUSTOM; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer * apCustomLoadGameBuffer);
    virtual void ResetPackData(TESPackage * apPack);
    BGSPackageDataList & QPackageData() { return PackageData; }
#ifdef BETAVERSION
    void RenderDebugInfo(IDebugText *apDebugText, Actor *apActor, TESForm *apParentForm, const BSTSmartPointer<BGSPackageDataNameMap> &arspNameMap) const;
#endif
    virtual IProcedureTreeExecState * GetProcedureExecState();
    virtual void SetProcedureExecState(IProcedureTreeExecState & apProcedureExecState);
    virtual void ClearProcedureExecState();
private:
    BGSPackageDataList PackageData;  // 0x8
    IProcedureTreeExecState * pProcedureExecState;  // 0x20
};
