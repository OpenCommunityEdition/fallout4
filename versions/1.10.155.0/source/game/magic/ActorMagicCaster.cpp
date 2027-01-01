#include "game/magic/actormagiccaster.h"
#include "game/magic/actormagiccaster.local.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

namespace { extern ReticuleController reticuleController; }

namespace {

ClearControllerEnchantmentEffectsVisitor::ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *apController) :
                                                                                   pController(apController) {}

}  // namespace

void ActorMagicCaster::SaveReticuleController(BGSSaveGameBuffer *apSaveGameBuffer) {
    reticuleController.SaveGame(apSaveGameBuffer);
}

void ActorMagicCaster::LoadReticuleController(BGSLoadGameBuffer *apLoadGameBuffer) {
    reticuleController.LoadGame(apLoadGameBuffer);
}

void ActorMagicCaster::UpdateLight() {}
