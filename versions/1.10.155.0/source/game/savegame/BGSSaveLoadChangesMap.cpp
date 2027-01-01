#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "game/savegame/bgssaveloadchangesmap.h"

BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() {}

BGSSaveLoadChangesMap::~BGSSaveLoadChangesMap() {
    RemoveAllChanges();
}

bool BGSSaveLoadChangesMap::GetChanges(unsigned int aiFormID, BGSFormChanges &arChanges) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
    return GetAt(aiFormID, arChanges);
}
