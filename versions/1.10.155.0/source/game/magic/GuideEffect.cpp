#include <float.h>
#include "bsmain/bspointerhandle.h"
#include "game/magic/guideeffect.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ClosestQuestTarget::ClosestQuestTarget() : pQuest(0), pTarget(0) {
    hTrackingRef = 0;
}

namespace {

FindNearestObjectiveFunctor::FindNearestObjectiveFunctor() : pClosestQuest(0), pClosestQuestTarget(0), fClosestDistance(FLT_MAX) {}

TESQuestTarget *FindNearestObjectiveFunctor::QClosestQuestTarget() const {
    return pClosestQuestTarget;
}

TESQuest *FindNearestObjectiveFunctor::QClosestQuest() const {
    return pClosestQuest;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FindNearestObjectiveFunctor::QClosestTrackingRef() const {
    return hClosestTrackingRef;
}

}  // namespace

void GuideEffect::Update(float afValue) {}
