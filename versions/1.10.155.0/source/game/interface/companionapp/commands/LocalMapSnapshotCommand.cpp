#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/localmapsnapshotcommand.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

namespace nsPipboy_LocalMap { void CreateCompanionMapRenderer(); }

LocalMapSnapshotCommand::LocalMapSnapshotCommand(unsigned int auiId) : PipboyCommand(auiId) {
    IsReadOnly = true;
}

const PipboyCommandResult *LocalMapSnapshotCommand::DoExecute() {
    nsPipboy_LocalMap::CreateCompanionMapRenderer();
    return new PipboyCommandResult(uiId, true, false);
}
