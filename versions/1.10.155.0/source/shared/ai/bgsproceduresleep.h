#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureActivateExecState;
class BGSProcedureBase;
class BGSProcedureSitSleepExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSPathingRequest;
class CustomActorPackageData;
class IAITarget;
class IProcedureTreeExecState;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

extern const BGSProcedureParamInfo kProcedureSitParamTypes[];

class BGSProcedureSit : public BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    BGSProcedureSit() {}
    virtual ~BGSProcedureSit() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual bool GetContinueWhenDone() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];

class BGSProcedureSleep : public BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes> {
public:
    BGSProcedureSleep() {}
    virtual ~BGSProcedureSleep() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual bool GetContinueWhenDone() const;
    virtual void Process(BGSProcessContext & arContext) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    static void InitSDM();
};

class BGSProcedureSitSleepExecState : public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    BGSProcedureSitSleepExecState();
    void InitSit(IAITarget * apFurniture);
    void InitSleep(IAITarget * apFurniture);
    void SetExternalTarget(IAITarget * apFurniture);
    void SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arNewPath);
    virtual ~BGSProcedureSitSleepExecState();
    virtual void RecycleChildren();
    void Process(BGSProcessContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    void ProcessActivate(BGSProcessContext & arContext);
    IAITarget * pFurniture;  // 0x8
    BGSProcedureActivateExecState * pActivateExecState;  // 0x10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x18
    bool bSleep;  // 0x20
    bool bIgnoreReservations;  // 0x21
};
