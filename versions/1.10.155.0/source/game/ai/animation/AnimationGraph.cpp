#include "game/ai/animation/animationgraph.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

AnimationGraph::~AnimationGraph() {}

bool AnimationGraph::ProcessEvent(BGSActionData &arData) {
    TESObjectREFR *owner = arData.QRef();
    if (owner)
        return owner->NotifyAnimationGraph(arData.QAnimEvent());
    return false;
}
