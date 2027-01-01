#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureTravelExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class IProcedureTreeExecState;
class PathingRequest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];

class BGSProcedureTravel : public BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes> {
public:
    BGSProcedureTravel() {}
    virtual ~BGSProcedureTravel() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual bool GetContinueWhenDone() const;
    static void InitSDM();
};

class BGSProcedureTravelExecState : public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    BGSProcedureTravelExecState();
    virtual ~BGSProcedureTravelExecState();
    virtual void RecycleChildren();
    void Init(const IAIWorldLocation * apDestination);
    void Process(BGSProcessContext & arContext, bool abRideHorse);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext & arContext, bool abRideHorse);
    void ProcessNonHighFlight(BGSProcessContext & arContext);
    void ProcessMiddleHigh(BGSProcessContext & arContext, bool abRideHorse);
    void ProcessLow(BGSProcessContext & arContext, bool abRideHorse);
    void UpdateActorSpeed(BGSProcessContext & arContext, float afRadius);
    bool GetUseSoftRadius() const;
    const IAIWorldLocation * pDestination;  // 0x8
    const IPackageDataAIWorldLocationHandle * pPackLocData;  // 0x10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x18
    bool bNewPackage;  // 0x20
    bool bDoneClothesChange;  // 0x21
    bool bPreferPreferredPath;  // 0x22
    bool bAtDestination;  // 0x23
    bool bForceSoftRadius;  // 0x24
    bool bForceHardRadius;  // 0x25
    bool bIgnoreHeading;  // 0x26
    bool bSearchForLandingSite;  // 0x27
    bool bAllowWarpingInDialogue;  // 0x28
    bool bTriggeredLandingProcedure;  // 0x29
};
