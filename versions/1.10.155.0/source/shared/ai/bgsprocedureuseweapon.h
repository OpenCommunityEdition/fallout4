#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureTravelExecState;
class BGSProcedureUseWeaponExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class TESBoundObject;
class TESObjectREFR;
class WeaponFiredEvent;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];

class BGSProcedureUseWeapon : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> {
public:
    BGSProcedureUseWeapon() {}
    virtual ~BGSProcedureUseWeapon() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent> {
public:
    BGSProcedureUseWeaponExecState();
    virtual ~BGSProcedureUseWeaponExecState();
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &, BSTEventSource<WeaponFiredEvent> *);
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    bool QInitialized() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const IAIWorldLocation * pLocation;  // 0x10
    const IAIWorldLocation * pTargetLocation;  // 0x18
    BGSProcedureTravelExecState * pTravelExecState;  // 0x20
    TESBoundObject * pWeaponObject;  // 0x28
    unsigned int uiWeaponType;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttacker;  // 0x34
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackTarget;  // 0x38
    unsigned int eUseWeaponStatus;  // 0x3c
    float fUseItemTimer;  // 0x40
    short sShotsToFire;  // 0x44
    short sShotsFired;  // 0x46
    short sVolleysFired;  // 0x48
    unsigned char ucPowerAttacks;  // 0x4a
    unsigned char ucNormalAttacks;  // 0x4b
};
