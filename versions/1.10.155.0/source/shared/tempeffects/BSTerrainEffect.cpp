#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkworld.h"
#include "game/ai/bgsplayerevents.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/fileio/tes.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tempeffects/bsterraineffect.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TempEffects\\BSTerrainEffect.cpp"
extern TES *tes;

namespace {

ConcreteTempEffectFactory<BSTerrainEffect, 0> sBSTerrainEffectFactory;

void PhysicsWorldHandler::RemoveFromWorld(NiAVObject &arObject) {
    if (spWorld)
        bhkWorld::RemoveObjects(&arObject, true, false);
}

}  // namespace

void BSTerrainEffect::BoneAdjustment::SampleHeight(float afModelBaseHeight) {
    BSASSERT(154, pBone != 0, "BoneAdjustments should never contain a null bone pointer");
    float fValue;
    tes->GetLandHeight(pBone->GetWorldTransform().m_Translate, fValue);
    fZOffset = fValue - afModelBaseHeight;
}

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
