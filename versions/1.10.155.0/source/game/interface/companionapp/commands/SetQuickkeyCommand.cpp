#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/setquickkeycommand.h"
#include "game/interface/menus/favoritesmenu.h"
#include "shared/misc/bgsinventoryinterface.h"

SetQuickkeyCommand::SetQuickkeyCommand(unsigned int auiId) : PipboyCommand(auiId), uiItemHandleId(0), uiInventoryVersion(0),
                                       iQuickkeySlot(0) {}

const PipboyCommandResult *SetQuickkeyCommand::DoExecute() {
    FavoritesManager::QInstance().SetQuickkeyItem(uiItemHandleId, StackIds, iQuickkeySlot);
    return new PipboyCommandResult(uiId, true, false);
}
