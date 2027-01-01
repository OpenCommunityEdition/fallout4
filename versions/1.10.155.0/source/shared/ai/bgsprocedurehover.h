#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureHoverExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PathingRequest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];

class BGSProcedureHover : public BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes> {
public:
    BGSProcedureHover() {}
    virtual ~BGSProcedureHover() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual bool GetContinueWhenDone() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

class BGSProcedureHoverExecState : public BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    BGSProcedureHoverExecState();
    virtual ~BGSProcedureHoverExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arCleanUpContext);
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const IAIWorldLocation * pTargetLocation;  // 0x8
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x10
    bool bHasPathingRequest;  // 0x18
};
