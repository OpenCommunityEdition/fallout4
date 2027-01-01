#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureDialogueActivateExecState;
class BGSProcedureDialogueExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSPathingRequest;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];

class BGSProcedureDialogueActivate : public BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes> {
public:
    BGSProcedureDialogueActivate() {}
    virtual ~BGSProcedureDialogueActivate() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    BGSProcedureDialogueActivateExecState();
    void Init(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActorToSpeakTo, bool abHeadTrackTarget);
    virtual ~BGSProcedureDialogueActivateExecState();
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    void Process(BGSProcessContext & arContext);
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const { return &TopicSelection; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    const IAIWorldLocation * pWaitLocation;  // 0x8
    const IAIWorldLocation * pTargetTriggerLocation;  // 0x10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;  // 0x20
    float fEventWaitTimer;  // 0x24
    BGSTopicSubtypeUnion TopicSelection;  // 0x28
    BGSProcedureDialogueExecState * pDialogueExecState;  // 0x30
    bool bHeadTrackTarget;  // 0x38
    bool bSceneRequested;  // 0x39
    bool bScenePlaying;  // 0x3a
};
