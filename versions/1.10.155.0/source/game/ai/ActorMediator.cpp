#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "game/ai/actormediator.h"
#include "game/ai/animation/animationgraph.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace ActorStateManager { void SetStatesAfterAction(BGSActionData &arData, bool abAnimGraphStarted); }
namespace ActorStateManager { void SetStatesBeforeAction(BGSActionData &arData); }

#ifdef BETAVERSION
SettingT<INISettingCollection> sEventTraceActorID("sEventTraceActorID:Debug", "");
#endif

ActorMediator::~ActorMediator() {}

void ActorMediator::InitEventTraceActorID() {}

void ActorMediator::SetEventTraceActorID(unsigned int auiActorID) {}

bool ActorMediator::DoAction(BGSActionData &arData) {
    if (arData.QRef() && !arData.QRef()->HasAnimationGraphManager())
        return false;
    bool bvalid = DoActionGetEvent(arData);
    if (bvalid) {
        if (arData.QOnlyGet())
            arData.OnlyRun();
        else
            bvalid = DoActionRunEvent(arData);
    } else if (!arData.QOnlyGet()) {
        ActorStateManager::SetStatesBeforeAction(arData);
        ActorStateManager::SetStatesAfterAction(arData, false);
    }
    return bvalid;
}

bool ActorMediator::DoActionRunEvent(BGSActionData &arData) {
    bool brunAgain = false;
    if (BGSAnimationSequencer::EvaluateSequence(arData))
        brunAgain = arData.QResult() == 2;
    bool startedSyncScene = false;
    bool bretVal = BGSSynchronizedAnimationManager::QInstance().EvaluateAction(arData, startedSyncScene);
    ActorStateManager::SetStatesBeforeAction(arData);
    if (bretVal)
        bretVal = AnimationGraph::QInstance().ProcessEvent(arData);
    ActorStateManager::SetStatesAfterAction(arData, bretVal);
    if (startedSyncScene)
        BGSSynchronizedAnimationManager::QInstance().PostEvaluateAction(arData, bretVal);
    if (brunAgain) {
        arData.ClearGetRun();
        arData.ClearAnimEvent();
        return arData.DoIt();
    }
    return bretVal;
}

BSEventNotifyControl ActorMediator::ProcessEvent(const BSAnimationGraphEvent &arEvent, BSTEventSource<BSAnimationGraphEvent> *apSource) {
    BGSActionData *pTriggerNextAnim = BGSAnimationSequencer::TriggerNextAnim(arEvent, apSource);
    if (pTriggerNextAnim) {
        DoAction(*pTriggerNextAnim);
        delete pTriggerNextAnim;
    }
    if (pCallback)
        return pCallback(arEvent, apSource);
    return Continue;
}
