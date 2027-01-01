#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureEatExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IProcedureTreeExecState;
class TESBoundObject;

extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

class BGSProcedureEat : public BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes> {
public:
    BGSProcedureEat() {}
    virtual ~BGSProcedureEat() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const { return false; }
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureEatExecState : public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    BGSProcedureEatExecState() : pTargetFoodObject(0), uiTargetFoodType(0), bAteRealFood(false), bCreateFakeFood(true) {}
    virtual ~BGSProcedureEatExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    void Init(bool abCreateFakeFood);
    void Process(BGSProcessContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessActivate(BGSProcessContext &);
    TESBoundObject * pTargetFoodObject;  // 0x8
    unsigned int uiTargetFoodType;  // 0x10
    bool bAteRealFood;  // 0x14
    bool bCreateFakeFood;  // 0x15
};
