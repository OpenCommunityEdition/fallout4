#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "game/ai/actormediator.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"

ActorMediator::~ActorMediator() {}

void ActorMediator::InitEventTraceActorID() {}

void ActorMediator::SetEventTraceActorID(unsigned int auiActorID) {}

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
