#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/chainexplosion.h"
#include "game/ai/combat/chainexplosion.local.h"
#include "game/ai/combat/explosion.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta;

namespace {

ConcreteExplosionFactory<ChainExplosion, 1> sDefaultChainExplosionFactory;

void ReduceEffectiveness(ChainExplosion &arExplosion) {
    arExplosion.SetEffectiveness(arExplosion.QEffectiveness() - fMagicChainExplosionEffectivenessDelta.Float());
}

}  // namespace

void ChainExplosion::Initialize() {
    Explosion::Manager::QInstance().Add(this);
}

SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);

namespace {

ActorTargetCheck::ActorTargetCheck(const NiPoint3 &arOrigin, Actor *apCaster,
                                   BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >,
                                   BSTArrayHeapAllocator> *aphPastTargetsA) : rOrigin(arOrigin), pCaster(apCaster),
                                   phPastTargetsA(aphPastTargetsA) {}

}  // namespace

void ChainExplosion::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Explosion::InitLoadGame(apLoadGameBuffer);
}

void ChainExplosion::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Explosion::FinishLoadGame(apLoadGameBuffer);
}

void ChainExplosion::FindTargets() {
}
