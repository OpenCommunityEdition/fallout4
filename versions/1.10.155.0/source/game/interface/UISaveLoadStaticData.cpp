#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/questmenuutils.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

namespace UISaveLoadStaticData {

void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    if (apSaveGameBuffer) {
        char bmisc = 1;
        if (1 == 1)
            apSaveGameBuffer->SaveData(&bmisc, 1, 0);
        else
            apSaveGameBuffer->SaveDataEndian(&bmisc, 1, 1, 0);
        HelpMessageManager::QInstance().SaveGame(apSaveGameBuffer);
        FavoritesManager::QInstance().SaveGame(apSaveGameBuffer);
        HolotapeDataManager::QInstance().SaveGame(apSaveGameBuffer);
    }
}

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
