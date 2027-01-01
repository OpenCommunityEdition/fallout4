#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/magic/magicsystemdefs.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureTravelExecState;
class BGSProcedureUseMagicExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class MagicItem;
class TESObjectREFR;
struct TESSpellCastEvent;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];

class BGSProcedureUseMagic : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes> {
public:
    BGSProcedureUseMagic() {}
    virtual ~BGSProcedureUseMagic() {}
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

class BGSProcedureUseMagicExecState : public BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>, public BSTEventSink<TESSpellCastEvent> {
public:
    enum USEMAGIC_MOVEMENT_STATE {
        MOVING,
        WAITING_FOR_TARGET,
        AIMING,
        MOVEMENT_READY,
        NUM_MOVEMENT_STATES,
    };
    enum USEMAGIC_CASTING_STATE {
        SELECTING,
        EQUIPPING,
        CASTING_READY,
        CASTING,
        COOLDOWN,
        BEGIN_COOLDOWN,
        WAIT_FOR_CAST_SUCCESS,
        NUM_CASTING_STATES,
    };
    enum USEMAGIC_FAILURE_REASON {
        NOCAST_OK,
        NOCAST_MAGICKA,
        NOCAST_POWERUSED,
        NOCAST_RANGEDUNDERWATER,
        NOCAST_MULTIPLECAST,
        NUM_FAILURE_REASONS,
    };
    BGSProcedureUseMagicExecState();
    virtual ~BGSProcedureUseMagicExecState();
    virtual BSEventNotifyControl ProcessEvent(const TESSpellCastEvent &, BSTEventSource<TESSpellCastEvent> *);
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BGSProcedureUseMagicExecState::USEMAGIC_MOVEMENT_STATE eMovementState;  // 0x10
    BGSProcedureUseMagicExecState::USEMAGIC_CASTING_STATE eCastingState;  // 0x14
    BGSProcedureUseMagicExecState::USEMAGIC_FAILURE_REASON eCastFailureInfo;  // 0x18
    const IAIWorldLocation * pLocation;  // 0x20
    const IAIWorldLocation * pTargetLocation;  // 0x28
    BGSProcedureTravelExecState * pTravelExecState;  // 0x30
    MagicItem * pMagic;  // 0x38
    unsigned int uiSpellType;  // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x48
    MagicSystem::CastingSource eCastingSource;  // 0x4c
    short sSpellsToCast;  // 0x50
    float fTimer;  // 0x54
    float fMaxRange;  // 0x58
};
