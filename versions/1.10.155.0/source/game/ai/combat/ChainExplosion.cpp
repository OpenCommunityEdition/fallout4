#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/chainexplosion.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);

namespace {

ActorTargetCheck::ActorTargetCheck(const NiPoint3 &arOrigin, Actor *apCaster, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *aphPastTargetsA) : rOrigin(arOrigin), pCaster(apCaster), phPastTargetsA(aphPastTargetsA) {}

}  // namespace
