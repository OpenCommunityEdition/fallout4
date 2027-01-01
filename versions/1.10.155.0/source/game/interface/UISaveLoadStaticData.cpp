#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/questmenuutils.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"

namespace UISaveLoadStaticData {

void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    if (apLoadGameBuffer) {
        bool bResult = false;
        apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
        QuestMenuUtils::SetDisplayingMiscObjectives(bResult);
        HelpMessageManager::QInstance().LoadGame(apLoadGameBuffer);
        FavoritesManager::QInstance().LoadGame(apLoadGameBuffer);
        HolotapeDataManager::QInstance().LoadGame(apLoadGameBuffer);
    }
}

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
