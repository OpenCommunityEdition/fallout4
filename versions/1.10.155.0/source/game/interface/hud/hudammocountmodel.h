#pragma once
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"

class PlayerAmmoCountEvent;

class HUDAmmoCountModel {
public:
    void UpdateHUDModel();
private:
    void UpdateAmmoCount();
    BSTValueEventSource<PlayerAmmoCountEvent> NextAmmoCount;  // 0x0
    unsigned int ExplosiveCount;  // 0x20
    ExplosiveAmmoType ExplosiveType;  // 0x24
};
