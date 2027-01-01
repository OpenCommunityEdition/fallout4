#include "game/savegame/bgssaveloadchangesmap.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadgame.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace {

LoadReconstructedFormFunctor::LoadReconstructedFormFunctor(TESObjectCELL *apCell, BGSLoadFormBuffer &arBuffer) : pCell(apCell), rBuffer(arBuffer) {}

}  // namespace

namespace BGSSaveLoadGameUtil {

InitPackageLocationsFunctor::InitPackageLocationsFunctor() {}

}  // namespace BGSSaveLoadGameUtil

bool BGSSaveLoadGame::HasChanges(unsigned int aiFormID) const {
    return pChangesMap->HasChanges(aiFormID);
}

namespace {

ExpiredCellMapEntry::ExpiredCellMapEntry() {
    iKey = 0;
    iValue = 0;
}

ExpiredCellMapEntry::~ExpiredCellMapEntry() {}

void ExpiredCellMapEntry::Set(__int64 aiKey, int aiValue) {
    iKey = aiKey;
    iValue = aiValue;
}

void ExpiredCellMapEntry::SetValue(int aiValue) {
    iValue = aiValue;
}

}  // namespace

void BGSSaveLoadGame::PageUnloadedFormBuffers() const {}
