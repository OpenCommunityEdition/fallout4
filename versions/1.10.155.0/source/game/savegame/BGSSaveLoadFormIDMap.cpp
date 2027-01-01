#include "bscore/bsthashmap.h"
#include "game/savegame/bgssaveloadformidmap.h"

BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap() : iCurrentIndex(0) {
    AddFormID(0);
}

BGSSaveLoadFormIDMap::~BGSSaveLoadFormIDMap() {}
