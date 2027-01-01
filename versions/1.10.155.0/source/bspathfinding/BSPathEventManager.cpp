#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/bspathingstream.h"

BSPathEventManager::BSPathEventManager() : uiNextUniqueID(0) {
}

void BSPathEventManager::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void BSPathEventManager::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}
