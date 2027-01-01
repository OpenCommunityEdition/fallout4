#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsdeferredpathhelper.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureActivateExecState;
class BGSProcedureBase;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSPathingRequest;
class CustomActorPackageData;
class IAITarget;
class IAIWorldLocation;
class IProcedureTreeExecState;
class TESBoundObject;
class TESObjectREFR;
struct TESFurnitureEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace AttachReference { struct Event; }

extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];

class BGSProcedureActivate : public BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes> {
public:
    BGSProcedureActivate() {}
    virtual ~BGSProcedureActivate() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureActivateExecState : public BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>, public BSTEventSink<AttachReference::Event>, public BSTEventSink<TESFurnitureEvent> {
public:
    struct ActivationCompletionInfo {
        enum TYPE {
            COMPLETION_ATTACH,
            COMPLETION_FURNITURE,
        };
        ActivationCompletionInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, BGSProcedureActivateExecState::ActivationCompletionInfo::TYPE aeType)
            : hActor(ahActor), hTarget(ahTarget), eType(aeType) {}
        ActivationCompletionInfo()
            : hActor(BSUntypedPointerHandle<21, 5>::hNull), hTarget(BSUntypedPointerHandle<21, 5>::hNull), eType(COMPLETION_ATTACH) {}
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x4
        BGSProcedureActivateExecState::ActivationCompletionInfo::TYPE eType;  // 0x8
    };
    BGSProcedureActivateExecState();
    void Init(BGSProcessContext & arContext, IAITarget * apActivateItem, int aiNumToActivate, TESBoundObject * apAcquireObject);
    void Init(IAITarget * apActivateItem, int aiNumToActivate, TESBoundObject * apAcquireObject, const IAIWorldLocation * apLocation, bool abLocationIsExactForFurniture);
    virtual ~BGSProcedureActivateExecState();
    virtual void RecycleChildren();
    void Process(BGSProcessContext & arContext);
    void SetExternalTarget(IAITarget * apTarget);
    void SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arNewPath);
    void GetPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequestOut);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    void SetLocationFromTarget(BGSProcessContext & arContext);
    void AdvanceToNextTargetOrSetProcedureComplete(BGSProcessContext & arContext);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AttachReference::Event &, BSTEventSource<AttachReference::Event> *);
    BGSDeferredPathHelper DeferredPathHelper;  // 0x18
    IAITarget * pActivateItem;  // 0x30
    TESBoundObject * pActivateObject;  // 0x38
    const IAIWorldLocation * pLocation;  // 0x40
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x48
    BGSProcedureActivateExecState::ActivationCompletionInfo * pCompletionInfo;  // 0x50
    int iNumToActivate;  // 0x58
    float fActivateAnimTimer;  // 0x5c
    bool bActivateAnim;  // 0x60
    bool bLocationIsExactForFurniture;  // 0x61
    bool bCheckedIfCanMaintainSpeedAtGoal;  // 0x62
    bool bWalkingEnterFailed;  // 0x63
    bool bFailedPathingToFurniture;  // 0x64
};
