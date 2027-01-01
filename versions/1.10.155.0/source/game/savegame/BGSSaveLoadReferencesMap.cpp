#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "game/savegame/bgssaveloadreferencesmap.h"

BGSCellNumericIDArrayMap::BGSCellNumericIDArrayMap() {}

BGSCellNumericIDArrayMap::~BGSCellNumericIDArrayMap() {
    Clear();
}

BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap() {}
