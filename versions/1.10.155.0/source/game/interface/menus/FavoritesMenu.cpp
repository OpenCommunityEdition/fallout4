#include "game/ai/playercharacter.h"
#include "game/interface/menus/favoritesmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/tesobject.h"

extern NiPointer<PlayerCharacter> pPlayer;

void FavoritesManager::RegisterPlayer() {
    if (this)
        pPlayer->RegisterInventoryEventSink(this);
    else
        pPlayer->RegisterInventoryEventSink(0);
}

void FavoritesManager::SetStoredFavSlot(TESBoundObject *apBaseObj, FavoritesManager::FAVORITE_SLOT aStoredSlot) {
    for (unsigned int i = 0; i < 12; ++i) {
        if (StoredFavTypes[i] == apBaseObj)
            StoredFavTypes[i] = 0;
    }
    if (static_cast<unsigned int>(aStoredSlot) <= 11)
        StoredFavTypes[aStoredSlot] = apBaseObj;
}

void FavoritesMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("useQuickkey", 0);
    MapCodeMethodToASFunction("closeMenu", 1);
    MapCodeMethodToASFunction("PlaySound", 2);
}
