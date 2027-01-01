#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/pipboymanager.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"

namespace UISaveLoadStaticData {

void Revert(BGSLoadGameBuffer *apLoadGameBuffer) {
    HelpMessageManager::QInstance().Revert(apLoadGameBuffer);
    FavoritesManager::QInstance().Revert(apLoadGameBuffer);
    PipboyManager::QInstance().Revert(apLoadGameBuffer);
    HolotapeDataManager::QInstance().Revert();
}

void FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    HelpMessageManager::QInstance().FinishLoadGame(apLoadGameBuffer);
    FavoritesManager::QInstance().FinishLoadGame(apLoadGameBuffer);
}

}  // namespace UISaveLoadStaticData
