#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkworld.h"
#include "game/ai/bgsplayerevents.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tempeffects/bsterraineffect.local.h"

namespace {

void PhysicsWorldHandler::RemoveFromWorld(NiAVObject &arObject) {
    if (spWorld)
        bhkWorld::RemoveObjects(&arObject, true, false);
}

}  // namespace

EffectBoneFunctor::EffectBoneFunctor(BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> &arTerrainAdjustmentsA,
                                     BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> &arDynamicAdjustmentsA) :
                                     rTerrainAdjustmentsA(arTerrainAdjustmentsA), rDynamicAdjustmentsA(arDynamicAdjustmentsA) {}

bool BSTerrainEffect::GetManagerHandlesSaveLoad() const {
    return bInitialized;
}

BSEventNotifyControl BSTerrainEffect::ProcessEvent(const PositionPlayerEvent &arPositionPlayerEvent,
                                                   BSTEventSource<PositionPlayerEvent> *apTEventSource) {
    if (arPositionPlayerEvent.QType() == PositionPlayerEvent::PRE_POSITION_PLAYER)
        bInitialized = false;
    return Continue;
}
