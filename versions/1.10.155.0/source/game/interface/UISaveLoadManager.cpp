#include "bsmain/xinisetting.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.h"

extern BGSSaveLoadManager *pSaveLoadManager;

SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);

void UISaveLoadManager::RemoveCharacterID(unsigned __int64 aID) {
    pSaveLoadManager->RemovePlayerID(aID);
}
