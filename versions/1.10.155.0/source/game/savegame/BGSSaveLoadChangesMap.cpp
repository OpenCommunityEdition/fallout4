#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "game/savegame/bgssaveloadchangesmap.h"

BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() {}

BGSSaveLoadChangesMap::~BGSSaveLoadChangesMap() {
    RemoveAllChanges();
}
