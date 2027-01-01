#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureWanderExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PathingRequest;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

class BGSProcedureWander : public BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> {
public:
    BGSProcedureWander() {}
    virtual ~BGSProcedureWander() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureWanderExecState : public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState> {
public:
    BGSProcedureWanderExecState();
    void SetTimeRemaining(float afTime);
    void Process(BGSProcessContext & arContext, bool abRideHorse);
    virtual ~BGSProcedureWanderExecState();
    virtual void RecycleChildren();
    void Init(TESObjectREFR * apRef, bool abPreferredOnly, float afMinDist, float afMaxDist);
    void Init(const IAIWorldLocation * apLocation, bool abPreferredOnly, float afMinDist);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext & arContext, bool abRideHorse);
    void ProcessLow(BGSProcessContext & arContext, bool abRideHorse);
    const IAIWorldLocation * pLocation;  // 0x8
    AITimeStamp fDelayTimer;  // 0x10
    float fMinDist;  // 0x14
    int FramesWaitedForSuccess;  // 0x18
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x20
    bool bPreferredOnly;  // 0x28
};
