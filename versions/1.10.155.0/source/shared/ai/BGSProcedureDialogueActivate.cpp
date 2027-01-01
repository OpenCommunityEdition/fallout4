#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bspathfinding/bspathingrequest.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\AI\\BGSProcedureDialogueActivate.cpp"

unsigned int BGSProcedureDialogueActivate::GetNumParamsExpected() const {
    return 3;
}

BGSProcedureDialogueActivateExecState::BGSProcedureDialogueActivateExecState() : pWaitLocation(0), pTargetTriggerLocation(0),
                                                                             fEventWaitTimer(-1.0f), pDialogueExecState(0),
                                                                             bHeadTrackTarget(false), bSceneRequested(false),
                                                                             bScenePlaying(false) {}

void BGSProcedureDialogueActivateExecState::Init(BSPointerHandle<Actor> ahActorToSpeakTo, bool abHeadTrackTarget) {
    hActorToSpeakTo = ahActorToSpeakTo;
    bHeadTrackTarget = abHeadTrackTarget;
    pDialogueExecState = 0;
    pWaitLocation = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactorToSpeakTo(ahActorToSpeakTo);
    if (spactorToSpeakTo) {
        AutoMemContext tempMemContext(MC_AI_PROCESS, true, BS_FILE, 668);
        NiPointer<TESObjectREFR> refPtr(spactorToSpeakTo);
        pWaitLocation = BGSAIWorldLocationRefRadius::Allocate(refPtr, 128.0f);
    }
}

BGSProcedureDialogueActivateExecState::~BGSProcedureDialogueActivateExecState() {
    BGSProcedureDialogueActivateExecState::RecycleChildren();
}

void BGSProcedureDialogueActivateExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *a = pWaitLocation;
    if (a)
        const_cast<IAIWorldLocation *>(a)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *b = pTargetTriggerLocation;
    if (b)
        const_cast<IAIWorldLocation *>(b)->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureDialogueActivateExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
}
