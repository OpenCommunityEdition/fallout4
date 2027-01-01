#include "bscore/bsthashmap.h"
#include "game/interface/ipipboythrottledvalue.h"
#include "game/interface/pipboythrottlemanager.h"

PipboyThrottleManager::PipboyThrottleManager() {}

PipboyThrottleManager::~PipboyThrottleManager() {}

void PipboyThrottleManager::Update() {
    ValueMap.ForEach([](unsigned int, IPipboyThrottledValue *apValue) -> BSContainer::ForEachResult {
        apValue->Update();
        return BSContainer::Continue;
    });
}
