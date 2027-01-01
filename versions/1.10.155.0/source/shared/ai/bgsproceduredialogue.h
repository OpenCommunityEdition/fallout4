#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureDialogueExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IProcedureTreeExecState;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];

class BGSProcedureDialogue : public BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes> {
public:
    BGSProcedureDialogue() {}
    virtual ~BGSProcedureDialogue() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureDialogueExecState : public BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState> {
public:
    BGSProcedureDialogueExecState()
        : fEventWaitTimer(0.0f), hInitiatingActor(BSUntypedPointerHandle<21, 5>::hNull),
          hTargetActor(BSUntypedPointerHandle<21, 5>::hNull), bCompleted(false) {}
    virtual ~BGSProcedureDialogueExecState();
    virtual void RecycleChildren();
    void Process(BGSProcessContext & arContext);
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const { return &TopicSelection; }
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    float fEventWaitTimer;  // 0x8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hInitiatingActor;  // 0xc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;  // 0x10
    BGSTopicSubtypeUnion TopicSelection;  // 0x14
    bool bCompleted;  // 0x1c
};
