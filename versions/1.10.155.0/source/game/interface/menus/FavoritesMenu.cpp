#include "game/interface/menus/favoritesmenu.h"
#include "shared/tesforms/objects/tesobject.h"

void FavoritesManager::SetStoredFavSlot(TESBoundObject *apBaseObj, FavoritesManager::FAVORITE_SLOT aStoredSlot) {
    for (unsigned int i = 0; i < 12; ++i) {
        if (StoredFavTypes[i] == apBaseObj)
            StoredFavTypes[i] = 0;
    }
    if (static_cast<unsigned int>(aStoredSlot) <= 11)
        StoredFavTypes[aStoredSlot] = apBaseObj;
}
